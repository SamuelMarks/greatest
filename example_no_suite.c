/* clang-format off */
#include <assert.h>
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
TEST standalone_fail(void) { FAILm("(expected failure)"); }

TEST standalone_pass(void) { PASS(); }

TEST standalone_skip(void) { SKIPm("skipped"); }

/* Add all the definitions that need to be in the test runner's main file. */
GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN(); /* command-line arguments, initialization. */
  /* If tests are run outside of a suite, a default suite is used. */
  RUN_TEST(standalone_fail);
  RUN_TEST(standalone_pass);
  RUN_TEST(standalone_skip);

  GREATEST_MAIN_END(); /* display results */
}
