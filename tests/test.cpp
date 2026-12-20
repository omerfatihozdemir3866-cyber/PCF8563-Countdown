#include <PCF8563Countdown.h>
#include <assert.h>
#include <stdio.h>
TwoWire Wire;
int main() {
  Wire.address=0x51;
  PCF8563Countdown device;
  auto r=Wire.regs;
  PCF8563Countdown::Plan p;
  assert(!device.plan(0,p) && !device.plan(15300000001ULL,p));
  assert(device.plan(1,p) && p.source==0 && p.ticks==1);
  assert(device.plan(62500,p) && p.source==1 && p.ticks==4);
  assert(device.plan(4000000,p) && p.source==2 && p.ticks==4);
  assert(device.plan(255000000,p) && p.ticks==255 && p.source==2);
  assert(device.plan(255000001,p) && p.ticks==5 && p.nominalUs==300000000);
  assert(device.plan(15300000000ULL,p) && p.ticks==255 && p.source==3);
  r[1]=0x1f;
  assert(device.start(10000000) && r[14]==0x82 && r[15]==10 && r[1]==0x1b);
  bool elapsed;
  assert(device.poll(elapsed) && !elapsed);
  r[1]|=4;
  assert(device.poll(elapsed) && elapsed);
  assert(device.clearFlag() && r[1]==0x1b);
  r[1]=4;
  assert(device.clearFlag() && r[1]==0);
  assert(device.stop() && r[14]==3);
  Wire.failAt=Wire.writes+3;
  assert(!device.start(20000) && r[14]==3);
  Wire.shortRead=true; assert(!device.poll(elapsed));
  Wire.nack=true; assert(!device.start(20000));
  puts("PCF8563Countdown simulation passed");
}
