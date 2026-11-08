/**
 * @file example_suite.c
 * @brief Separate compilation unit defining other_suite.
 */

/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */
/** @brief Declare a local suite. */
SUITE(other_suite);

/** @brief Internal test helper or definition. */
TEST blah(void) { PASS(); }

/** @brief Internal test helper or definition. */
TEST todo(void) { SKIPm("TODO"); }

/** @brief Internal test helper or definition. */
GREATEST_SUITE(other_suite) {
  RUN_TEST(blah);
  RUN_TEST(todo);
}
