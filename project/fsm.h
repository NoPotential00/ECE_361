#ifndef FSM_H
#define FSM_H
#include <time.h>
typedef enum { IDLE, RAMP, SOAK, COOL, FAULT, STATE_COUNT } state_t;
typedef enum { EV_NONE, EV_START, EV_ABORT, EV_RESET, EV_PEAK, EV_SOAK_DONE, EV_COOL_DONE, EV_OVERHEAT, EVENT_COUNT } event_t;
typedef enum { ACTION_NONE, ACTION_ENTER_SOAK } action_t;
typedef struct { state_t next; action_t action; } transition_t;
extern const transition_t transitions[STATE_COUNT][EVENT_COUNT];
state_t fsm_transition(state_t state, event_t event);
const char *state_name(state_t state);
#endif
