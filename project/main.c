#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aux.h"
#include "iom361_r4.h"
#include "report.h"
#include "sensor.h"
#include "status.h"

typedef struct { long long tick; float temp, rh; unsigned switches; } point_t;
typedef struct { point_t *data; size_t count, capacity; time_t start; } scenario_t;
static int parse_scenario(const char *path, scenario_t *s) {
    FILE *f = fopen(path, "r"); if (!f) { perror(path); return -1; }
    char line[512]; int have_start = 0, line_no = 0, result = -1;
    while (fgets(line, sizeof(line), f)) {
        line_no++;
        if (!strchr(line, '\n') && !feof(f)) { fprintf(stderr, "Line %d too long\n", line_no); goto done; }
        char *hash = strchr(line, '#'); if (hash) *hash = '\0';
        char *p = line; while (isspace((unsigned char)*p)) p++;
        if (!*p) continue;
        int used = 0;
        if (!have_start) {
            long long t;
            if (sscanf(p, "start %lld %n", &t, &used) != 1 || p[used] || (long long)(time_t)t != t) goto bad;
            s->start = (time_t)t; have_start = 1;
        } else {
            point_t x;
            if (sscanf(p, "%lld %f %f %x %n", &x.tick, &x.temp, &x.rh, &x.switches, &used) != 4 || p[used] || x.tick < 0 || !isfinite(x.temp) || !isfinite(x.rh) || x.temp < -50 || x.temp > 150 || x.rh < 0 || x.rh > 100 || x.switches > 7 || (s->count && x.tick <= s->data[s->count-1].tick)) goto bad;
            if (s->count == s->capacity) {
                size_t cap = s->capacity ? s->capacity * 2 : 16;
                if (cap < s->capacity || cap > SIZE_MAX / sizeof(*s->data)) goto done;
                point_t *data = realloc(s->data, cap * sizeof(*data)); if (!data) goto done; s->data = data; s->capacity = cap;
            }
            s->data[s->count++] = x;
        }
    }
    if (ferror(f) || !have_start || !s->count || s->data[0].tick != 0) { fprintf(stderr, "Scenario needs a start and a tick 0 reading\n"); goto done; }
    result = 0; goto done;
bad: fprintf(stderr, "Invalid scenario line %d\n", line_no);
done: fclose(f); return result;
}
static int time_at(time_t start, long long tick, time_t *out) {
    intmax_t base = (intmax_t)start;
    if (tick < 0 || base > INTMAX_MAX - tick) return -1;
    intmax_t value = base + tick; *out = (time_t)value;
    return (intmax_t)*out == value ? 0 : -1;
}
static uint32_t color(state_t state) {
    static const unsigned char rgb[STATE_COUNT][3] = {{0,255,0},{255,0,0},{255,128,0},{0,0,255},{255,0,255}};
    return build_rgb_reg(1, rgb[state][0], rgb[state][1], rgb[state][2]);
}
int main(int argc, char **argv) {
    if (argc < 2 || argc > 3 || (argc == 3 && strcmp(argv[2], "--report"))) { fprintf(stderr, "Usage: %s scenario.txt [--report]\n", argv[0]); return 1; }
    scenario_t scenario = {0}; store_t *store = NULL; aux_t *queue = NULL; int result = 1, rc;
    if (parse_scenario(argv[1], &scenario)) goto cleanup;
    uint32_t *base = iom361_initialize(3, 2, &rc);
    if (!base || rc) { fprintf(stderr, "iom361 initialization failed: %d\n", rc); goto cleanup; }
    iom361_set_display(false);
    store = store_create(); queue = aux_create(); if (!store || !queue) { fprintf(stderr, "Out of memory\n"); goto cleanup; }
    state_t state = IDLE; time_t soak_start = 0; unsigned previous = 0; size_t index = 0;
    for (long long tick = 0;; tick++) {
        if (index + 1 < scenario.count && scenario.data[index+1].tick == tick) index++;
        point_t p = scenario.data[index]; time_t now; reading_t reading;
        if (time_at(scenario.start, tick, &now)) { fprintf(stderr, "Timestamp overflow\n"); goto cleanup; }
        _iom361_set_sensor1(p.temp, p.rh); _iom361_set_switches(p.switches);
        if (sensor_read(base, now, &reading)) { fprintf(stderr, "Sensor read failed\n"); goto cleanup; }
        uint32_t switches = iom361_readReg(base, SWITCHES_REG, &rc); if (rc) { fprintf(stderr, "Switch read failed: %d\n", rc); goto cleanup; }
        unsigned pressed = switches & ~previous; previous = switches;
        const event_t commands[] = {EV_START, EV_ABORT, EV_RESET};
        for (unsigned i = 0; i < 3; i++) if (pressed & (1u << i)) aux_enqueue(queue, commands[i]);
        event_t command = EV_NONE; aux_dequeue(queue, &command);
        /* Safety takes priority, but the command is still consumed. */
        if (reading.temp_c > 98.0f) state = fsm_transition(state, EV_OVERHEAT);
        else {
            state = fsm_transition(state, command);
            event_t automatic = EV_NONE;
            if (state == RAMP && reading.temp_c >= 95.0f) automatic = EV_PEAK;
            else if (state == SOAK && difftime(now, soak_start) >= 180) automatic = EV_SOAK_DONE;
            else if (state == COOL && reading.temp_c < 10.0f) automatic = EV_COOL_DONE;
            if (transitions[state][automatic].action == ACTION_ENTER_SOAK) soak_start = now;
            state = fsm_transition(state, automatic);
        }
        int elements = state == RAMP || (state == SOAK && reading.temp_c < 94.0f);
        int hot = reading.temp_c > 10.0f;
        unsigned leds = (unsigned)elements | ((unsigned)hot << 1);
        iom361_writeReg(base, LEDS_REG, leds, &rc); if (rc) goto cleanup;
        iom361_writeReg(base, RGB_LED_REG, color(state), &rc); if (rc) goto cleanup;
        record_t record = {.reading = reading, .state = state, .status = status_pack(state, elements, hot, !aux_is_empty(queue))};
        if (store_insert(store, &record)) { fprintf(stderr, "Store insert failed\n"); goto cleanup; }
        if (argc == 2) {
            char stamp[32]; struct tm *utc = gmtime(&now);
            if (!utc || !strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", utc)) { fprintf(stderr, "Invalid UTC time\n"); goto cleanup; }
            printf("%s state=%s temp=%.1f rh=%.1f leds=0x%X status=0x%08" PRIX32 "\n", stamp, state_name(state), reading.temp_c, reading.rh_pct, leds, record.status);
        }
        if (tick == scenario.data[scenario.count-1].tick) break;
    }
    if (argc == 3 && report_print(store, stdout)) { fprintf(stderr, "Report failed\n"); goto cleanup; }
    result = 0;
cleanup:
    free(scenario.data); aux_destroy(queue); store_destroy(store); return result;
}
