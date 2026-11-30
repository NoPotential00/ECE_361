#ifndef STATUS_H
#define STATUS_H
#include <stdint.h>
#include "fsm.h"
uint32_t status_pack(state_t state, int elements, int hot, int pending);
#endif
