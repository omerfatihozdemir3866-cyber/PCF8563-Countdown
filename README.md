# PCF8563Countdown

[![Checks](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/actions) · [Türkçe](README.tr.md) · [PCF8563 datasheet](https://www.nxp.com/docs/en/data-sheet/PCF8563.pdf) · [MIT](LICENSE)

Plan and run PCF8563 hardware countdowns using four selectable timer frequencies. Calculate nominal periods, poll events and preserve alarm flags on ESP32.

**Experimental 0.3.3.** Register simulation only. Physical verification on PCF8563 hardware is pending.

**Local time.** The RTC stores UTC. Examples that print the time show local time with UTC beside it: `2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)`. Set `UTC_OFFSET_MINUTES` at the top of the sketch. The default is 180 (Türkiye, UTC+3). Use 0 for UTC. Daylight saving changes are not automatic.

## Set up Wi-Fi from a phone

1. Only [PhoneSetup](examples/PhoneSetup/PhoneSetup.ino) requires **WiFiManager** by tzapu (2.0.17). Install it through Arduino Library Manager. Check the chip and pins before uploading. A successful network sync writes UTC to the RTC.
2. Open a trusted serial monitor at 115200 baud and restart. If saved Wi-Fi fails, join the printed `RTC-Clock-Setup-…` network using its temporary key. Stay connected even if your phone reports no internet.
3. Open [192.168.4.1](http://192.168.4.1/) if the portal does not appear. Choose EN or TR, select your 2.4 GHz network, enter its password and tap **Connect**. Credentials are stored on the ESP32. No home Wi-Fi password goes into the sketch.
4. The setup window lasts 180 seconds. Restart to retry. A valid RTC remains readable during setup and offline. Keep serial logs private. Phone setup still needs a physical hardware test.
5. After the portal closes or Wi-Fi drops, PhoneSetup retries a saved network immediately and every 30 seconds while offline. No extra attempts run during setup. Restart to provision if no network is saved.

## Quick start

Install [the tagged ZIP](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/archive/refs/tags/v0.3.3.zip) using Arduino IDE → Sketch → Include Library → Add .ZIP Library. Select an ESP32 board with Arduino-ESP32 3.x. Open [QuickStart](examples/QuickStart/QuickStart.ino) and set the serial monitor to 115200 baud.

Use the board's SDA and SCL pins, a common ground and 3.3 V compatible signals. Verify power and pull-ups against the board schematic. Address 0x51 does not establish the identity of the chip. Check the part number before use. Call `Wire.begin()` first. Pass another initialized TwoWire instance to the constructor to use a separate bus.

## Usage

Call `plan(microseconds, result)` to preview the selected rate and nominal period without writing. Inputs range from 1 µs through 255 minutes. Intervals round up to whole ticks at 4096 Hz, 64 Hz, 1 Hz or one tick per minute. Nominal durations are reported to the nearest µs. First-cycle phase and bus latency affect real timing. The example reconfigures the hardware timer. `start(us)` replaces its previous configuration and clears TF. Poll with `poll(elapsed)`, acknowledge with `clearFlag()` and disable with `stop()`. The timer repeats. Multiple expirations can merge into a single flag. Alarm flags and interrupt enables are preserved. Choose one owner for this timer.

## Automatic timekeeping (0.3.3)

[AutoSync](examples/AutoSync/AutoSync.ino) works without another RTC library. QuickStart retains its original behavior. Set Wi-Fi credentials in your local copy only, or leave the SSID empty for RTC-only use. Check the chip before enabling writes.

- Include `<PCF8563CountdownTime.h>`, create `pcf8563countdown_time::AutoClock clockService;` and call `clockService.poll(WiFi.status() == WL_CONNECTED)` in the loop after `Wire.begin()`. The application manages Wi-Fi.
- At offline startup, a valid ticking RTC restores ESP32 time. `read(t)` always reads the chip. Retention needs backup power and a valid calendar. An invalid or stopped clock cannot restore time.
- A fresh NTP fix sets the RTC in UTC (2000–2099, 24-hour format) and verifies readback. Updates run every six hours. A network timeout leaves the RTC untouched and schedules a retry in five minutes. Invalid offline starts retry after 30 seconds.
- After a sync, `lastSample(s)` returns the pre-adjustment measurement if available. Check `s.hasDrift` before using `s.ppm` and `s.secondsPerDay`. Positive means fast. Each successful correction starts a new baseline in RAM. A reboot loses it. Network jitter affects accuracy.
- Use one task and one owner of ESP32 SNTP. A due poll can block for the network timeout (default 8 seconds) plus several seconds for RTC edges. Hardware and live network validation are pending.

## Verification

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests -Isrc tests/test.cpp -o /tmp/test
/tmp/test
```

[Tests](tests/test.cpp) use a simulated register bus. CI also compiles the example on ESP32-S3 and Deneyap Kart v2. Hardware reports with chip marking, board, core version and sanitized serial output are welcome.
