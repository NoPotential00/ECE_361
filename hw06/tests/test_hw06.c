/**
 * @file test_hw06.c
 * @brief Unit tests for the sensor, panel, and scenario modules.
 */
#include "sensor.h"
#include "panel.h"
#include "scenario.h"
#include "iom361_r4.h"
#include <stdio.h>
#include <string.h>

static int passed, failed;
#define CHECK(name, condition) do { \
    if (condition) { printf("PASS %s\n", name); ++passed; } \
    else { printf("FAIL %s (line %d)\n", name, __LINE__); ++failed; } \
} while (0)
/**
 * @brief Feed scenario text through a temporary file into the real parser.
 * @param[in] text Scenario contents to test.
 * @param[out] s Destination passed to scenario_load().
 * @return Parser result, or -1 if the temporary file cannot be opened.
 */
static int load(const char *text, scenario_t *s) {
    FILE *f = fopen("tests/.test_hw06.tmp", "w+");
    if (!f) return -1;
    fputs(text, f);
    rewind(f);
    int rc = scenario_load(f, s);
    fclose(f);
    return rc;
}
/**
 * @brief Run unit checks and print PASS or FAIL for each check.
 * @return 0 if all checks pass, otherwise 1.
 */
int main(void) {
    int rc;
    uint32_t *base = iom361_initialize(32, 32, &rc);
    iom361_set_display(false);
    reading_t r = {42, 1.0f, 2.0f};
    _iom361_set_sensor1(91.0f, 40.0f);
    CHECK("sensor 91.0 and timestamp", sensor_read(base, 123, &r) == 0 &&
          r.t == 123 && r.temp_c == 91.0f && r.rh_pct == 40.0f);
    CHECK("failed read preserves output", sensor_read(NULL, 999, &r) == 1 &&
          r.t == 123 && r.temp_c == 91.0f && r.rh_pct == 40.0f);
    CHECK("null sensor output", sensor_read(base, 0, NULL) == -1);
    _iom361_set_sensor1(-12.3f, 0.0f);
    CHECK("negative sensor rounding", sensor_read(base, 0, &r) == 0 && r.temp_c == -12.3f);
    /* Inject reserved bits to verify the driver masks them off. */
    base[TEMP_REG / sizeof(uint32_t)] |= 0xFFF00000u;
    base[HUMID_REG / sizeof(uint32_t)] |= 0xFFF00000u;
    CHECK("reserved bits masked", sensor_read(base, 0, &r) == 0 &&
          r.temp_c == -12.3f && r.rh_pct == 0.0f);
    CHECK("press edges", panel_pressed(3, 2) == 1 && panel_released(3, 2) == 0);
    CHECK("release edges", panel_pressed(2, 3) == 0 && panel_released(2, 3) == 1);
    CHECK("held switches", panel_pressed(3, 3) == 0 && panel_released(3, 3) == 0);
    CHECK("mixed edges", panel_pressed(5, 10) == 5 && panel_released(5, 10) == 10);
    iom361_writeReg(base, LEDS_REG, 0xA, &rc);
    CHECK("LED on preserves others", panel_led(base, 0, 1) == 0 &&
          iom361_readReg(base, LEDS_REG, &rc) == 0xB);
    CHECK("LED off preserves others", panel_led(base, 1, 0) == 0 &&
          iom361_readReg(base, LEDS_REG, &rc) == 9);
    CHECK("toggle preserves others", panel_toggle(base, 2) == 0 &&
          iom361_readReg(base, LEDS_REG, &rc) == 13);
    CHECK("bit 31", panel_toggle(base, 31) == 0 &&
          iom361_readReg(base, LEDS_REG, &rc) == 0x8000000Du);
    CHECK("invalid LED indices", panel_led(base, -1, 1) == -1 &&
          panel_led(base, 32, 0) == -1 && panel_toggle(base, -1) == -1 &&
          panel_toggle(base, 32) == -1 && iom361_readReg(base, LEDS_REG, &rc) == 0x8000000Du);
    CHECK("panel propagates errors", panel_led(NULL, 0, 1) == 1 && panel_toggle(NULL, 0) == 1);
    static scenario_t s;
    CHECK("comments and blanks", load("# hello\n\nstart 1791273600 # UTC\n0 21.5 40 0x1\n\n3 91 50 a # hex\n", &s) == 0 && s.count == 2 && s.start == 1791273600);
    const scenario_line_t *line = scenario_at(&s, 2);
    CHECK("values hold", line && line->tick == 0 && line->temp_c == 21.5f && line->switches == 1);
    line = scenario_at(&s, 3);
    CHECK("transition and final hold", line && line->switches == 10 && scenario_at(&s, 99) == line);
    CHECK("before first tick", scenario_at(&s, -1) == NULL);
    CHECK("missing start line", load("# comment\n0 20 40 0\n", &s) == 2);
    CHECK("missing field", load("start 0\n0 20 40\n", &s) == 2);
    CHECK("duplicate ticks", load("start 0\n0 20 40 0\n0 21 40 1\n", &s) == 3);
    CHECK("decreasing ticks", load("start 0\n0 20 40 0\n2 20 40 0\n1 21 40 1\n", &s) == 4);
    CHECK("requires tick zero", load("start 0\n1 20 40 0\n", &s) == 2);
    CHECK("extra field", load("start 0\n0 20 40 0 extra\n", &s) == 2);
    CHECK("nonfinite sensor", load("start 0\n0 nan 40 0\n", &s) == 2);
    CHECK("bad hexadecimal", load("start 0\n0 20 40 xyz\n", &s) == 2);
    CHECK("empty scenario", load("start 0\n", &s) == 2);
    FILE *f = fopen("tests/.test_hw06.tmp", "w+");
    if (f) {
        fputs("start 0\n", f);
        for (int i = 0; i < 1000; ++i) fprintf(f, "%d 20 40 0\n", i);
        rewind(f);
        CHECK("1000 entries accepted", scenario_load(f, &s) == 0 && s.count == 1000);
        fseek(f, 0, SEEK_END);
        fputs("1000 20 40 0\n", f);
        rewind(f);
        CHECK("capacity exceeded", scenario_load(f, &s) == 1002);
        fclose(f);
    } else CHECK("capacity test file", 0);
    remove("tests/.test_hw06.tmp");
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
