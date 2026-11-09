/**
 * @file panel.c
 * @brief Switch edge masks and LED read-modify-write operations.
 */
#include "panel.h"
#include "iom361_r4.h"

uint32_t panel_pressed(uint32_t now, uint32_t before) {
    return now & ~before;
}
uint32_t panel_released(uint32_t now, uint32_t before) {
    return before & ~now;
}
int panel_led(uint32_t *base, int n, int on) {
    int rc;
    if (n < 0 || n > 31) return -1;
    uint32_t value = iom361_readReg(base, LEDS_REG, &rc);
    if (rc != 0) return rc;
    uint32_t mask = UINT32_C(1) << n;
    value = on ? value | mask : value & ~mask;
    iom361_writeReg(base, LEDS_REG, value, &rc);
    return rc;
}
int panel_toggle(uint32_t *base, int n) {
    int rc;
    if (n < 0 || n > 31) return -1;
    uint32_t value = iom361_readReg(base, LEDS_REG, &rc);
    if (rc != 0) return rc;
    iom361_writeReg(base, LEDS_REG, value ^ (UINT32_C(1) << n), &rc);
    return rc;
}
