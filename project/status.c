#include "status.h"
#include "bits.h"
uint32_t status_pack(state_t state, int elements, int hot, int pending) {
    uint32_t word = set_field(0, 0, 3, (uint32_t)state);
    word = set_field(word, 3, 1, (uint32_t)elements);
    word = set_field(word, 4, 1, (uint32_t)hot);
    return set_field(word, 5, 1, (uint32_t)pending);
}
