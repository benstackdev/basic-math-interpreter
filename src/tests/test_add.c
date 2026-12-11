#include <stdio.h>
#include "../../include/snow.h"

int add (int a, int b) {
  return a + b;
}

describe(add) {
  it("1 + 1 = 2") {
    asserteq(add(1, 1), 2);
  }
}

snow_main();
