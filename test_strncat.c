/**
 * @file test_strncat.c
 * @brief Test program verifying bounded string concatenation behavior.
 */

/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "greatest.h"
/* clang-format on */

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Verify bounded string copy and single-byte concatenation.
 * @return greatest_test_res status.
 */
TEST strncat_bounded_copy(void) {
  char buf[16];
  memset(buf, 0, sizeof(buf));
#if defined(_MSC_VER) && _MSC_VER >= 1400
  ASSERT_EQ(0, strcpy_s(buf, sizeof(buf), "abcdef"));
#else
  strcpy(buf, "abcdef");
#endif
  buf[6] = '_';
  buf[7] = '\0';
#if defined(_MSC_VER) && _MSC_VER >= 1400
  ASSERT_EQ(0, strncat_s(buf, sizeof(buf), "xyz", 1));
#else
  strncat(buf, "xyz", 1);
#endif
  ASSERT_STR_EQ("abcdef_x", buf);
  PASS();
}

/**
 * @brief Entry point for strncat test.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 on success.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_TEST(strncat_bounded_copy);
  GREATEST_MAIN_END();
}
