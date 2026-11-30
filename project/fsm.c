#include "fsm.h"
#define T(s) {s, ACTION_NONE}
#define S {SOAK, ACTION_ENTER_SOAK}
const transition_t transitions[STATE_COUNT][EVENT_COUNT] = {
/*                 none     start    abort    reset    peak  soak done cool done overheat */
[IDLE]  = {T(IDLE), T(RAMP), T(IDLE), T(IDLE), T(IDLE), T(IDLE), T(IDLE), T(FAULT)},
[RAMP]  = {T(RAMP), T(RAMP), T(COOL), T(RAMP), S,       T(RAMP), T(RAMP), T(FAULT)},
[SOAK]  = {T(SOAK), T(SOAK), T(COOL), T(SOAK), T(SOAK), T(COOL), T(SOAK), T(FAULT)},
[COOL]  = {T(COOL), T(COOL), T(COOL), T(COOL), T(COOL), T(COOL), T(IDLE), T(FAULT)},
[FAULT] = {T(FAULT),T(FAULT),T(FAULT),T(IDLE),T(FAULT),T(FAULT),T(FAULT),T(FAULT)}
};
state_t fsm_transition(state_t state, event_t event) {
    if (state < IDLE || state >= STATE_COUNT || event < EV_NONE || event >= EVENT_COUNT) return FAULT;
    return transitions[state][event].next;
}
const char *state_name(state_t state) {
    static const char *names[] = {"IDLE", "RAMP", "SOAK", "COOL", "FAULT"};
    return state >= IDLE && state < STATE_COUNT ? names[state] : "INVALID";
}
