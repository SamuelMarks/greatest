/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
/* clang-format off */
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4702)
#pragma warning(disable: 4127)
#endif
#include "greatest.h"
/* clang-format on */
/* Declare a local suite. */
SUITE(other_suite);

TEST blah(void) { PASS(); }

TEST todo(void) { SKIPm("TODO"); }

GREATEST_SUITE(other_suite) {
  RUN_TEST(blah);
  RUN_TEST(todo);
}
