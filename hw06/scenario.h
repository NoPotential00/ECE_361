/**
 * @file scenario.h
 * @brief Fixed-capacity scenario data and replay lookup interface.
 */
#ifndef SCENARIO_H
#define SCENARIO_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
/** @brief Maximum number of data entries (comments do not count). */
#define SCENARIO_MAX_LINES 1000

/** @brief Simulated inputs taking effect at a particular tick. */
typedef struct {
    int tick;            /**< Seconds after the scenario start. */
    float temp_c;        /**< Simulated temperature in degrees Celsius. */
    float rh_pct;        /**< Simulated relative humidity percentage. */
    uint32_t switches;   /**< Input switch bit mask. */
} scenario_line_t;
/** @brief Scenario stored entirely in a fixed-size array, without malloc. */
typedef struct {
    time_t start;        /**< Unix start timestamp in UTC. */
    size_t count;        /**< Number of initialized entries in lines. */
    scenario_line_t lines[SCENARIO_MAX_LINES]; /**< Entries in increasing tick order. */
} scenario_t;
/**
 * @brief Load a scenario from an open text stream.
 * @param[in] input Stream to read from its current position; not closed here.
 * @param[out] scenario Destination; may be partially modified on failure.
 * @return 0 on success, otherwise the first invalid physical line number.
 * NULL arguments return 1; incomplete input or a stream error at EOF returns
 * the next physical line number.
 * @details Accepts blank lines and inline # comments. Requires a start line
 * followed by at least one data entry at tick 0. Each entry contains a
 * nonnegative decimal tick, finite temperature and humidity, and a 32-bit
 * hexadecimal switch mask. Later ticks must strictly increase. Excess fields,
 * oversized lines, and more than SCENARIO_MAX_LINES entries are rejected.
 * @warning Do not use the scenario after a failed load.
 */
int scenario_load(FILE *input, scenario_t *scenario);
/**
 * @brief Find the entry in force at a tick, holding values between entries.
 * @param[in] scenario Successfully loaded scenario, or NULL.
 * @param[in] tick Tick to look up, in seconds since start.
 * @return Pointer into scenario->lines, or NULL for a NULL/empty scenario or
 * a tick preceding the first entry. The last entry holds indefinitely.
 * @note The returned pointer is borrowed and remains valid while the scenario
 * remains alive and is not modified or reloaded. Lookup takes O(count) time.
 */
const scenario_line_t *scenario_at(const scenario_t *scenario, int tick);
#endif
