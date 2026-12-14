#include "../AnalogAlarm/Alarm.h"
#include <cassert>

int main() {
  Alarm a;
  for (int i = 0; i < 7; ++i) a.push(700);
  assert(!a.ready() && !a.active());
  assert(!a.push(1024) && !a.ready());
  a.push(700);
  assert(a.active() && a.ready());
  for (int i = 0; i < 8; ++i) a.push(650);
  assert(a.active() && a.average() == 650);
  for (int i = 0; i < 8; ++i) a.push(620);
  assert(!a.active());
  a.push(1023);
  assert(!a.active() && a.average() == 670);
}
