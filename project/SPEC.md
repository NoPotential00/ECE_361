# Kiln controller specification

## Events and transitions

The current state is IDLE initially. Commands are rising switch edges, enqueued in bit order START, ABORT, RESET when multiple switches rise together. A maximum of four commands wait in a ring; a new command arriving when full is dropped and counted. At most one command is removed each tick, including on an overheated tick. Commands without a listed effect are consumed and ignored. A held switch produces only one command until released and pressed again.

| State | Event | Next | Action |
|---|---|---|---|
| IDLE | START | RAMP | Begin heating |
| RAMP | PEAK | SOAK | Record SOAK entry timestamp |
| RAMP, SOAK | ABORT | COOL | Turn elements off |
| SOAK | SOAK_DONE | COOL | Turn elements off |
| COOL | COOL_DONE | IDLE | None |
| FAULT | RESET | IDLE | Clear fault only when temperature is at most 98.0 |
| Any | OVERHEAT | FAULT | Turn elements off |
| Any | Any other event | Same state | None |

```text
 IDLE --START--> RAMP --PEAK--> SOAK --180 seconds--> COOL --below 10--> IDLE
                   |             |                      ^
                   +---ABORT-----+----------------------+
 Any state --temperature > 98--> FAULT --RESET, temperature <= 98--> IDLE
```

Each tick the program reads the rounded sensor and switch registers, queues edges, and removes one command. Temperature above 98.0 overrides the command, including RESET; the removed command is discarded. Otherwise the command is applied, then at most one automatic event is applied based on the resulting state. Thus START can enter SOAK immediately if the reading is already at least 95.0, and ABORT can reach IDLE immediately if the kiln is already below 10.0. START in RAMP, SOAK, COOL, or FAULT, ABORT in IDLE, COOL, or FAULT, and RESET outside FAULT do nothing. A queued command is interpreted in the state reached when it is removed. SOAK ends at the first tick at least 180 seconds after entering it. SOAK heats only below 94.0; RAMP heats at all temperatures until it transitions. The HOT LED is on above 10.0, and exactly 10.0 stays in COOL but is not HOT. No humidity thresholds are used.

Event detection is in `main.c` because it already owns the per-tick input, prior switch levels, queue, and scenario clock. The table in `fsm.c` is independent of the hardware and maps state/event pairs to next state and action. The world setters are used only in replay and tests.

## Storage and queue

`record_t` holds a `reading_t` (UTC timestamp, temperature, humidity), a state, and a status word. `record_compare` orders by state and then timestamp; equal keys are duplicates and are rejected. An in-order tree walk groups states in enum order and sorts each state by timestamp, rather than yielding overall chronological order. Store height counts nodes on the longest root-to-leaf path; empty is zero. The tree is unbalanced, so insertion, search, and height may be O(n), with O(n) storage.

The queue uses a fixed array ring because its maximum capacity is known and it needs no per-command allocations. Enqueue, dequeue, peek, count, empty/full checks, and dropped-count lookup are O(1); creation allocates once and destruction is O(1). A linked queue with head and tail also gives O(1) enqueue and dequeue and O(1) peek/count if a count is maintained, but needs allocation and a pointer per node, while destruction is O(n). The ring uses four fixed slots and avoids allocation failure during operation.

## Report and status

The report reads records via the store's public walk, sorts them by timestamp, and attributes the elapsed seconds between consecutive readings to the earlier reading's state. It stops at the final reading, so a state first entered at the final reading gets zero seconds. All five states appear in enum order, including those with zero duration. Percentages divide each state's seconds by total elapsed seconds; if total is zero every percentage is 0.0%. Replay creates one record every second, and the report supports gaps by assigning the whole interval to the earlier state.

The status word uses bits 0–2 for the state enum, bit 3 for ELEMENTS, bit 4 for HOT, and bit 5 for a nonempty command queue after one command has been removed; bits 6–31 are zero. The HW1 `set_field` and `get_field` functions pack and unpack fields. RGB colors are IDLE green (0,255,0), RAMP red (255,0,0), SOAK orange (255,128,0), COOL blue (0,0,255), and FAULT magenta (255,0,255).

## Time and input

Scenario time is UTC Unix time. Tick zero is the first reading; each subsequent tick adds one second. Values hold until the next specified tick, and replay ends at the final specified tick. A scenario must start with `start` and contain a tick-zero row, then strictly increasing ticks. Temperatures must be in the modeled -50 to 150 range, humidity 0 to 100, and switch values 0 to 7. Invalid lines, timestamps that cannot be represented, allocation failures, and hardware errors terminate the program with an error. With a signed 32-bit `time_t`, timestamps after 2038-01-19 03:14:07 UTC cannot be represented; this program detects overflow and stops instead of wrapping the clock.

## State design

The five states express the operating sequence and distinguish an emergency shutdown from ordinary cooling, making traces easy to understand. They omit a paused state, but this particular kiln's assigned switches have no pause command. A real kiln would need a separate safe reset policy and independent hardware protection; the modeled controller follows the assigned behavior.
