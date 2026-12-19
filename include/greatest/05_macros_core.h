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
 * @brief Define a suite returning greatest_err_t. (The duplication is
 * intentional -- it eliminates a warning from -Wmissing-declarations.)
 * @param NAME Identifier of the suite function.
 */
#define GREATEST_SUITE(NAME)                                                   \
  NO_DISCARD greatest_err_t NAME(void);                                        \
  NO_DISCARD greatest_err_t NAME(void)

/**
 * @brief Declare a suite, provided by another compilation unit.
 * @param NAME Identifier of the external suite function.
 */
#define GREATEST_SUITE_EXTERN(NAME) NO_DISCARD greatest_err_t NAME(void)

/**
 * @brief Start defining a test function.
 * The arguments are not included, to allow parametric testing.
 */
#define GREATEST_TEST NO_DISCARD static greatest_test_res

/**
 * @brief Initialize greatest global runner state and exit on failure.
 */
#define GREATEST_INIT()                                                        \
  do {                                                                         \
    greatest_err_t greatest_init_rc = greatest_init();                         \
    if (greatest_init_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_init failed: " GREATEST_INT_FMT "\n",         \
                       (int)greatest_init_rc);                                 \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Print summary report and exit on failure.
 */
#define GREATEST_PRINT_REPORT()                                                \
  do {                                                                         \
    greatest_err_t greatest_rep_rc = greatest_print_report();                  \
    if (greatest_rep_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_print_report failed: " GREATEST_INT_FMT "\n", \
                       (int)greatest_rep_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Register a setup callback and exit on failure.
 * @param CB Setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SETUP_CB(CB, UDATA)                                       \
  do {                                                                         \
    greatest_err_t greatest_scb_rc = greatest_set_setup_cb((CB), (UDATA));     \
    if (greatest_scb_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_set_setup_cb failed: " GREATEST_INT_FMT "\n", \
                       (int)greatest_scb_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Register a teardown callback and exit on failure.
 * @param CB Teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_TEARDOWN_CB(CB, UDATA)                                    \
  do {                                                                         \
    greatest_err_t greatest_tcb_rc = greatest_set_teardown_cb((CB), (UDATA));  \
    if (greatest_tcb_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_set_teardown_cb failed: " GREATEST_INT_FMT    \
                       "\n",                                                   \
                       (int)greatest_tcb_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Register a suite-level setup callback and exit on failure.
 * @param CB Suite setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_SETUP_CB(CB, UDATA)                                 \
  do {                                                                         \
    greatest_err_t greatest_sscb_rc =                                          \
        greatest_set_suite_setup_cb((CB), (UDATA));                            \
    if (greatest_sscb_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_set_suite_setup_cb failed: " GREATEST_INT_FMT \
                       "\n",                                                   \
                       (int)greatest_sscb_rc);                                 \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Register a suite-level teardown callback and exit on failure.
 * @param CB Suite teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_TEARDOWN_CB(CB, UDATA)                              \
  do {                                                                         \
    greatest_err_t greatest_stcb_rc =                                          \
        greatest_set_suite_teardown_cb((CB), (UDATA));                         \
    if (greatest_stcb_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDERR,                                                     \
          "greatest_set_suite_teardown_cb failed: " GREATEST_INT_FMT "\n",     \
          (int)greatest_stcb_rc);                                              \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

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
 * @brief Run a test in the current suite.
 * @param TEST Identifier of the zero-argument test function.
 */
#define GREATEST_RUN_TEST(TEST)                                                \
  do {                                                                         \
    int greatest_should_run = 0;                                               \
    greatest_err_t greatest_rc =                                               \
        greatest_test_pre(#TEST, &greatest_should_run);                        \
    if (greatest_rc != GREATEST_ERR_SUCCESS) {                                 \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_test_pre failed: " GREATEST_INT_FMT "\n",     \
                       (int)greatest_rc);                                      \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    } else if (greatest_should_run == 1) {                                     \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST();                                                          \
      }                                                                        \
      greatest_rc = greatest_test_post(res);                                   \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_FPRINTF(GREATEST_STDERR,                                      \
                         "greatest_test_post failed: " GREATEST_INT_FMT "\n",  \
                         (int)greatest_rc);                                    \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Ignore a test, don't warn about it being unused.
 * @param TEST Identifier of the test function to reference without running.
 */
#define GREATEST_IGNORE_TEST(TEST)                                             \
  do {                                                                         \
    greatest_err_t greatest_ign_rc = greatest_ignore_test_fn(0, &(TEST));      \
    if (greatest_ign_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_ignore_test_fn failed: " GREATEST_INT_FMT     \
                       "\n",                                                   \
                       (int)greatest_ign_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run a test in the current suite with one void * argument,
 * which can be a pointer to a struct with multiple arguments.
 * @param TEST Identifier of the single-argument test function.
 * @param ENV Closure argument passed to TEST.
 */
#define GREATEST_RUN_TEST1(TEST, ENV)                                          \
  do {                                                                         \
    int greatest_should_run = 0;                                               \
    greatest_err_t greatest_rc =                                               \
        greatest_test_pre(#TEST, &greatest_should_run);                        \
    if (greatest_rc != GREATEST_ERR_SUCCESS) {                                 \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_test_pre failed: " GREATEST_INT_FMT "\n",     \
                       (int)greatest_rc);                                      \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    } else if (greatest_should_run == 1) {                                     \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST(ENV);                                                       \
      }                                                                        \
      greatest_rc = greatest_test_post(res);                                   \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_FPRINTF(GREATEST_STDERR,                                      \
                         "greatest_test_post failed: " GREATEST_INT_FMT "\n",  \
                         (int)greatest_rc);                                    \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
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
    greatest_err_t greatest_suf_rc = greatest_set_test_suffix((SUFFIX));       \
    if (greatest_suf_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_set_test_suffix failed: " GREATEST_INT_FMT    \
                       "\n",                                                   \
                       (int)greatest_suf_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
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
    int greatest_should_run = 0;                                               \
    greatest_err_t greatest_rc = greatest_test_pre(#CB, &greatest_should_run); \
    if (greatest_rc != GREATEST_ERR_SUCCESS) {                                 \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_test_pre failed: " GREATEST_INT_FMT "\n",     \
                       (int)greatest_rc);                                      \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    } else if (greatest_should_run == 1) {                                     \
      unsigned long greatest_oom_steps = 0UL;                                  \
      greatest_err_t greatest_sweep_rc = greatest_run_oom_sweep(               \
          (CB), (UDATA), (STICKY), &greatest_oom_steps);                       \
      greatest_test_res res =                                                  \
          (greatest_sweep_rc == GREATEST_ERR_SUCCESS)                          \
              ? GREATEST_TEST_RES_PASS                                         \
              : greatest_record_fail(__FILE__, (unsigned int)__LINE__,         \
                                     "exhaustive OOM sweep failed");           \
      greatest_rc = greatest_test_post(res);                                   \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_FPRINTF(GREATEST_STDERR,                                      \
                         "greatest_test_post failed: " GREATEST_INT_FMT "\n",  \
                         (int)greatest_rc);                                    \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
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
    int greatest_should_run = 0;                                               \
    greatest_err_t greatest_rc =                                               \
        greatest_test_pre(#TEST, &greatest_should_run);                        \
    if (greatest_rc != GREATEST_ERR_SUCCESS) {                                 \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_test_pre failed: " GREATEST_INT_FMT "\n",     \
                       (int)greatest_rc);                                      \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    } else if (greatest_should_run == 1) {                                     \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST(__VA_ARGS__);                                               \
      }                                                                        \
      greatest_rc = greatest_test_post(res);                                   \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_FPRINTF(GREATEST_STDERR,                                      \
                         "greatest_test_post failed: " GREATEST_INT_FMT "\n",  \
                         (int)greatest_rc);                                    \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Check if the test runner is in verbose mode. */
#define GREATEST_IS_VERBOSE() ((greatest_info.verbosity) > 0)
/** @brief Check if the test runner is in list-only mode. */
#define GREATEST_LIST_ONLY() (greatest_info.flags & GREATEST_FLAG_LIST_ONLY)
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
