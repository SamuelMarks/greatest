/**
 * @file 05_macros_core.h
 * @brief Core suite, test runner, shuffling, and control-flow macros.
 */

#ifndef GREATEST_INTERNAL_05_MACROS_CORE_H
/** @brief Internal include guard for 05_macros_core.h. */
#define GREATEST_INTERNAL_05_MACROS_CORE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/********************
 * Language Support *
 ********************/

/* If __VA_ARGS__ (C99) is supported, allow parametric testing
 * without needing to manually manage the argument struct. */
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) ||              \
    (defined(_MSC_VER) && _MSC_VER >= 1800)
/** @brief Marker macro indicating C99 variadic macro support. */
#define GREATEST_VA_ARGS
#endif

/**********
 * Macros *
 **********/

/**
 * @brief Define a suite function with upstream-compatible void signature.
 * Internal greatest_err_t errors percolate automatically via
 * greatest_info.suite_err into greatest_run_suite(). (The prototype duplication
 * is intentional -- it eliminates a warning from -Wmissing-declarations.)
 * @param NAME Identifier of the suite function.
 */
#define GREATEST_SUITE(NAME)                                                   \
  void NAME(void);                                                             \
  void NAME(void)

/**
 * @brief Declare a suite provided by another compilation unit.
 * @param NAME Identifier of the external suite function.
 */
#define GREATEST_SUITE_EXTERN(NAME) void NAME(void)

/**
 * @brief Start defining a test function.
 * The arguments are not included, to allow parametric testing.
 */
#define GREATEST_TEST NO_DISCARD static greatest_test_res

/**
 * @brief Execute an enum-returning runner expression, percolating failures into
 * greatest_info.suite_err when inside a SUITE body or exiting at top level.
 * @param FUNC_STR String literal naming the underlying greatest_* function.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_RUNNER_CALL(FUNC_STR, EXPR)                                   \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      greatest_err_t greatest_rc_call = (EXPR);                                \
      if (greatest_rc_call != GREATEST_ERR_SUCCESS) {                          \
        if (greatest_info.in_suite != 0U &&                                    \
            greatest_info.running_test == 0U) {                                \
          greatest_info.suite_err = greatest_rc_call;                          \
        } else {                                                               \
          GREATEST_FPRINTF(GREATEST_STDERR,                                    \
                           FUNC_STR " failed: " GREATEST_INT_FMT "\n",         \
                           (int)greatest_rc_call);                             \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Percolate a greatest_err_t expression out of a void SUITE body early.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_SUITE_TRY(EXPR)                                               \
  do {                                                                         \
    volatile greatest_err_t greatest_stry_rc = (EXPR);                         \
    if (greatest_stry_rc != GREATEST_ERR_SUCCESS) {                            \
      greatest_info.suite_err = greatest_stry_rc;                              \
      return;                                                                  \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Abort a void SUITE body immediately with an explicit greatest_err_t.
 * @param ERR Error code of type greatest_err_t.
 */
#define GREATEST_SUITE_FAIL(ERR)                                               \
  GREATEST_SUITE_TRY((ERR) != GREATEST_ERR_SUCCESS ? (ERR)                     \
                                                   : GREATEST_ERR_FAILURE)

/**
 * @brief Percolate a greatest_err_t expression inside a macro-defined callback.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_CB_TRY(EXPR)                                                  \
  do {                                                                         \
    volatile greatest_err_t greatest_cbtry_rc = (EXPR);                        \
    if (greatest_cbtry_rc != GREATEST_ERR_SUCCESS) {                           \
      greatest_info.cb_err = greatest_cbtry_rc;                                \
      return;                                                                  \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Define a zero-return per-test setup callback without udata parameter.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SETUP_CB(NAME)                                                \
  static void greatest_setup_body_##NAME(void);                                \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_setup_body_##NAME();                                              \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_setup_body_##NAME(void)

/**
 * @brief Define a zero-return per-test setup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SETUP_CB_ARG(NAME, ARG)                                       \
  static void greatest_setup_body_##NAME(void *ARG);                           \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_setup_body_##NAME(greatest_cb_u);                                 \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_setup_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return per-test teardown callback without udata
 * parameter.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_TEARDOWN_CB(NAME)                                             \
  static void greatest_teardown_body_##NAME(void);                             \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_teardown_body_##NAME();                                           \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_teardown_body_##NAME(void)

/**
 * @brief Define a zero-return per-test teardown callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_TEARDOWN_CB_ARG(NAME, ARG)                                    \
  static void greatest_teardown_body_##NAME(void *ARG);                        \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_teardown_body_##NAME(greatest_cb_u);                              \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_teardown_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return suite-level setup callback without udata.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SUITE_SETUP_CB(NAME)                                          \
  static void greatest_ssetup_body_##NAME(void);                               \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_ssetup_body_##NAME();                                             \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_ssetup_body_##NAME(void)

/**
 * @brief Define a zero-return suite-level setup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SUITE_SETUP_CB_ARG(NAME, ARG)                                 \
  static void greatest_ssetup_body_##NAME(void *ARG);                          \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_ssetup_body_##NAME(greatest_cb_u);                                \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_ssetup_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return suite-level teardown callback without udata.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SUITE_TEARDOWN_CB(NAME)                                       \
  static void greatest_steardown_body_##NAME(void);                            \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_steardown_body_##NAME();                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_steardown_body_##NAME(void)

/**
 * @brief Define a zero-return suite-level teardown callback receiving void
 * *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SUITE_TEARDOWN_CB_ARG(NAME, ARG)                              \
  static void greatest_steardown_body_##NAME(void *ARG);                       \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_steardown_body_##NAME(greatest_cb_u);                             \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_steardown_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return LIFO DEFER cleanup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * resource pointer.
 */
