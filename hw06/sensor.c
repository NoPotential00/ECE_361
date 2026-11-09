/**
 * @file sensor.c
 * @brief AHT20 register conversion with rounding to tenths.
 */
#include "sensor.h"
#include "iom361_r4.h"
#include <math.h>
#include <stddef.h>

int sensor_read(uint32_t *base, time_t now, reading_t *r) {
    int rc;
    if (r == NULL) return -1;
    uint32_t temp = iom361_readReg(base, TEMP_REG, &rc);
    if (rc != 0) return rc;
    uint32_t rh = iom361_readReg(base, HUMID_REG, &rc);
    if (rc != 0) return rc;
    /* Commit only after both reads succeed. Upper register bits are reserved. */
    reading_t result = {
        now,
        (float)(round(((temp & 0xFFFFFu) / 1048576.0 * 200.0 - 50.0) * 10.0) / 10.0),
        (float)(round((rh & 0xFFFFFu) / 1048576.0 * 100.0 * 10.0) / 10.0)
    };
    *r = result;
    return 0;
}
