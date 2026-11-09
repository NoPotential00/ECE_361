/**
 * @file sensor.h
 * @brief Timestamped sensor reading interface.
 */
#ifndef SENSOR_H
#define SENSOR_H
#include <stdint.h>
#include <time.h>
/** @brief One sensor sample with a simulated UTC timestamp. */
typedef struct {
    time_t t;       /**< Seconds since the Unix epoch, UTC. */
    float temp_c;   /**< Temperature in degrees Celsius, rounded to 0.1. */
    float rh_pct;   /**< Relative humidity percentage, rounded to 0.1. */
} reading_t;
/**
 * @brief Read and convert the low 20 bits of both AHT20 registers.
 * @param[in] base Register base returned by iom361_initialize().
 * @param[in] now Timestamp to attach to the sample.
 * @param[out] r Destination sample; unchanged if either read fails.
 * @return 0 on success, -1 if r is NULL, or the failed read's iom361 code.
 * @details Temperature is raw / 2^20 * 200 - 50; humidity is
 * raw / 2^20 * 100. Both values are rounded to the nearest tenth.
 */
int sensor_read(uint32_t *base, time_t now, reading_t *r);
#endif
