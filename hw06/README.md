# Homework 6: register replay

On Linux, install GCC and GNU make, then run from this directory:

```sh
make
./replay scenarios/toggles.txt
make test
make clean
```

On Windows, install MinGW-w64 GCC and GNU make and put their executable
directories on PATH. Run in PowerShell:

```powershell
mingw32-make
.\replay.exe scenarios/toggles.txt
mingw32-make test
mingw32-make clean
```

If your GNU make is named `make`, use that instead of `mingw32-make`.
The Makefile detects Windows through `OS=Windows_NT`, uses `.exe` names,
and runs the Windows regression script with the built-in Windows PowerShell.
Windows builds and tests do not require Bash or Unix utilities. Linux uses
the shell regression script with `diff` and `mktemp`. Both compare the same
expected traces; Windows comparisons normalize CRLF to LF line endings.

## Modules

- [sensor.c](sensor.c) reads both registers, masks to 20 bits, converts using
  the AHT20 formulas, and rounds to tenths. It updates the caller only after
  both reads succeed. `round` requires linking with `-lm` on Unix.
- [panel.c](panel.c) detects edges with AND and complement. LED changes read
  the existing register before changing one bit, preserving every other LED.
  Unsigned shifts also support LED 31. I/O errors propagate to the caller.
- [scenario.c](scenario.c) loads up to 1000 entries without allocation and
  returns the physical line number of the first error. Lookup holds the last
  entry until the next entry.
- [main.c](main.c) sets the simulated inputs, reads through the register API,
  toggles on presses, and advances the clock by one second per tick. UTC
  formatting uses `gmtime` and `strftime`; no wall clock or delays are used.

## Scenario format and choices

```text
start 1791273600 # Unix timestamp, UTC
0 21.5 40 0x0
2 91.0 50 0x1
```

Blank lines and inline `#` comments are accepted. The first entry must be
at tick 0 so every replay tick has defined inputs. Later ticks must strictly
increase and fit a nonnegative int. Switches are hexadecimal 32-bit values;
the emulator masks to its four configured switches. Sensor values must be
finite; the supplied emulator clamps values outside its hardware range.
The start timestamp must fit time_t. Extra fields, duplicate starts, and
lines longer than the 511-character input buffer are rejected. Missing data
at EOF reports the next physical line. A failed load leaves the scenario
unsuitable for replay. `scenario_at` returns NULL before tick 0 or when empty.

## Verification and study

[tests/test_hw06.c](tests/test_hw06.c) prints PASS/FAIL per unit test and
returns failure if any test fails. [regress.sh](regress.sh) on Linux and
[regress.ps1](regress.ps1) on Windows compare two full
traces with checked-in expectations: held/repeated/simultaneous switches,
sensor thresholds, and the UTC February-to-March midnight rollover.
Expected traces were calculated independently of the replay executable.

For the Shine, practice explaining why conversion rounds before threshold
comparisons, why both reads must succeed before assigning a reading, why
`now & ~before` detects presses, and why LED writes use read-modify-write.
The optional ungraded project integration is left for a separate step.
