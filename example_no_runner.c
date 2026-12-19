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
  struct greatest_report_t report;
  greatest_err_t rc;

  rc = greatest_init();
  if (rc != GREATEST_ERR_SUCCESS) {
    GREATEST_FPRINTF(stderr, "greatest_init failed: " GREATEST_INT_FMT "\n",
                     (int)rc);
    return EXIT_FAILURE;
  }

  RUN_TEST(standalone_pass);

  GREATEST_PRINTF("\nStandard report, as printed by greatest:\n");
  rc = greatest_print_report();
  if (rc != GREATEST_ERR_SUCCESS) {
    GREATEST_FPRINTF(stderr,
                     "greatest_print_report failed: " GREATEST_INT_FMT "\n",
                     (int)rc);
    return EXIT_FAILURE;
  }

  rc = greatest_get_report(&report);
  if (rc != GREATEST_ERR_SUCCESS) {
    GREATEST_FPRINTF(
        stderr, "greatest_get_report failed: " GREATEST_INT_FMT "\n", (int)rc);
    return EXIT_FAILURE;
  }

  GREATEST_PRINTF("\nCustom report:\n");
  GREATEST_PRINTF(
      "pass " GREATEST_UINT_FMT ", fail " GREATEST_UINT_FMT
      ", skip " GREATEST_UINT_FMT ", assertions " GREATEST_UINT_FMT "\n",
      report.passed, report.failed, report.skipped, report.assertions);

  return report.failed > 0U ? 1 : 0;
}
