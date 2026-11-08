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
/** @brief Internal test helper or definition. */
TEST standalone_pass(void) { PASS(); }

/** @brief Add all the definitions that need to be in the test runner's main
 * file. */
GREATEST_MAIN_DEFS();

/** @brief Internal test helper or definition. */
int main(int argc, char **argv) {
  struct greatest_report_t report;
  (void)argc;
  (void)argv;

  /* Initialize greatest, but don't build the CLI test runner code. */
  GREATEST_INIT();

  RUN_TEST(standalone_pass);

  /* Print report, but do not exit. */
  GREATEST_PRINTF("\nStandard report, as printed by greatest:\n");
  GREATEST_PRINT_REPORT();

  greatest_get_report(&report);

  GREATEST_PRINTF("\nCustom report:\n");
  GREATEST_PRINTF(
      "pass " GREATEST_UINT_FMT ", fail " GREATEST_UINT_FMT
      ", skip " GREATEST_UINT_FMT ", assertions " GREATEST_UINT_FMT "\n",
      report.passed, report.failed, report.skipped, report.assertions);

  return report.failed > 0 ? 1 : 0;
}
