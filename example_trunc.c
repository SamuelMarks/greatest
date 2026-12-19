/**
 * @file example_trunc.c
 * @brief Example testing test name and suffix truncation.
 */

/* clang-format off */
/** @brief Very small buffer capacity to exercise truncation boundaries. */
#define GREATEST_TESTNAME_BUF_SIZE 8
#include "greatest.h"
/* clang-format on */

/**
 * @brief Short-named test case for suffix truncation checks.
 * @return greatest_test_res status.
 */
TEST t(void) { PASS(); }

/**
 * @brief Long-named test case exceeding GREATEST_TESTNAME_BUF_SIZE.
 * @return greatest_test_res status.
 */
TEST abcdefghijklmnopqrstuvwxyz(void) { PASS(); }

/**
 * @brief Suite exercising short and truncated test names and suffixes.
 * @return GREATEST_ERR_SUCCESS on success, or percolated error code.
 */
SUITE(suite) {
  size_t i;
  char buf[10];
  greatest_err_t rc;
  memset(buf, 0x00, sizeof(buf));
  for (i = 0; i < sizeof(buf); i++) {
    if (i > 0) {
      buf[i - 1] = 'x';
    }
    rc = greatest_set_test_suffix(buf);
    if (rc != GREATEST_ERR_SUCCESS) {
      GREATEST_FPRINTF(
          stderr, "greatest_set_test_suffix failed: " GREATEST_INT_FMT "\n",
          (int)rc);
      return rc;
    }
    RUN_TEST(t);
  }

  RUN_TEST(abcdefghijklmnopqrstuvwxyz);
  return GREATEST_ERR_SUCCESS;
}

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point for name truncation verification suite.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 on success.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(suite);

  GREATEST_PRINTF("sizeof(greatest_info): " GREATEST_ULONG_FMT "\n",
                  (unsigned long)sizeof(greatest_info));
  GREATEST_MAIN_END();
}
