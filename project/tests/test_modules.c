#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "aux.h"
#include "bits.h"
#include "iom361_r4.h"
#include "report.h"
#include "sensor.h"
#include "status.h"
static void test_queue(void) {
    aux_t *q = aux_create(); assert(q); event_t e;
    assert(aux_dequeue(q, &e) == 1);
    assert(!aux_enqueue(q, EV_START)); assert(!aux_enqueue(q, EV_ABORT)); assert(!aux_enqueue(q, EV_RESET)); assert(!aux_enqueue(q, EV_START));
    assert(aux_is_full(q) && aux_enqueue(q, EV_RESET) == 1 && aux_dropped(q) == 1);
    assert(!aux_dequeue(q, &e) && e == EV_START); assert(!aux_dequeue(q, &e) && e == EV_ABORT);
    assert(!aux_enqueue(q, EV_ABORT)); assert(!aux_enqueue(q, EV_RESET));
    const event_t expected[] = {EV_RESET, EV_START, EV_ABORT, EV_RESET};
    for (int i = 0; i < 4; i++) { assert(!aux_peek(q, &e) && e == expected[i]); assert(!aux_dequeue(q, &e) && e == expected[i]); }
    assert(aux_is_empty(q)); aux_destroy(q);
}
static void test_sensor(void) {
    int rc; uint32_t *base = iom361_initialize(3, 2, &rc); assert(base && !rc);
    const float values[] = {0, 100, 95, 94, 98, 10};
    for (size_t i = 0; i < sizeof(values)/sizeof(values[0]); i++) {
        reading_t r; _iom361_set_sensor1(values[i], 10); assert(!sensor_read(base, 42, &r));
        assert(r.timestamp == 42 && r.temp_c == values[i] && r.rh_pct == 10);
    }
    assert(sensor_read(base, 0, NULL)); assert(sensor_read(NULL, 0, &(reading_t){0}));
}
static void test_status(void) {
    for (int s = 0; s < STATE_COUNT; s++) for (int e = 0; e < 2; e++) for (int h = 0; h < 2; h++) for (int q = 0; q < 2; q++) {
        uint32_t w = status_pack((state_t)s, e, h, q);
        assert(get_field(w, 0, 3) == (unsigned)s && get_field(w, 3, 1) == (unsigned)e && get_field(w, 4, 1) == (unsigned)h && get_field(w, 5, 1) == (unsigned)q && !(w & ~63u));
    }
}
static void test_fsm(void) {
    assert(fsm_transition(IDLE, EV_START) == RAMP); assert(fsm_transition(RAMP, EV_PEAK) == SOAK);
    assert(fsm_transition(SOAK, EV_SOAK_DONE) == COOL); assert(fsm_transition(COOL, EV_COOL_DONE) == IDLE);
    for (int s = 0; s < STATE_COUNT; s++) assert(fsm_transition((state_t)s, EV_OVERHEAT) == FAULT);
    assert(fsm_transition(FAULT, EV_RESET) == IDLE);
}
static void test_report(void) {
    store_t *s = store_create(); FILE *f = fopen("tests/.report-test.tmp", "w+"); assert(s && f && !report_print(s, f));
    rewind(f); char text[512] = {0}; assert(fread(text, 1, sizeof(text)-1, f)); assert(strstr(text, "IDLE: 0 ticks (0.0%)")); fclose(f);
    record_t r = {.state = RAMP, .reading.timestamp = 10}; assert(!store_insert(s, &r));
    r.state = IDLE; r.reading.timestamp = 5; assert(!store_insert(s, &r));
    r.state = SOAK; r.reading.timestamp = 20; assert(!store_insert(s, &r));
    f = fopen("tests/.report-test.tmp", "w+"); assert(f && !report_print(s, f)); rewind(f); memset(text, 0, sizeof(text)); assert(fread(text, 1, sizeof(text)-1, f));
    assert(strstr(text, "IDLE: 5 ticks (33.3%)") && strstr(text, "RAMP: 10 ticks (66.7%)") && strstr(text, "SOAK: 0 ticks (0.0%)"));
    fclose(f); remove("tests/.report-test.tmp"); store_destroy(s);
}
static void test_clock(void) {
    const time_t timestamps[] = {1791273600,1791273659,1791331199,1791331200,1803859199,1803859200};
    const char *expected[] = {"2026-10-06 08:00:00","2026-10-06 08:00:59","2026-10-06 23:59:59","2026-10-07 00:00:00","2027-02-28 23:59:59","2027-03-01 00:00:00"};
    for (int i = 0; i < 6; i++) { char buf[32]; struct tm *t = gmtime(&timestamps[i]); assert(t && strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t) && !strcmp(buf, expected[i])); }
}
int main(void) { test_queue(); test_sensor(); test_status(); test_fsm(); test_report(); test_clock(); puts("Module checks passed"); }
