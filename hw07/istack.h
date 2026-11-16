/** @file istack.h
 * @brief Opaque, dynamically growing stack of integers (C11).
 */
#ifndef ISTACK_H
#define ISTACK_H

#include <stdbool.h>
#include <stddef.h>

#define ISTACK_START 8 /**< Initial capacity; capacity doubles when full. */
typedef struct istack istack_t; /**< Private stack representation. */

/** @brief Allocate an empty stack of capacity ISTACK_START.
 * @return Owned stack, or NULL on allocation failure without leaking memory.
 */
istack_t *istack_create(void);
/** @brief Free s and its storage. NULL is allowed; otherwise s must be live.
 * @param s Stack to destroy. All pointers to it become invalid.
 */
void istack_destroy(istack_t *s);
/** @brief Push v, doubling capacity if full.
 * @param s Live stack or NULL.
 * @param v Value to push.
 * @return 0 on success; -1 for NULL, allocation failure, or capacity overflow.
 * Failure leaves the stack unchanged.
 */
int istack_push(istack_t *s, int v);
/** @brief Remove the top value, optionally writing it to v.
 * @param s Live stack or NULL.
 * @param v Writable output or NULL to discard the value.
 * @return 0 on success; -1 for NULL/empty s, leaving *v unchanged.
 */
int istack_pop(istack_t *s, int *v);
/** @brief Inspect the top value without removing it.
 * @param s Live stack or NULL.
 * @param v Writable output or NULL.
 * @return 0 on success; -1 for NULL/empty s, leaving *v unchanged.
 */
int istack_peek(const istack_t *s, int *v);
/** @brief Return the number of values in live s, or zero for NULL. */
size_t istack_count(const istack_t *s);
/** @brief Return whether live s is empty; NULL is considered empty. */
bool istack_is_empty(const istack_t *s);
/** @brief Return allocated capacity of live s, or zero for NULL. */
size_t istack_capacity(const istack_t *s);
/** @brief Copy values in bottom-to-top order into a new owned array.
 * @param s Live stack or NULL.
 * @param n Writable element count, or NULL if the count is unwanted.
 * @return Array the caller must free; NULL for NULL/empty s or allocation
 * failure. Writes zero to *n on failure or empty input when n is non-NULL.
 */
int *istack_to_array(const istack_t *s, size_t *n);

#endif
