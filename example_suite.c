/**
 * @file example_suite.c
 * @brief Separate compilation unit defining other_suite.
 */

/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */

/** @brief Declare external suite other_suite. */
SUITE(other_suite);

/**
 * @brief Passing test in external compilation unit.
 * @return greatest_test_res status.
 */
TEST blah(void) { PASS(); }

/**
 * @brief Skipped placeholder test in external compilation unit.
 * @return greatest_test_res status.
 */
TEST todo(void) { SKIPm("TODO"); }

/**
 * @brief Suite definition in separate compilation unit.
 * @return GREATEST_ERR_SUCCESS.
 */
GREATEST_SUITE(other_suite) {
  RUN_TEST(blah);
  RUN_TEST(todo);
  return GREATEST_ERR_SUCCESS;
}
