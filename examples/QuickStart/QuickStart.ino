#include <PCF8563Countdown.h>
PCF8563Countdown device;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(100000);
}

void loop() {
  static bool running = false;
  if (!running) {
    running = device.start(10000000ULL);
    if (!running) { Serial.println("Timer setup failed"); delay(5000); }
    return;
  }
  bool elapsed;
  if (!device.poll(elapsed)) Serial.println("Read failed");
  else if (elapsed) {
    if (device.clearFlag()) Serial.println("Nominal 10 s period elapsed");
    else Serial.println("Flag clear failed");
  }
  delay(100);
}
