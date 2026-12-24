# Real-time clock

- The SM5xx games keep time in their own RAM.
- MAME always starts them at 12:00.
- LCD Lab presses Time, then writes the system time into the game's clock RAM when content starts.
- It also writes the time when a save state is loaded in the first five seconds.
- Frontends load a state this way when they resume an autosave.

## Layouts

- Each game stores its clock in its own way.
- Every game needs a layout in `src/content/rtc_layouts.inc`, for example:

  ```c
  {"gnw_helmet", {1, 0x36, 0x37, 0x38, 0x39, 0x0, 0x0, 0x8, 0xff, 0, 0, 0, 0x3a, 0x3b, 0}},
  ```

- The first field marks the layout as present.
- The next four fields are the RAM addresses of the hour tens, hour units, minute tens and minute units.
- The next three fields are the base, AM and PM bits.
- The hour tens nibble is `base | digit | (pm ? PM : AM)`.
- The next three fields give a separate AM/PM nibble and its AM and PM values.
- An AM/PM address of `0xff` means there is no separate nibble.
- The next field marks a clock with hours from 0 to 23.
- The next two fields are the RAM addresses of the second tens and second units.
- The last field is the number of extra Time presses before the clock runs.
- `vesarif` needs one.

## Starting a clock

- Some games redraw the time only when the minute changes.
- The core writes the minute before the current one with 59 seconds and runs the game for 1.25 seconds.
- The minute rolls over and the game draws the current time.
- The core then writes the exact time with its seconds, so later minutes change with the system clock.

## Finding layouts

```sh
make tools
build/rtc_find sets/*.zip >> src/content/rtc_layouts.inc
```

- `rtc_find` only looks at sets with a Time button.
- It boots each game the same way the core does.
- It reads RAM once a minute for 70 emulated minutes to find the minute nibbles.
- It writes 59 into the minute nibbles and lets the hour roll over 24 times.
- The nibbles that change with each hour give the hour digits and the AM/PM storage.
- It reads RAM once a second for 130 seconds to find the second nibbles.
- It tries again with up to four extra Time presses when it finds nothing.
- It writes test times with the core's own code.
- It checks the game keeps each test time:
  - 3:47 PM moves to 3:48 PM.
  - 9:59 moves to 10:00.
  - 11:59 AM moves to 12:00 PM.
  - 11:59 PM moves to 12:00 AM.
  - 12:59 moves to 1:00.
- It checks 59 seconds roll the minute within 2 seconds and 0 seconds take a full minute.
- It checks two different times give two different LCD pictures.
- It prints a layout only when every check passes.
