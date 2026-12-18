/**
 * @file example_no_suite.c
 * @brief Example running standalone tests without explicit suites.
 */

/* clang-format off */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */

/**
 * @brief Standalone failing test case.
 * @return greatest_test_res status.
 */
TEST standalone_fail(void) { FAILm("(expected failure)"); }

/**
 * @brief Standalone passing test case.
 * @return greatest_test_res status.
 */
TEST standalone_pass(void) { PASS(); }

/**
 * @brief Standalone skipped test case.
 * @return greatest_test_res status.
 */
TEST standalone_skip(void) { SKIPm("skipped"); }

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point running standalone tests without a suite.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return Non-zero exit code due to expected failure.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_TEST(standalone_fail);
  RUN_TEST(standalone_pass);
  RUN_TEST(standalone_skip);

  GREATEST_MAIN_END();
}