#define GREATEST_DEFER_CB(NAME, ARG)                                           \
  static void greatest_defer_body_##NAME(void *ARG);                           \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_defer_body_##NAME(greatest_cb_u);                                 \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_defer_body_##NAME(void *ARG)

/**
 * @brief Define an upstream-style enum-to-string callback returning const char
 * * while validating out_str and percolating greatest_err_t under the hood.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for int enum value.
 */
#define GREATEST_ENUM_STR_CB(NAME, VAL_ARG)                                    \
  static const char *greatest_enum_body_##NAME(int VAL_ARG);                   \
  NO_DISCARD static greatest_err_t NAME(int greatest_ev,                       \
                                        const char **greatest_out_str) {       \
    if (greatest_out_str == NULL) {                                            \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *greatest_out_str = greatest_enum_body_##NAME(greatest_ev);                \
    return *greatest_out_str != NULL ? GREATEST_ERR_SUCCESS                    \
                                     : GREATEST_ERR_FAILURE;                   \
  }                                                                            \
  static const char *greatest_enum_body_##NAME(int VAL_ARG)

/**
 * @brief Define an upstream-style custom equality callback returning non-zero
 * when equal (without udata parameter), wrapping greatest_equal_cb under the
 * hood.
 * @param NAME Static callback function identifier.
 * @param EXP_ARG Parameter identifier for expected const void * pointer.
 * @param GOT_ARG Parameter identifier for actual const void * pointer.
 */
#define GREATEST_EQUAL_CB(NAME, EXP_ARG, GOT_ARG)                              \
  static int greatest_eq_body_##NAME(const void *EXP_ARG,                      \
                                     const void *GOT_ARG);                     \
  NO_DISCARD static greatest_err_t NAME(                                       \
      const void *greatest_eq_e, const void *greatest_eq_g,                    \
      void *greatest_eq_u, int *greatest_out_eq) {                             \
    if (greatest_out_eq == NULL || greatest_eq_e == NULL ||                    \
        greatest_eq_g == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_udata_last = greatest_eq_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    *greatest_out_eq = greatest_eq_body_##NAME(greatest_eq_e, greatest_eq_g);  \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG)

/**
 * @brief Define an upstream-style custom equality callback with void
 * *UDATA_ARG.
 * @param NAME Static callback function identifier.
 * @param EXP_ARG Parameter identifier for expected const void * pointer.
 * @param GOT_ARG Parameter identifier for actual const void * pointer.
 * @param UDATA_ARG Parameter identifier for void * closure pointer.
 */
#define GREATEST_EQUAL_CB_UDATA(NAME, EXP_ARG, GOT_ARG, UDATA_ARG)             \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG, \
                                     void *UDATA_ARG);                         \
  NO_DISCARD static greatest_err_t NAME(                                       \
      const void *greatest_eq_e, const void *greatest_eq_g,                    \
      void *greatest_eq_u, int *greatest_out_eq) {                             \
    if (greatest_out_eq == NULL || greatest_eq_e == NULL ||                    \
        greatest_eq_g == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    *greatest_out_eq =                                                         \
        greatest_eq_body_##NAME(greatest_eq_e, greatest_eq_g, greatest_eq_u);  \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG, \
                                     void *UDATA_ARG)

/**
 * @brief Define an upstream-style custom value printer returning printf int
 * status (without udata parameter), wrapping greatest_printf_cb under the hood.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for const void * value pointer.
 */
#define GREATEST_PRINTF_CB(NAME, VAL_ARG)                                      \
  static int greatest_pr_body_##NAME(const void *VAL_ARG);                     \
  NO_DISCARD static greatest_err_t NAME(const void *greatest_pr_v,             \
                                        void *greatest_pr_u) {                 \
    if (greatest_pr_v == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_udata_last = greatest_pr_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    if (greatest_pr_body_##NAME(greatest_pr_v) < 0) {                          \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_pr_body_##NAME(const void *VAL_ARG)

/**
 * @brief Define an upstream-style custom value printer with void *UDATA_ARG.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for const void * value pointer.
 * @param UDATA_ARG Parameter identifier for void * closure pointer.
 */
#define GREATEST_PRINTF_CB_UDATA(NAME, VAL_ARG, UDATA_ARG)                     \
  static int greatest_pr_body_##NAME(const void *VAL_ARG, void *UDATA_ARG);    \
  NO_DISCARD static greatest_err_t NAME(const void *greatest_pr_v,             \
                                        void *greatest_pr_u) {                 \
    if (greatest_pr_v == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    if (greatest_pr_body_##NAME(greatest_pr_v, greatest_pr_u) < 0) {           \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_pr_body_##NAME(const void *VAL_ARG, void *UDATA_ARG)

/**
 * @brief Initialize greatest global runner state and exit on failure.
 */
#define GREATEST_INIT() GREATEST_RUNNER_CALL("greatest_init", greatest_init())

/**
 * @brief Print summary report and exit on failure.
 */
#define GREATEST_PRINT_REPORT()                                                \
  GREATEST_RUNNER_CALL("greatest_print_report", greatest_print_report())

/**
 * @brief Populate a struct greatest_report_t summary and handle errors.
 * @param REPORT_PTR Pointer to struct greatest_report_t destination.
 */
#define GREATEST_GET_REPORT(REPORT_PTR)                                        \
  do {                                                                         \
    greatest_err_t greatest_grep_rc = greatest_get_report(REPORT_PTR);         \
    if (greatest_grep_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_HANDLE_RC("greatest_get_report", greatest_grep_rc);             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Evaluate to non-zero when all executed tests passed (0 failures).
 */
#define GREATEST_ALL_PASSED()                                                  \
  ((greatest_all_passed(&greatest_info.all_passed) == GREATEST_ERR_SUCCESS &&  \
    greatest_info.all_passed != 0)                                             \
       ? 1                                                                     \
       : 0)

/**
 * @brief Query active verbosity level as an unsigned int expression.
 */
#define GREATEST_GET_VERBOSITY() ((unsigned int)greatest_info.verbosity)

/**
 * @brief Register a setup callback and percolate/exit on failure.
 * @param CB Setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SETUP_CB(CB, UDATA)                                       \
  GREATEST_RUNNER_CALL("greatest_set_setup_cb",                                \
                       greatest_set_setup_cb((CB), (UDATA)))

/**
 * @brief Register a teardown callback and percolate/exit on failure.
 * @param CB Teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_TEARDOWN_CB(CB, UDATA)                                    \
  GREATEST_RUNNER_CALL("greatest_set_teardown_cb",                             \
                       greatest_set_teardown_cb((CB), (UDATA)))

/**
 * @brief Register a suite-level setup callback and percolate/exit on failure.
 * @param CB Suite setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_SETUP_CB(CB, UDATA)                                 \
  GREATEST_RUNNER_CALL("greatest_set_suite_setup_cb",                          \
                       greatest_set_suite_setup_cb((CB), (UDATA)))

/**
 * @brief Register a suite-level teardown callback and percolate/exit on
 * failure.
 * @param CB Suite teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_TEARDOWN_CB(CB, UDATA)                              \
  GREATEST_RUNNER_CALL("greatest_set_suite_teardown_cb",                       \
                       greatest_set_suite_teardown_cb((CB), (UDATA)))

/**
 * @brief Set suite substring filter in one line.
 * @param FILTER Suite filter string (or NULL to clear).
 */
#define GREATEST_SET_SUITE_FILTER(FILTER)                                      \
  GREATEST_RUNNER_CALL("greatest_set_suite_filter",                            \
                       greatest_set_suite_filter(FILTER))

/**
 * @brief Set test substring filter in one line.
 * @param FILTER Test filter string (or NULL to clear).
 */
#define GREATEST_SET_TEST_FILTER(FILTER)                                       \
  GREATEST_RUNNER_CALL("greatest_set_test_filter",                             \
                       greatest_set_test_filter(FILTER))

/**
 * @brief Set test exclusion substring filter in one line.
 * @param FILTER Exclusion filter string (or NULL to clear).
 */
#define GREATEST_SET_TEST_EXCLUDE(FILTER)                                      \
  GREATEST_RUNNER_CALL("greatest_set_test_exclude",                            \
                       greatest_set_test_exclude(FILTER))

/**
 * @brief Apply a GoogleTest Suite.Test:-Exclude filter pattern in one line.
 * @param PATTERN Null-terminated GTest filter pattern.
 */
#define GREATEST_SET_GTEST_FILTER(PATTERN)                                     \
  GREATEST_RUNNER_CALL("greatest_set_gtest_filter",                            \
                       greatest_set_gtest_filter(PATTERN))

/**
 * @brief Enable exact name matching for suite and test filters in one line.
 */
#define GREATEST_SET_EXACT_NAME_MATCH()                                        \
  GREATEST_RUNNER_CALL("greatest_set_exact_name_match",                        \
                       greatest_set_exact_name_match())

/**
 * @brief Enable stop-at-first-failure mode in one line.
 */
#define GREATEST_STOP_AT_FIRST_FAIL()                                          \
  GREATEST_RUNNER_CALL("greatest_stop_at_first_fail",                          \
                       greatest_stop_at_first_fail())

/**
 * @brief Enable abort-on-failure mode in one line.
 */
#define GREATEST_ENABLE_ABORT_ON_FAIL()                                        \
  GREATEST_RUNNER_CALL("greatest_abort_on_fail", greatest_abort_on_fail())

/**
 * @brief Enable dry-run test listing mode in one line.
 */
#define GREATEST_SET_LIST_ONLY()                                               \
  GREATEST_RUNNER_CALL("greatest_list_only", greatest_list_only())

/**
 * @brief Set runner verbosity level in one line.
 * @param LEVEL Verbosity level (0..255).
 */
#define GREATEST_SET_VERBOSITY(LEVEL)                                          \
  GREATEST_RUNNER_CALL("greatest_set_verbosity", greatest_set_verbosity(LEVEL))

/**
 * @brief Enable a greatest_flag_t runner flag bit in one line.
 * @param FLAG Flag bitmask value.
 */
#define GREATEST_SET_FLAG(FLAG)                                                \
  GREATEST_RUNNER_CALL("greatest_set_flag", greatest_set_flag(FLAG))

/**
 * @brief Set the dynamic suffix for the next executed test in one line.
 * @param SUFFIX Null-terminated suffix string (or NULL to clear).
 */
#define GREATEST_SET_TEST_SUFFIX(SUFFIX)                                       \
  GREATEST_RUNNER_CALL("greatest_set_test_suffix",                             \
                       greatest_set_test_suffix(SUFFIX))

/**
 * @brief Enable or disable golden snapshot file update mode in one line.
 * @param ENABLE Non-zero to update snapshots, 0 to verify snapshots.
 */
#define GREATEST_SET_UPDATE_SNAPSHOTS(ENABLE)                                  \
  GREATEST_RUNNER_CALL("greatest_set_update_snapshots",                        \
                       greatest_set_update_snapshots(ENABLE))

/**
 * @brief Select active structured output report format in one line.
 * @param FMT Output format enum of type greatest_output_fmt_t.
 */
#define GREATEST_SET_OUTPUT_FORMAT(FMT)                                        \
  GREATEST_RUNNER_CALL("greatest_set_output_format",                           \
                       greatest_set_output_format(FMT))

/**
 * @brief Open a structured report output file in one line.
 * @param PATH Destination file path (use FAT16 8.3 names when targeting DOS).
 * @param FMT Output format enum of type greatest_output_fmt_t.
 */
#define GREATEST_OPEN_REPORT_FILE(PATH, FMT)                                   \
  GREATEST_RUNNER_CALL("greatest_open_report_file",                            \
                       greatest_open_report_file((PATH), (FMT)))

/**
 * @brief Close any owned structured report output file in one line.
 */
#define GREATEST_CLOSE_REPORT_FILE()                                           \
  GREATEST_RUNNER_CALL("greatest_close_report_file",                           \
                       greatest_close_report_file())

/**
 * @brief Apply GREATEST_* / GTEST_* / TEAMCITY_* environment variables in one
 * line.
 */
#define GREATEST_APPLY_ENV()                                                   \
  GREATEST_RUNNER_CALL("greatest_apply_env", greatest_apply_env())

/**
 * @brief Register a per-test LIFO cleanup callback, failing test on overflow.
 * @param CB Cleanup callback of type greatest_defer_cb.
 * @param UDATA Resource pointer passed to CB at test end.
 */
#define GREATEST_DEFER(CB, UDATA)                                              \
  do {                                                                         \
    greatest_err_t greatest_def_rc = greatest_defer_push((CB), (UDATA));       \
    if (greatest_def_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("GREATEST_DEFER registration failed");                    \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Register a heap pointer to be released via GREATEST_FREE at test end.
 * @param PTR Heap pointer to free in LIFO order.
 */
#define GREATEST_DEFER_FREE(PTR) GREATEST_DEFER(greatest_defer_free_cb, (PTR))

/**
 * @brief Execute a greatest_err_t helper inside a TEST, failing the test on
 * non-zero return without incrementing the assertion counter.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_TRY(EXPR)                                                     \
  do {                                                                         \
    greatest_err_t greatest_try_rc = (EXPR);                                   \
    if (greatest_try_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("GREATEST_TRY failed");                                   \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/** @brief Reset OOM rules and tracked heap counters inside a TEST. */
#define GREATEST_OOM_RESET() GREATEST_TRY(greatest_oom_reset())
/**
 * @brief Arm OOM fault at 1-based allocation K inside a TEST.
 * @param K 1-based allocation index (0 disables).
 * @param STICKY 1 for sticky mode, 0 for single-shot mode.
 */
#define GREATEST_OOM_FAIL_AFTER(K, STICKY)                                     \
  GREATEST_TRY(greatest_oom_fail_after((K), (STICKY)))
/**
 * @brief Arm periodic OOM fault every PERIOD allocations inside a TEST.
 * @param PERIOD Allocation cadence (0 disables).
 */
#define GREATEST_OOM_FAIL_EVERY(PERIOD)                                        \
  GREATEST_TRY(greatest_oom_fail_every(PERIOD))
/**
 * @brief Cap maximum single tracked allocation size inside a TEST.
 * @param BYTES Max bytes per single allocation (0 = unlimited).
 */
#define GREATEST_OOM_SET_MAX_SINGLE(BYTES)                                     \
  GREATEST_TRY(greatest_oom_set_max_single(BYTES))
/**
 * @brief Cap total live tracked heap budget inside a TEST.
 * @param BYTES Max live heap bytes (0 = unlimited).
 */
#define GREATEST_OOM_SET_BUDGET(BYTES)                                         \
  GREATEST_TRY(greatest_oom_set_budget(BYTES))
/**
 * @brief Populate a greatest_allocator_t vtable bound to the OOM tracker.
 * @param OUT_AL Pointer to greatest_allocator_t destination.
 */
#define GREATEST_OOM_GET_ALLOCATOR(OUT_AL)                                     \
  GREATEST_TRY(greatest_oom_get_allocator(OUT_AL))
/**
 * @brief Allocate tracked memory inside a TEST, failing the test on OOM.
 * @param SZ Number of bytes to allocate.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_ALLOC(SZ, OUT_PTR)                                        \
  GREATEST_TRY(GREATEST_TRACK_ALLOC((SZ), (OUT_PTR)))
/**
 * @brief Zero-allocate tracked array memory inside a TEST, failing on OOM.
 * @param N Element count.
 * @param SZ Element size in bytes.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_CALLOC(N, SZ, OUT_PTR)                                    \
  GREATEST_TRY(GREATEST_TRACK_CALLOC((N), (SZ), (OUT_PTR)))
/**
 * @brief Reallocate tracked memory inside a TEST, failing on OOM.
 * @param PTR Existing tracked pointer (or NULL).
 * @param SZ New size in bytes.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_REALLOC(PTR, SZ, OUT_PTR)                                 \
  GREATEST_TRY(GREATEST_TRACK_REALLOC((PTR), (SZ), (OUT_PTR)))
/**
 * @brief Free tracked memory inside a TEST, failing on double/invalid free.
 * @param PTR Tracked pointer to release.
 */
#define GREATEST_OOM_FREE(PTR) GREATEST_TRY(GREATEST_TRACK_FREE(PTR))

/**
 * @brief Initialize a greatest_spy_t call-sequence ring inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 */
#define GREATEST_SPY_INIT(SPY) GREATEST_TRY(greatest_spy_init(SPY))
/**
 * @brief Clear a greatest_spy_t call-sequence ring inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 */
#define GREATEST_SPY_CLEAR(SPY) GREATEST_TRY(greatest_spy_clear(SPY))
/**
 * @brief Record an event name into a greatest_spy_t inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 * @param EVENT Static/persistent event label string.
 */
#define GREATEST_SPY_RECORD(SPY, EVENT)                                        \
  GREATEST_TRY(greatest_spy_record((SPY), (EVENT)))

/**
 * @brief Initialize a deterministic greatest_vclock_t inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param SEC Initial whole seconds.
 * @param NSEC Initial sub-second nanoseconds.
 */
#define GREATEST_VCLOCK_INIT(CLK, SEC, NSEC)                                   \
  GREATEST_TRY(greatest_vclock_init((CLK), (SEC), (NSEC)))
/**
 * @brief Advance a greatest_vclock_t by milliseconds inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param MS Milliseconds to add.
 */
#define GREATEST_VCLOCK_ADVANCE_MS(CLK, MS)                                    \
  GREATEST_TRY(greatest_vclock_advance_ms((CLK), (MS)))
/**
 * @brief Advance a greatest_vclock_t by microseconds inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param US Microseconds to add.
 */
#define GREATEST_VCLOCK_ADVANCE_US(CLK, US)                                    \
  GREATEST_TRY(greatest_vclock_advance_us((CLK), (US)))
/**
 * @brief Query elapsed milliseconds from a greatest_vclock_t inside a TEST.
 * @param CLK Pointer to const greatest_vclock_t.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_VCLOCK_NOW_MS(CLK, OUT_MS)                                    \
  GREATEST_TRY(greatest_vclock_now_ms((CLK), (OUT_MS)))

/**
 * @brief Initialize a greatest_mock_stream_t duplex stream inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param RX Readable byte buffer (or NULL when RX_LEN == 0).
 * @param RX_LEN Readable byte length.
 * @param TX Writable byte buffer (or NULL when TX_CAP == 0).
 * @param TX_CAP Writable buffer capacity.
 */
#define GREATEST_MOCK_STREAM_INIT(S, RX, RX_LEN, TX, TX_CAP)                   \
  GREATEST_TRY(greatest_mock_stream_init((S), (RX), (RX_LEN), (TX), (TX_CAP)))
/**
 * @brief Configure per-call read/write chunk caps on a mock stream in a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param MAX_RD Maximum bytes per read (0 = unlimited).
 * @param MAX_WR Maximum bytes per write (0 = unlimited).
 */
#define GREATEST_MOCK_STREAM_SET_CHUNKING(S, MAX_RD, MAX_WR)                   \
  GREATEST_TRY(greatest_mock_stream_set_chunking((S), (MAX_RD), (MAX_WR)))
/**
 * @brief Arm deterministic I/O fault injection on a mock stream in a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param AT_OP 1-based operation index at which to fail (0 = disabled).
 * @param ERR Error enum returned when AT_OP is reached.
 */
#define GREATEST_MOCK_STREAM_INJECT_FAULT(S, AT_OP, ERR)                       \
  GREATEST_TRY(greatest_mock_stream_inject_fault((S), (AT_OP), (ERR)))
/**
 * @brief Read bytes from a greatest_mock_stream_t inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param DST Destination buffer.
 * @param MAX_LEN Maximum bytes to read.
 * @param OUT_GOT Pointer to size_t receiving bytes transferred.
 */
#define GREATEST_MOCK_STREAM_READ(S, DST, MAX_LEN, OUT_GOT)                    \
  GREATEST_TRY(greatest_mock_stream_read((S), (DST), (MAX_LEN), (OUT_GOT)))
/**
 * @brief Write bytes into a greatest_mock_stream_t inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param SRC Source byte buffer.
 * @param LEN Number of bytes requested to write.
 * @param OUT_WROTE Pointer to size_t receiving bytes transferred.
 */
#define GREATEST_MOCK_STREAM_WRITE(S, SRC, LEN, OUT_WROTE)                     \
  GREATEST_TRY(greatest_mock_stream_write((S), (SRC), (LEN), (OUT_WROTE)))

/**
 * @brief Emit a CTest/CDash integer `<DartMeasurement>` tag inside a TEST.
 * @param NAME Measurement tag name.
 * @param VAL Signed long integer measurement value.
 */
#define GREATEST_EMIT_DART_INT(NAME, VAL)                                      \
  GREATEST_TRY(greatest_emit_dart_int((NAME), (VAL)))
/**
 * @brief Emit a CTest/CDash floating-point `<DartMeasurement>` tag inside a
 * TEST.
 * @param NAME Measurement tag name.
 * @param VAL Floating-point measurement value.
 */
#define GREATEST_EMIT_DART_FLOAT(NAME, VAL)                                    \
  GREATEST_TRY(greatest_emit_dart_float((NAME), (VAL)))
/**
 * @brief Emit a CTest/CDash text `<DartMeasurement>` tag inside a TEST.
 * @param NAME Measurement tag name.
 * @param VAL Null-terminated measurement text value.
 */
#define GREATEST_EMIT_DART_TEXT(NAME, VAL)                                     \
  GREATEST_TRY(greatest_emit_dart_text((NAME), (VAL)))

/**
 * @brief Push a named context label onto the active failure breadcrumb stack.
 * @param LABEL Null-terminated string describing active loop/scope context.
 */
#define GREATEST_SCOPED_TRACE_BEGIN(LABEL)                                     \
  do {                                                                         \
    greatest_err_t greatest_stb_rc =                                           \
        greatest_trace_push(__FILE__, (unsigned int)__LINE__, (LABEL));        \
    if (greatest_stb_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("GREATEST_SCOPED_TRACE_BEGIN failed");                    \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Pop the most recently pushed context label from the breadcrumb stack.
 */
#define GREATEST_SCOPED_TRACE_END()                                            \
  do {                                                                         \
    greatest_err_t greatest_ste_rc = greatest_trace_pop();                     \
    if (greatest_ste_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("GREATEST_SCOPED_TRACE_END failed");                      \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run a suite and verify runner dispatch succeeded.
 * @param S_NAME Identifier of the suite function to execute.
 */
#define GREATEST_RUN_SUITE(S_NAME)                                             \
  do {                                                                         \
    greatest_err_t greatest_suite_rc = greatest_run_suite(S_NAME, #S_NAME);    \
    if (greatest_suite_rc != GREATEST_ERR_SUCCESS) {                           \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_run_suite failed: " GREATEST_INT_FMT "\n",    \
                       (int)greatest_suite_rc);                                \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Route a non-zero greatest_err_t into greatest_info.suite_err inside
 * an active SUITE body or exit at top level.
 * @param FUNC_STR String literal naming the failed greatest_* API.
 * @param RC Non-zero greatest_err_t error code.
 */
#define GREATEST_HANDLE_RC(FUNC_STR, RC)                                       \
  do {                                                                         \
    if (greatest_info.in_suite != 0U && greatest_info.running_test == 0U) {    \
      greatest_info.suite_err = (RC);                                          \
    } else {                                                                   \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       FUNC_STR " failed: " GREATEST_INT_FMT "\n", (int)(RC)); \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run a test in the current suite.
 * @param TEST Identifier of the zero-argument test function.
 */
#define GREATEST_RUN_TEST(TEST)                                                \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST();                                                        \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Ignore a test, don't warn about it being unused.
 * @param TEST Identifier of the test function to reference without running.
 */
#define GREATEST_IGNORE_TEST(TEST)                                             \
  GREATEST_RUNNER_CALL("greatest_ignore_test_fn",                              \
                       greatest_ignore_test_fn(0, &(TEST)))

/**
 * @brief Run a test in the current suite with one void * argument,
 * which can be a pointer to a struct with multiple arguments.
 * @param TEST Identifier of the single-argument test function.
 * @param ENV Closure argument passed to TEST.
 */
#define GREATEST_RUN_TEST1(TEST, ENV)                                          \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST(ENV);                                                     \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run a single-argument parametric test with an explicit name suffix.
 * @param TEST_FN Identifier of the single-argument test function.
 * @param ARG Argument passed to TEST_FN.
 * @param SUFFIX Null-terminated suffix string appended to #TEST_FN.
 */
#define GREATEST_RUN_TEST_WITH_SUFFIX(TEST_FN, ARG, SUFFIX)                    \
  do {                                                                         \
    GREATEST_SET_TEST_SUFFIX(SUFFIX);                                          \
    GREATEST_RUN_TEST1(TEST_FN, ARG);                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Execute a strict-C89 parametric table of struct rows without C99
 * variadic macros.
 * @param ROWS Array of test case structs.
 * @param COUNT Number of elements in ROWS.
 * @param NAME_FIELD Struct field identifier holding const char * case suffix.
 * @param TEST_FN Single-argument test function accepting pointer to row struct.
 */
#define GREATEST_RUN_TABLE(ROWS, COUNT, NAME_FIELD, TEST_FN)                   \
  do {                                                                         \
    size_t greatest_tbl_i = 0U;                                                \
    size_t greatest_tbl_n = (size_t)(COUNT);                                   \
    for (greatest_tbl_i = 0U; greatest_tbl_i < greatest_tbl_n;                 \
         greatest_tbl_i++) {                                                   \
      GREATEST_RUN_TEST_WITH_SUFFIX(TEST_FN, &((ROWS)[greatest_tbl_i]),        \
                                    (ROWS)[greatest_tbl_i].NAME_FIELD);        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run an exhaustive OOM fault-sweep callback as a reported test case.
 * @param CB Callback of type greatest_oom_target_cb.
 * @param UDATA User closure passed to CB.
 * @param STICKY 1 for sticky OOM fault mode, 0 for single-shot fault mode.
 */
#define GREATEST_RUN_OOM_TEST(CB, UDATA, STICKY)                               \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#CB, &greatest_should_run);                        \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        unsigned long greatest_oom_steps = 0UL;                                \
        greatest_err_t greatest_sweep_rc = greatest_run_oom_sweep(             \
            (CB), (UDATA), (STICKY), &greatest_oom_steps);                     \
        greatest_test_res res =                                                \
            (greatest_sweep_rc == GREATEST_ERR_SUCCESS)                        \
                ? GREATEST_TEST_RES_PASS                                       \
                : greatest_record_fail(__FILE__, (unsigned int)__LINE__,       \
                                       "exhaustive OOM sweep failed");         \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

#ifdef GREATEST_VA_ARGS
/**
 * @brief Run a parametric test with variadic arguments (C99+).
 * @param TEST Identifier of the parametric test function.
 */
#define GREATEST_RUN_TESTp(TEST, ...)                                          \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST(__VA_ARGS__);                                             \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Check if the test runner is in verbose mode. */
#define GREATEST_IS_VERBOSE() ((greatest_info.verbosity) > 0)
/** @brief Check if the test runner is in list-only mode. */
#define GREATEST_LIST_ONLY() (greatest_info.flags & GREATEST_FLAG_LIST_ONLY)
/** @brief Check if the test runner is in GoogleTest list-tests mode. */
#define GREATEST_GTEST_LIST() (greatest_info.flags & GREATEST_FLAG_GTEST_LIST)
/** @brief Check if the test runner stops at first failure. */
#define GREATEST_FIRST_FAIL() (greatest_info.flags & GREATEST_FLAG_FIRST_FAIL)
/** @brief Check if the test runner aborts on failure. */
#define GREATEST_ABORT_ON_FAIL()                                               \
  (greatest_info.flags & GREATEST_FLAG_ABORT_ON_FAIL)
/** @brief True when stop-at-first-fail is active and a failure occurred. */
#define GREATEST_FAILURE_ABORT()                                               \
  (GREATEST_FIRST_FAIL() &&                                                    \
   (greatest_info.suite.failed > 0 || greatest_info.failed > 0))

/**
 * @brief Pass the current test with a message.
 * @param MSG Optional pass message string (or NULL).
 */
#define GREATEST_PASSm(MSG)                                                    \
  return (greatest_info.msg = (MSG), GREATEST_TEST_RES_PASS)

/**
 * @brief Fail the current test with a message.
 * @param MSG Optional failure message string (or NULL).
 */
#define GREATEST_FAILm(MSG)                                                    \
  return greatest_record_fail(__FILE__, (unsigned int)__LINE__, (MSG))

/* Optional GREATEST_FAILm variant that longjmps. */
#if GREATEST_USE_LONGJMP
/** @brief Fail and longjmp without a message. */
#define GREATEST_FAIL_WITH_LONGJMP() GREATEST_FAIL_WITH_LONGJMPm(NULL)
/**
 * @brief Fail and longjmp with a message.
 * @param MSG Optional failure message string (or NULL).
 */
#define GREATEST_FAIL_WITH_LONGJMPm(MSG)                                       \
  (greatest_info.fail_file = __FILE__,                                         \
   greatest_info.fail_line = (unsigned int)__LINE__,                           \
   greatest_info.msg = (MSG),                                                  \
   longjmp(greatest_info.jump_dest, GREATEST_TEST_RES_FAIL))
#endif

/**
 * @brief Skip the current test with a message.
 * @param MSG Optional skip reason message string (or NULL).
 */
#define GREATEST_SKIPm(MSG)                                                    \
  return (greatest_info.msg = (MSG), GREATEST_TEST_RES_SKIP)

/** @brief Pass the current test without a custom message. */
#define GREATEST_PASS() GREATEST_PASSm(NULL)
/** @brief Fail the current test without a custom message. */
#define GREATEST_FAIL() GREATEST_FAILm(NULL)
/** @brief Skip the current test without a custom message. */
#define GREATEST_SKIP() GREATEST_SKIPm(NULL)

/**
 * @brief Conditionally skip the current test with a reason message.
 * @param COND Condition expression triggering skip when non-zero.
 * @param MSG Skip reason string.
 */
#define GREATEST_SKIP_IF(COND, MSG)                                            \
  do {                                                                         \
    volatile int greatest_skip_cond = !!(COND);                                \
    if (greatest_skip_cond) {                                                  \
      GREATEST_SKIPm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Check the result of a subfunction using ASSERT, recording breadcrumb
 * frame on failure.
 * @param RES Expression returning greatest_test_res.
 */
#define GREATEST_CHECK_CALL(RES)                                               \
  do {                                                                         \
    greatest_test_res greatest_RES = RES;                                      \
    if (greatest_RES != GREATEST_TEST_RES_PASS) {                              \
      if (greatest_RES == GREATEST_TEST_RES_FAIL) {                            \
        greatest_err_t greatest_tr_rc =                                        \
            greatest_trace_push(__FILE__, (unsigned int)__LINE__, #RES);       \
        if (greatest_tr_rc != GREATEST_ERR_SUCCESS) {                          \
          return GREATEST_TEST_RES_FAIL;                                       \
        }                                                                      \
      }                                                                        \
      return greatest_RES;                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

#if GREATEST_USE_TIME
/**
 * @brief Capture current processor clock into NAME or exit on clock failure.
 * @param NAME Destination clock_t lvalue.
 */
#define GREATEST_SET_TIME(NAME)                                                \
  NAME = GREATEST_CLOCK();                                                     \
  if (NAME == ((clock_t)(-1))) {                                               \
    GREATEST_FPRINTF(GREATEST_STDOUT, "clock error: %s\n", #NAME);             \
    GREATEST_EXIT(EXIT_FAILURE);                                               \
  }

/**
 * @brief Format elapsed ticks and seconds between two clock_t timestamps,
 * returning GREATEST_ERR_FAILURE from the enclosing function on output error.
 * @param C1 Start timestamp.
 * @param C2 End timestamp.
 */
#define GREATEST_CLOCK_DIFF(C1, C2)                                            \
  do {                                                                         \
    if (GREATEST_FPRINTF(                                                      \
            GREATEST_STDOUT, " (" GREATEST_ULONG_FMT " ticks, %.3f sec)",      \
            (unsigned long)(C2) - (unsigned long)(C1),                         \
            (double)((C2) - (C1)) / (1.0 * (double)CLOCKS_PER_SEC)) < 0) {     \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief No-op timestamp macro when GREATEST_USE_TIME is 0.
 * @param UNUSED Unused clock variable token.
 */
#define GREATEST_SET_TIME(UNUSED)
/**
 * @brief No-op elapsed clock printer when GREATEST_USE_TIME is 0.
 * @param UNUSED1 Unused start timestamp token.
 * @param UNUSED2 Unused end timestamp token.
 */
#define GREATEST_CLOCK_DIFF(UNUSED1, UNUSED2)                                  \
  do {                                                                         \
  } while (GREATEST_WHILE_0)
#endif

#if GREATEST_USE_LONGJMP
/** @brief Save setjmp context before executing a test body. */
#define GREATEST_SAVE_CONTEXT()                                                \
  ((greatest_test_res)(setjmp(greatest_info.jump_dest)))
#else
/** @brief No-op context save when setjmp/longjmp support is disabled. */
#define GREATEST_SAVE_CONTEXT() GREATEST_TEST_RES_PASS
#endif

/**
 * @brief Run every suite function invoked within BODY in pseudo-random
 * order, seeded by SD. (The top 3 bits of the seed are ignored.)
 * @param SD Unsigned integer PRNG seed.
 * @param BODY Block containing GREATEST_RUN_SUITE calls.
 */
#define GREATEST_SHUFFLE_SUITES(SD, BODY) GREATEST_SHUFFLE(0, SD, BODY)

/**
 * @brief Run every test function invoked within BODY in pseudo-random
 * order, seeded by SD. (The top 3 bits of the seed are ignored.)
 * @param SD Unsigned integer PRNG seed.
 * @param BODY Block containing GREATEST_RUN_TEST calls.
 */
#define GREATEST_SHUFFLE_TESTS(SD, BODY) GREATEST_SHUFFLE(1, SD, BODY)

/**
 * @brief Internal two-pass LCG shuffler macro for suites (ID=0) or tests
 * (ID=1).
 * @param ID PRNG slot index (0 for suites, 1 for tests).
 * @param SD Unsigned integer PRNG seed.
 * @param BODY Compound statement evaluated across counting and execution
 * passes.
 */
#define GREATEST_SHUFFLE(ID, SD, BODY)                                         \
  do {                                                                         \
    struct greatest_prng *prng = &greatest_info.prng[ID];                      \
    greatest_err_t greatest_shuf_rc = greatest_prng_init_first_pass(ID);       \
    if (greatest_shuf_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDERR,                                                     \
          "greatest_prng_init_first_pass failed: " GREATEST_INT_FMT "\n",      \
          (int)greatest_shuf_rc);                                              \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
    do {                                                                       \
      prng->count = 0;                                                         \
      if (prng->initialized) {                                                 \
        greatest_shuf_rc = greatest_prng_step(ID);                             \
        if (greatest_shuf_rc != GREATEST_ERR_SUCCESS) {                        \
          GREATEST_FPRINTF(GREATEST_STDERR,                                    \
                           "greatest_prng_step failed: " GREATEST_INT_FMT      \
                           "\n",                                               \
                           (int)greatest_shuf_rc);                             \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
      }                                                                        \
      BODY;                                                                    \
      if (!prng->initialized) {                                                \
        int greatest_prng_success = 0;                                         \
        unsigned long greatest_eff_sd = greatest_info.has_cli_seed != 0U       \
                                            ? greatest_info.cli_seed           \
                                            : (unsigned long)(SD);             \
        if (greatest_prng_init_second_pass(ID, greatest_eff_sd,                \
                                           &greatest_prng_success) !=          \
                GREATEST_ERR_SUCCESS ||                                        \
            !greatest_prng_success) {                                          \
          break;                                                               \
        }                                                                      \
      } else if (prng->count_run == prng->count_ceil) {                        \
        break;                                                                 \
      }                                                                        \
    } while (!GREATEST_FAILURE_ABORT());                                       \
    prng->count_run = prng->random_order = prng->initialized = 0;              \
  } while (GREATEST_WHILE_0)
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_05_MACROS_CORE_H */
