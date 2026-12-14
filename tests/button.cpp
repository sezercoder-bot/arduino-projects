#include "../ButtonCounter/Debouncer.h"
#include <cassert>

int main() {
  Debouncer b;
  assert(!b.update(true, 0));
  assert(!b.update(false, 8));
  assert(!b.update(true, 12));
  assert(!b.update(true, 36));
  assert(b.update(true, 37));
  assert(!b.update(true, 990));
  assert(!b.update(false, 1000));
  assert(!b.update(false, 1025));
  assert(!b.update(true, 1100));
  assert(b.update(true, 1125));

  Debouncer wrap;
  assert(!wrap.update(true, UINT32_MAX - 14));
  assert(!wrap.update(true, 9));
  assert(wrap.update(true, 10));
}
