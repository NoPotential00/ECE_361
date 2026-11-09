/**
 * @file scenario.c
 * @brief Scenario parsing, validation, and held-value lookup.
 */
#include "scenario.h"
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Remove a comment and split a mutable line at whitespace.
 * @param[in,out] text Line buffer; token delimiters are replaced by nulls.
 * @param[out] parts Receives pointers into text, not allocated copies.
 * @param[in] capacity Number of pointers that parts can hold.
 * @return Token count, or capacity + 1 if there are too many tokens.
 */
static size_t tokens(char *text, char **parts, size_t capacity) {
    char *comment = strchr(text, '#');
    if (comment != NULL) *comment = '\0';
    size_t n = 0;
    char *word = strtok(text, " \t\r\n");
    while (word != NULL) {
        if (n == capacity) return capacity + 1;
        parts[n++] = word;
        word = strtok(NULL, " \t\r\n");
    }
    return n;
}
/**
 * @brief Parse a complete unsigned token, rejecting signs and overflow.
 * @param[in] s Null-terminated input token.
 * @param[in] base Numeric base used by strtoumax().
 * @param[in] max Largest accepted value.
 * @param[out] out Parsed value; unchanged on failure.
 * @return 1 on success, 0 if the token is invalid or exceeds max.
 */
static int unsigned_number(const char *s, int base, uintmax_t max, uintmax_t *out) {
    char *end;
    if (*s == '-' || *s == '+') return 0;
    errno = 0;
    uintmax_t value = strtoumax(s, &end, base);
    if (errno || end == s || *end || value > max) return 0;
    *out = value;
    return 1;
}
/**
 * @brief Parse a complete finite floating-point token.
 * @param[in] s Null-terminated input token.
 * @param[out] out Parsed value; unchanged on failure.
 * @return 1 on success, 0 for invalid input, range errors, NaN, or infinity.
 */
static int real_number(const char *s, float *out) {
    char *end;
    errno = 0;
    float value = strtof(s, &end);
    if (errno || end == s || *end || !isfinite(value)) return 0;
    *out = value;
    return 1;
}
int scenario_load(FILE *input, scenario_t *scenario) {
    char buffer[512];
    int line_number = 0, have_start = 0;
    if (input == NULL || scenario == NULL) return 1;
    scenario->count = 0;
    while (fgets(buffer, sizeof buffer, input) != NULL) {
        ++line_number;
        if (strchr(buffer, '\n') == NULL && !feof(input)) return line_number;
        char *part[4];
        size_t n = tokens(buffer, part, 4);
        if (n == 0) continue;
        if (!have_start) {
            char *end;
            if (n != 2 || strcmp(part[0], "start") != 0) return line_number;
            errno = 0;
            intmax_t stamp = strtoimax(part[1], &end, 10);
            if (errno || end == part[1] || *end) return line_number;
            time_t converted = (time_t)stamp;
            if ((intmax_t)converted != stamp || (stamp < 0 && converted > 0)) return line_number;
            scenario->start = converted;
            have_start = 1;
        } else {
            uintmax_t tick, switches;
            scenario_line_t entry;
            if (n != 4 || scenario->count == SCENARIO_MAX_LINES ||
                !unsigned_number(part[0], 10, INT_MAX, &tick) ||
                !real_number(part[1], &entry.temp_c) ||
                !real_number(part[2], &entry.rh_pct) ||
                !unsigned_number(part[3], 16, UINT32_MAX, &switches)) return line_number;
            entry.tick = (int)tick;
            entry.switches = (uint32_t)switches;
            if ((scenario->count == 0 && entry.tick != 0) ||
                (scenario->count > 0 && entry.tick <= scenario->lines[scenario->count-1].tick))
                return line_number;
            scenario->lines[scenario->count++] = entry;
        }
    }
    if (ferror(input) || !have_start || scenario->count == 0) return line_number + 1;
    return 0;
}
const scenario_line_t *scenario_at(const scenario_t *scenario, int tick) {
    if (scenario == NULL || scenario->count == 0 || tick < scenario->lines[0].tick) return NULL;
    size_t i = 0;
    while (i + 1 < scenario->count && scenario->lines[i+1].tick <= tick) ++i;
    return &scenario->lines[i];
}
