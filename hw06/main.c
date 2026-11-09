/**
 * @file main.c
 * @brief Scenario replay executable producing one UTC trace line per tick.
 */
#include "sensor.h"
#include "panel.h"
#include "scenario.h"
#include "iom361_r4.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

/**
 * @brief Replay a scenario using four switches and four LEDs.
 * @param[in] argc Argument count; must be 2.
 * @param[in] argv Program name and scenario file path.
 * @return 0 on success, 1 for usage, file, parsing, I/O, or clock errors.
 * @details Visits every tick from zero through the final entry, sets the
 * emulated inputs, reads the registers, and toggles LEDs on rising switch
 * edges. Prints one timestamped trace per tick using UTC calendar formatting.
 */
int main(int argc, char **argv) {
    static scenario_t scenario;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s scenario.txt\n", argv[0]);
        return 1;
    }
    FILE *input = fopen(argv[1], "r");
    if (input == NULL) { perror(argv[1]); return 1; }
    int rc = scenario_load(input, &scenario);
    fclose(input);
    if (rc != 0) {
        fprintf(stderr, "%s: invalid scenario at line %d\n", argv[1], rc);
        return 1;
    }
    uint32_t *base = iom361_initialize(4, 4, &rc);
    if (rc != 0 || base == NULL) return 1;
    iom361_set_display(false);
    uint32_t before = 0;
    int last = scenario.lines[scenario.count-1].tick;
    for (int tick = 0; ; ++tick) {
        const scenario_line_t *world = scenario_at(&scenario, tick);
        _iom361_set_sensor1(world->temp_c, world->rh_pct);
        _iom361_set_switches(world->switches);
        /* Check before addition to avoid signed overflow in the clock. */
        intmax_t start = (intmax_t)scenario.start;
        if (start > INTMAX_MAX - tick) {
            fprintf(stderr, "Clock overflow\n"); return 1;
        }
        time_t now = (time_t)(start + tick);
        if ((intmax_t)now != start + tick) return 1;
        reading_t reading;
        if (sensor_read(base, now, &reading) != 0) return 1;
        uint32_t switches = iom361_readReg(base, SWITCHES_REG, &rc);
        if (rc != 0) return 1;
        uint32_t pressed = panel_pressed(switches, before);
        for (int k = 0; k < 4; ++k)
            if ((pressed & (UINT32_C(1) << k)) && panel_toggle(base, k) != 0) return 1;
        uint32_t leds = iom361_readReg(base, LEDS_REG, &rc);
        if (rc != 0) return 1;
        char stamp[32];
        struct tm *utc = gmtime(&reading.t);
        if (utc == NULL || strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", utc) == 0) {
            fprintf(stderr, "Cannot format UTC timestamp\n"); return 1;
        }
        printf("%s temp=%.1f rh=%.1f switches=0x%" PRIX32
               " pressed=0x%" PRIX32 " leds=0x%" PRIX32 "\n",
               stamp, reading.temp_c, reading.rh_pct, switches, pressed, leds);
        before = switches;
        if (tick == last) break;
    }
    return ferror(stdout) ? 1 : 0;
}
