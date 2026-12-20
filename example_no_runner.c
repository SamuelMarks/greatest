/**
 * @file example_no_runner.c
 * @brief Example using greatest without GREATEST_MAIN_BEGIN/END.
 */

/* clang-format off */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */

/**
 * @brief Standalone passing test case.
 * @return greatest_test_res status.
 */
TEST standalone_pass(void) { PASS(); }

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Standalone entry point exercising greatest without CLI runner.
 * @return 0 when all tests pass, non-zero otherwise.
 */
int main(void) {
  struct greatest_report_t report = {0U, 0U, 0U, 0U};

  GREATEST_INIT();

  RUN_TEST(standalone_pass);

  GREATEST_PRINTF("\nStandard report, as printed by greatest:\n");
  GREATEST_PRINT_REPORT();

  GREATEST_GET_REPORT(&report);

  GREATEST_PRINTF("\nCustom report:\n");
  GREATEST_PRINTF(
      "pass " GREATEST_UINT_FMT ", fail " GREATEST_UINT_FMT
      ", skip " GREATEST_UINT_FMT ", assertions " GREATEST_UINT_FMT "\n",
      report.passed, report.failed, report.skipped, report.assertions);

  return ALL_PASSED() ? 0 : 1;
}
