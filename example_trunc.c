/**
 * @file example_trunc.c
 * @brief Example testing test name and suffix truncation.
 */

/* clang-format off */
/** @brief Make the buffer size VERY small, to check truncation */
#define GREATEST_TESTNAME_BUF_SIZE 8
#include "greatest.h"
/* clang-format on */

/** @brief Internal test helper or definition. */
TEST t(void) { PASS(); }

/** @brief Internal test helper or definition. */
TEST abcdefghijklmnopqrstuvwxyz(void) { PASS(); }

/** @brief Internal test helper or definition. */
SUITE(suite) {
  size_t i;
  char buf[10];
  memset(buf, 0x00, sizeof(buf));
  for (i = 0; i < sizeof(buf); i++) {
    if (i > 0) {
      buf[i - 1] = 'x';
    }
    greatest_set_test_suffix(buf);
    RUN_TEST(t);
  }

  RUN_TEST(abcdefghijklmnopqrstuvwxyz);
}

/** @brief Internal test helper or definition. */
GREATEST_MAIN_DEFS();

/** @brief Internal test helper or definition. */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(suite);

  GREATEST_PRINTF("sizeof(greatest_info): " GREATEST_ULONG_FMT "\n",
                  (unsigned long)sizeof(greatest_info));
  GREATEST_MAIN_END();
}
