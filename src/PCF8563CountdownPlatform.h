// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>
namespace pcf8563countdown_time {
namespace platform {
int64_t wallUs();
int64_t uptimeUs();
void pauseMs(uint32_t ms);
bool setWall(int64_t epochUs);
}
}
