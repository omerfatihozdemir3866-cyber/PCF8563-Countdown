# PCF8563Countdown

[![Checks](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/actions) · [Türkçe](README.tr.md) · [PCF8563 datasheet](https://www.nxp.com/docs/en/data-sheet/PCF8563.pdf) · [MIT](LICENSE)

Plan and run PCF8563 hardware countdowns using four selectable timer frequencies. Calculate nominal periods, poll events and preserve alarm flags on ESP32.

**Experimental 0.1.0.** Register simulation only. Physical verification on PCF8563 hardware is pending.

## Quick start

Install [the tagged ZIP](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/archive/refs/tags/v0.1.0.zip) using Arduino IDE → Sketch → Include Library → Add .ZIP Library. Select an ESP32 board with Arduino-ESP32 3.x. Open [QuickStart](examples/QuickStart/QuickStart.ino) and set the serial monitor to 115200 baud.

Use the board's SDA and SCL pins, a common ground and 3.3 V compatible signals. Verify power and pull-ups against the board schematic. Address 0x51 does not establish the identity of the chip. Check the part number before use. Call `Wire.begin()` first. Pass another initialized TwoWire instance to the constructor to use a separate bus.

## Usage

Call `plan(microseconds, result)` to preview the selected rate and nominal period without writing. Inputs range from 1 µs through 255 minutes. Intervals round up to whole ticks at 4096 Hz, 64 Hz, 1 Hz or one tick per minute. Nominal durations are reported to the nearest µs. First-cycle phase and bus latency affect real timing. The example reconfigures the hardware timer. `start(us)` replaces its previous configuration and clears TF. Poll with `poll(elapsed)`, acknowledge with `clearFlag()` and disable with `stop()`. The timer repeats. Multiple expirations can merge into a single flag. Alarm flags and interrupt enables are preserved. Choose one owner for this timer.

This standalone library can share a module with [Universal RTC NTP Sync](https://github.com/omerfatihozdemir3866-cyber/Universal-RTC-NTP-Sync) for timekeeping. No NTP connection or additional library is required here. Serialize bus operations. Always check return values.

## Verification

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests -Isrc tests/test.cpp -o /tmp/test
/tmp/test
```

[Tests](tests/test.cpp) use a simulated register bus. CI also compiles the example on ESP32-S3 and Deneyap Kart v2. Hardware reports with chip marking, board, core version and sanitized serial output are welcome.
