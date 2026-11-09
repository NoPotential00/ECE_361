/**
 * @file panel.h
 * @brief Switch edge detection and individual LED control interface.
 */
#ifndef PANEL_H
#define PANEL_H
#include <stdint.h>
/**
 * @brief Find switches that changed from off to on.
 * @param[in] now Current switch register value.
 * @param[in] before Previous switch register value.
 * @return Bit mask of newly pressed switches (now AND NOT before).
 */
uint32_t panel_pressed(uint32_t now, uint32_t before);
/**
 * @brief Find switches that changed from on to off.
 * @param[in] now Current switch register value.
 * @param[in] before Previous switch register value.
 * @return Bit mask of newly released switches (before AND NOT now).
 */
uint32_t panel_released(uint32_t now, uint32_t before);
/**
 * @brief Set one LED while preserving all other LED bits.
 * @param[in] base Register base returned by iom361_initialize().
 * @param[in] n LED bit index, from 0 through 31.
 * @param[in] on Zero turns the LED off; any nonzero value turns it on.
 * @return 0 on success, -1 for an invalid index, or an iom361 error code.
 * @details Reads LEDS_REG before writing the updated value. A failed read
 * prevents the write. Index validation occurs before any register access.
 */
int panel_led(uint32_t *base, int n, int on);
/**
 * @brief Invert one LED while preserving all other LED bits.
 * @param[in] base Register base returned by iom361_initialize().
 * @param[in] n LED bit index, from 0 through 31.
 * @return 0 on success, -1 for an invalid index, or an iom361 error code.
 * @details Reads LEDS_REG before writing the updated value. A failed read
 * prevents the write. Index validation occurs before any register access.
 */
int panel_toggle(uint32_t *base, int n);
#endif
