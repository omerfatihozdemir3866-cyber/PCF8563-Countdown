// SPDX-License-Identifier: MIT
#pragma once
#include <Arduino.h>
#include <Wire.h>

class PCF8563Countdown {
 public:
  explicit PCF8563Countdown(TwoWire &bus = Wire) : bus_(bus) {}
  struct Plan {
    uint8_t source, ticks;
    uint64_t nominalUs;
  };

  // Round up to the shortest representable nominal interval.
  static bool plan(uint64_t us, Plan &out) {
    if (!us || us > 15300000000ULL) return false;
    const uint16_t hz[] = {4096, 64, 1};
    for (uint8_t i=0; i<3; ++i) {
      const uint64_t count = (us * hz[i] + 999999) / 1000000;
      if (count <= 255) {
        out = {i, uint8_t(count), (count * 1000000 + hz[i]/2) / hz[i]};
        return true;
      }
    }
    const uint64_t count = (us + 59999999) / 60000000;
    out = {3, uint8_t(count), count * 60000000};
    return true;
  }

  bool start(uint64_t us) {
    Plan p;
    if (!plan(us, p) || !stop() || !clearFlag()) return false;
    if (!store(0x0F, &p.ticks, 1)) return false;
    const uint8_t control = 0x80 | p.source;
    return store(0x0E, &control, 1);
  }
  bool stop() {
    const uint8_t idle = 3;
    return store(0x0E, &idle, 1);
  }
  bool poll(bool &elapsed) {
    uint8_t flags;
    if (!fetch(1, &flags, 1)) return false;
    elapsed = (flags & 4) != 0;
    return true;
  }
  bool clearFlag() {
    uint8_t flags;
    if (!fetch(1, &flags, 1)) return false;
    // AF is write-zero-to-clear. Preserve TI_TP, AIE and TIE.
    flags = (flags & 0x13) | 8;
    return store(1, &flags, 1);
  }

 private:
  TwoWire &bus_;
  static constexpr uint8_t address = 0x51;
  bool fetch(uint8_t reg, uint8_t *dst, size_t n) {
    bus_.beginTransmission(address);
    const bool queued = bus_.write(reg) == 1;
    if (bus_.endTransmission(!queued) || !queued) return false;
    if (bus_.requestFrom(address, n, true) != n) return false;
    for (size_t i=0; i<n; ++i) {
      const int v = bus_.read();
      if (v < 0) return false;
      dst[i] = uint8_t(v);
    }
    return true;
  }
  bool store(uint8_t reg, const uint8_t *data, size_t n) {
    bus_.beginTransmission(address);
    const bool queued = bus_.write(reg)==1 && bus_.write(data,n)==n;
    return bus_.endTransmission()==0 && queued;
  }
};
