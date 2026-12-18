/**
 * @file test_greatest_coverage.c
 * @brief Exhaustive unit, branch, CRT-failure, and OOM-mocking test suite for
 * greatest.h.
 */

/* clang-format off */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(__GNUC__) || defined(__clang__)
/** @brief Portable noreturn function attribute for mock termination handlers. */
#define MOCK_NORETURN __attribute__((noreturn))
#if defined(__MINGW_PRINTF_FORMAT)
/** @brief Printf format attribute archetype on MinGW. */
#define MOCK_PRINTF_ATTR __attribute__((format(__MINGW_PRINTF_FORMAT, 2, 3)))
#else
/** @brief Printf format attribute archetype on GCC/Clang. */
#define MOCK_PRINTF_ATTR __attribute__((format(printf, 2, 3)))
#endif
#elif defined(_MSC_VER)
/** @brief Portable noreturn function attribute on MSVC. */
#define MOCK_NORETURN __declspec(noreturn)
/** @brief Empty printf attribute fallback on MSVC. */
#define MOCK_PRINTF_ATTR
#else
/** @brief Empty noreturn attribute fallback on OpenWatcom/other C89 compilers. */
#define MOCK_NORETURN
/** @brief Empty printf attribute fallback. */
#define MOCK_PRINTF_ATTR
#endif

/**
 * @brief Mockable stream formatting hook capturing output during sub-runner
 * tests.
 * @param stream Destination FILE stream.
 * @param fmt Printf format string.
 * @return Characters formatted, or -1 when failure is injected.
 */
static int mock_fprintf(FILE *stream, const char *fmt, ...) MOCK_PRINTF_ATTR;

/**
 * @brief Mockable stream flush hook.
 * @param stream Destination FILE stream.
 * @return 0 on success.
 */
static int mock_fflush(FILE *stream);

/**
 * @brief Mockable exit() hook jumping back to g_mock_exit_jmp when armed.
 * @param code Exit code passed to GREATEST_EXIT.
 */
static MOCK_NORETURN void mock_exit(int code);

/**
 * @brief Mockable abort() hook jumping back to g_mock_abort_jmp when armed.
 */
static MOCK_NORETURN void mock_abort(void);

/**
 * @brief Mockable clock() hook supporting deterministic failure injection.
 * @return Simulated clock_t tick count, or (clock_t)-1 on injected failure.
 */
static clock_t mock_clock(void);

/**
 * @brief Mockable malloc() hook supporting deterministic OOM injection.
 * @param sz Number of bytes requested.
 * @return Allocated pointer, or NULL when OOM is injected.
 */
static void *mock_malloc(size_t sz);

/**
 * @brief Mockable free() hook counting deallocations.
 * @param ptr Pointer to free.
 */
static void mock_free(void *ptr);

/** @brief Enable setjmp/longjmp assertions in greatest.h. */
#define GREATEST_USE_LONGJMP 1
/** @brief Redirect greatest stream output through mock_fprintf. */
#define GREATEST_FPRINTF mock_fprintf
/** @brief Redirect greatest stream flushing through mock_fflush. */
#define GREATEST_FFLUSH mock_fflush
/** @brief Redirect greatest exit calls through mock_exit. */
#define GREATEST_EXIT(CODE) mock_exit(CODE)
/** @brief Redirect greatest abort calls through mock_abort. */
#define GREATEST_ABORT() mock_abort()
/** @brief Redirect greatest clock queries through mock_clock. */
#define GREATEST_CLOCK() mock_clock()
/** @brief Redirect greatest heap allocations through mock_malloc. */
#define GREATEST_MALLOC(SZ) mock_malloc(SZ)
/** @brief Redirect greatest heap deallocations through mock_free. */
#define GREATEST_FREE(PTR) mock_free(PTR)
/** @brief Instantiate full greatest implementation in this unit. */
#define GREATEST_IMPLEMENTATION
#include "greatest.h"
/* clang-format on */

/** @brief Non-zero while capturing simulated runner output off-console. */
static int g_capture_output = 0;
/** @brief Countdown until mock_fprintf returns -1 (0 = disabled). */
static int g_mock_fprintf_fail_countdown = 0;
/** @brief Capture buffer storing recent mock_fprintf output. */
static char g_capture_buf[2048];
/** @brief Current write offset in g_capture_buf. */
static size_t g_capture_len = 0;

/** @brief Non-zero when g_mock_exit_jmp is armed to intercept exit(). */
static int g_intercept_exit = 0;
/** @brief Last exit status code captured by mock_exit(). */
static int g_last_exit_code = -999;
/** @brief Jump buffer restored by mock_exit(). */
static jmp_buf g_mock_exit_jmp;

/** @brief Non-zero when g_mock_abort_jmp is armed to intercept abort(). */
static int g_intercept_abort = 0;
/** @brief Count of intercepted abort() invocations. */
static int g_abort_count = 0;
/** @brief Jump buffer restored by mock_abort(). */
static jmp_buf g_mock_abort_jmp;

/** @brief Countdown until mock_clock() returns (clock_t)-1 (0 = disabled). */
static int g_mock_clock_fail_countdown = 0;
/** @brief Monotonic simulated tick counter for mock_clock(). */
static clock_t g_mock_clock_ticks = 100;

/** @brief Countdown until mock_malloc() returns NULL (0 = disabled). */
static int g_mock_oom_countdown = 0;
/** @brief Total mock_malloc() calls observed. */
static unsigned int g_malloc_calls = 0;
/** @brief Total mock_free() calls observed. */
static unsigned int g_free_calls = 0;

/** @brief Counter tracking setup callback invocations. */
static unsigned int g_setup_hits = 0;
/** @brief Counter tracking teardown callback invocations. */
static unsigned int g_teardown_hits = 0;
/** @brief Counter tracking dummy suite callback invocations. */
static unsigned int g_suite_hits = 0;
/** @brief Countdown controlling custom print_cb failure injection. */
static int g_custom_print_fail_on = 0;

static int mock_fprintf(FILE *stream, const char *fmt, ...) {
  va_list ap;
  int rc = 0;
  if (g_mock_fprintf_fail_countdown > 0) {
    g_mock_fprintf_fail_countdown--;
    if (g_mock_fprintf_fail_countdown == 0) {
      return -1;
    }
  }
  va_start(ap, fmt);
  if (g_capture_output) {
    static char tmp[2048];
    size_t avail = 0;
    size_t copy_len = 0;
#if defined(_MSC_VER)
    rc = _vsnprintf_s(tmp, sizeof(tmp), _TRUNCATE, fmt, ap);
    if (rc < 0) {
      tmp[sizeof(tmp) - 1] = '\0';
      rc = (int)strlen(tmp);
    }
#else
    /* Format strings in greatest.h are short bounded diagnostic chunks. */
    rc = vsprintf(tmp, fmt, ap);
#endif
    if (rc > 0 && g_capture_len + 1 < sizeof(g_capture_buf)) {
      avail = sizeof(g_capture_buf) - g_capture_len - 1;
      copy_len = (size_t)rc < avail ? (size_t)rc : avail;
      GREATEST_MEMCPY(&g_capture_buf[g_capture_len], avail + 1, tmp, copy_len);
      g_capture_len += copy_len;
      g_capture_buf[g_capture_len] = '\0';
    }
  } else {
#if defined(_MSC_VER)
    rc = vfprintf_s(stream, fmt, ap);
#else
    rc = vfprintf(stream, fmt, ap);
#endif
  }
  va_end(ap);
  return rc;
}

static int mock_fflush(FILE *stream) {
  if (g_capture_output) {
    return 0;
  }
  return fflush(stream);
}

static MOCK_NORETURN void mock_exit(int code) {
  g_last_exit_code = code;
  if (g_intercept_exit) {
    longjmp(g_mock_exit_jmp, 1);
  }
  exit(code);
}

static MOCK_NORETURN void mock_abort(void) {
  g_abort_count++;
  if (g_intercept_abort) {
    longjmp(g_mock_abort_jmp, 1);
  }
  abort();
}

static clock_t mock_clock(void) {
  if (g_mock_clock_fail_countdown > 0) {
    g_mock_clock_fail_countdown--;
    if (g_mock_clock_fail_countdown == 0) {
      return (clock_t)-1;
    }
  }
  g_mock_clock_ticks += (clock_t)10;
  return g_mock_clock_ticks;
}

static void *mock_malloc(size_t sz) {
  g_malloc_calls++;
  if (g_mock_oom_countdown > 0) {
    g_mock_oom_countdown--;
    if (g_mock_oom_countdown == 0) {
      return NULL;
    }
  }
  return malloc(sz);
}

static void mock_free(void *ptr) {
  g_free_calls++;
  free(ptr);
}

/**
 * @brief Reset capture buffer and enable off-console output capture.
 */
static void begin_capture(void) {
  g_capture_len = 0;
  g_capture_buf[0] = '\0';
  g_capture_output = 1;
}

/**
 * @brief Disable off-console output capture and clear fault counters.
 */
static void end_capture(void) {
  g_capture_output = 0;
  g_mock_fprintf_fail_countdown = 0;
  g_mock_clock_fail_countdown = 0;
  g_mock_oom_countdown = 0;
  g_intercept_exit = 0;
  g_intercept_abort = 0;
}

/**
 * @brief Sample setup callback incrementing g_setup_hits.
 * @param udata Optional pointer to extra increment value.
 */
static void sample_setup_cb(void *udata) {
  g_setup_hits++;
  if (udata != NULL) {
    (*(unsigned int *)udata)++;
  }
}

/**
 * @brief Sample teardown callback incrementing g_teardown_hits.
 * @param udata Optional pointer to extra increment value.
 */
static void sample_teardown_cb(void *udata) {
  g_teardown_hits++;
  if (udata != NULL) {
    (*(unsigned int *)udata)++;
  }
}

/**
 * @brief Sample suite callback incrementing g_suite_hits.
 */
static void sample_suite_cb(void) { g_suite_hits++; }

/**
 * @brief Always-unequal comparison callback for print failure tests.
 * @param expd Expected value pointer.
 * @param got Actual value pointer.
 * @param udata Optional user data.
 * @return Always 0 (not equal).
 */
static int always_unequal_cb(const void *expd, const void *got, void *udata) {
  (void)expd;
  (void)got;
  (void)udata;
  return 0;
}

/**
 * @brief Print callback that fails (-1) when g_custom_print_fail_on reaches 0.
 * @param t Value pointer.
 * @param udata Optional user data.
 * @return 1 on success, -1 on injected failure.
 */
static int fallible_print_cb(const void *t, void *udata) {
  (void)t;
  (void)udata;
  if (g_custom_print_fail_on > 0) {
    g_custom_print_fail_on--;
    if (g_custom_print_fail_on == 0) {
      return -1;
    }
  }
  return 1;
}

/**
 * @brief Inner test returning PASS for simulated runner coverage.
 * @return GREATEST_TEST_RES_PASS.
 */
TEST inner_pass_test(void) { PASSm("inner_ok"); }

/**
 * @brief Inner test returning FAIL for simulated runner coverage.
 * @return GREATEST_TEST_RES_FAIL.
 */
TEST inner_fail_test(void) { FAILm("inner_bad"); }

/** @brief Runtime toggle preventing C4702/W201 unreachable-code after longjmp.
 */
static volatile int g_trigger_longjmp = 1;

/**
 * @brief Inner test failing via FAIL_WITH_LONGJMP().
 * @return GREATEST_TEST_RES_PASS when longjmp is not triggered.
 */
TEST inner_longjmp_fail_test(void) {
  ASSERT_OR_LONGJMP(1);
  if (g_trigger_longjmp) {
    FAIL_WITH_LONGJMP();
  }
  PASS();
}

/**
 * @brief Inner test failing via ASSERT_OR_LONGJMP() when g_trigger_longjmp !=
 * 0.
 * @return GREATEST_TEST_RES_PASS when longjmp is not triggered.
 */
TEST inner_assert_longjmp_test(void) {
  ASSERT_OR_LONGJMP(g_trigger_longjmp == 0);
  PASS();
}

/**
 * @brief Test OOM mocking and null-argument handling on greatest_alloc_run_info
 * and greatest_free_run_info.
 * @return greatest_test_res status.
 */
TEST test_oom_and_alloc_run_info(void) {
  greatest_run_info *info = NULL;
  unsigned int frees_before = 0;
  greatest_err_t rc;

  /* 1. NULL out_info argument */
  rc = greatest_alloc_run_info(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* 2. Simulated OOM (malloc returns NULL on 1st call) */
  g_mock_oom_countdown = 1;
  rc = greatest_alloc_run_info(&info);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  ASSERT(info == NULL);

  /* 3. Successful allocation and zero-initialization */
  rc = greatest_alloc_run_info(&info);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT(info != NULL);
  ASSERT_EQ((unsigned int)GREATEST_DEFAULT_WIDTH, info->width);
  ASSERT_EQ(0U, info->tests_run);

  /* 4. Free valid pointer and NULL pointer */
  frees_before = g_free_calls;
  greatest_free_run_info(NULL);
  ASSERT_EQ(frees_before, g_free_calls);
  greatest_free_run_info(info);
  ASSERT_EQ(frees_before + 1U, g_free_calls);
  PASS();
}

/**
 * @brief Test all branches of greatest_name_match and
 * greatest_buffer_test_name.
 * @return greatest_test_res status.
 */
TEST test_name_match_and_buffering(void) {
  greatest_run_info *saved = NULL;
  int match = -1;
  char long_name[GREATEST_TESTNAME_BUF_SIZE + 16];
  char edge_name[GREATEST_TESTNAME_BUF_SIZE];
  char long_suffix[GREATEST_TESTNAME_BUF_SIZE + 16];
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info, sizeof(greatest_info));

  begin_capture();
  GREATEST_INIT();

  /* NULL arguments */
  rc = greatest_name_match("abc", "a", 0, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_name_match(NULL, "a", 0, &match);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* NULL and empty filters */
  rc = greatest_name_match("abc", NULL, 1, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, match);
  rc = greatest_name_match("abc", "", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);

  /* Invalid exact_name_match (> 1) */
  greatest_info.exact_name_match = 2U;
  rc = greatest_name_match("abc", "a", 0, &match);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Exact name match mode */
  greatest_set_exact_name_match();
  rc = greatest_name_match("testing", "test", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);
  rc = greatest_name_match("tesy", "test", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);
  rc = greatest_name_match("test", "test", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, match);

  /* Substring match mode */
  greatest_info.exact_name_match = 0U;
  rc = greatest_name_match("", "test", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);
  rc = greatest_name_match("abcdef", "cde", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, match);
  rc = greatest_name_match("azbc", "ab", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);
  rc = greatest_name_match("xyz", "q", 0, &match);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, match);

  /* greatest_buffer_test_name branches */
  greatest_buffer_test_name(NULL);
  ASSERT_STR_EQ("", greatest_info.name_buf);

  greatest_set_test_suffix(NULL);
  greatest_buffer_test_name("short");
  ASSERT_STR_EQ("short", greatest_info.name_buf);

  memset(long_name, 'a', sizeof(long_name) - 1);
  long_name[sizeof(long_name) - 1] = '\0';
  greatest_buffer_test_name(long_name);
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  /* len == size - 1 with non-NULL suffix -> len + 1 < size is FALSE */
  memset(edge_name, 'b', GREATEST_TESTNAME_BUF_SIZE - 1);
  edge_name[GREATEST_TESTNAME_BUF_SIZE - 1] = '\0';
  greatest_set_test_suffix("sfx");
  greatest_buffer_test_name(edge_name);
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  /* Short name + short suffix */
  greatest_set_test_suffix("sfx");
  greatest_buffer_test_name("short");
  ASSERT_STR_EQ("short_sfx", greatest_info.name_buf);

  /* Short name + oversized suffix */
  memset(long_suffix, 's', sizeof(long_suffix) - 1);
  long_suffix[sizeof(long_suffix) - 1] = '\0';
  greatest_set_test_suffix(long_suffix);
  greatest_buffer_test_name("short");
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  end_capture();
  GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved, sizeof(*saved));
  greatest_free_run_info(saved);
  PASS();
}

/**
 * @brief Test all branches of greatest_test_pre, greatest_test_post,
 * greatest_do_pass/fail/skip, greatest_suite_pre/post, greatest_run_suite, and
 * GREATEST_PRINT_REPORT.
 * @return greatest_test_res status.
 */
TEST test_runner_lifecycle_branches(void) {
  greatest_run_info *saved = NULL;
  int should_run = 0;
  int all_ok = 0;
  unsigned int verb = 0;
  unsigned int hook_arg = 0;
  struct greatest_report_t rep;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info, sizeof(greatest_info));

  begin_capture();
  GREATEST_INIT();

  /* NULL and error-percolation paths in greatest_test_pre */
  rc = greatest_test_pre("t", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_test_pre(NULL, &should_run);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Second greatest_name_match failure in greatest_test_pre */
  greatest_set_test_filter(NULL);
  greatest_set_test_exclude("excl");
  greatest_info.exact_name_match = 2U;
  rc = greatest_test_pre("t", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.exact_name_match = 0U;
  greatest_set_test_exclude(NULL);

  /* LIST_ONLY mode: matching and non-matching */
  greatest_list_only();
  rc = greatest_test_pre("listed_test", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_set_test_filter("nomatch");
  rc = greatest_test_pre("listed_test", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_set_test_filter(NULL);
  greatest_info.flags = 0U;

  /* Excluded test in normal mode */
  greatest_set_test_exclude("skip_me");
  rc = greatest_test_pre("skip_me", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_set_test_exclude(NULL);

  /* FIRST_FAIL mode when suite.failed > 0 vs == 0 */
  greatest_stop_at_first_fail();
  greatest_info.suite.failed = 1U;
  rc = greatest_test_pre("after_fail", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_info.suite.failed = 0U;

  /* PRNG test shuffling gates: !initialized, != state, == state */
  greatest_info.prng[1].random_order = 1U;
  greatest_info.prng[1].initialized = 0U;
  rc = greatest_test_pre("shuf_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);

  greatest_info.prng[1].initialized = 1U;
  greatest_info.prng[1].count = 0UL;
  greatest_info.prng[1].state = 2UL;
  rc = greatest_test_pre("shuf_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);

  greatest_info.prng[1].count = 2UL;
  greatest_info.prng[1].state = 2UL;
  GREATEST_SET_SETUP_CB(sample_setup_cb, &hook_arg);
  rc = greatest_test_pre("shuf_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, should_run);

  /* Nested test guard while running_test == 1 */
  greatest_info.prng[1].random_order = 0U;
  rc = greatest_test_pre("nested_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  GREATEST_SET_SETUP_CB(NULL, NULL);

  /* greatest_test_post + do_pass/do_fail/do_skip across verbose/concise */
  GREATEST_SET_TEARDOWN_CB(sample_teardown_cb, &hook_arg);
  greatest_set_verbosity(1U);
  rc = greatest_get_verbosity(&verb);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1U, verb);
  rc = greatest_get_verbosity(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  greatest_info.msg = "verbose_msg";
  greatest_info.fail_file = "file.c";
  greatest_info.fail_line = 10U;
  greatest_test_post(GREATEST_TEST_RES_PASS);
  greatest_test_post(GREATEST_TEST_RES_FAIL);
  greatest_test_post(GREATEST_TEST_RES_SKIP);

  greatest_info.msg = NULL;
  greatest_info.fail_file = NULL;
  greatest_do_pass();
  greatest_do_fail();
  greatest_do_skip();

  /* Concise mode: col wrap, width == 0, col overflow wraparound */
  GREATEST_SET_TEARDOWN_CB(NULL, NULL);
  greatest_set_verbosity(0U);
  greatest_info.msg = "concise_msg";
  greatest_info.fail_file = "f.c";
  greatest_info.col = 1U;
  greatest_test_post(GREATEST_TEST_RES_FAIL);
  greatest_info.msg = NULL;
  greatest_info.fail_file = NULL;
  greatest_info.col = (unsigned int)-1;
  greatest_do_fail();

  greatest_info.width = 1U;
  greatest_info.col = 0U;
  greatest_test_post(GREATEST_TEST_RES_PASS);
  greatest_info.width = 72U;
  greatest_info.col = 0U;
  greatest_test_post(GREATEST_TEST_RES_SKIP);
  greatest_info.width = 0U;
  greatest_test_post(GREATEST_TEST_RES_PASS);
  greatest_info.width = 72U;

  /* greatest_report_suite: 0, 1 (singular), and 2 (plural) tests */
  greatest_info.suite.tests_run = 0U;
  greatest_report_suite();
  greatest_info.suite.tests_run = 1U;
  greatest_report_suite();
  greatest_info.suite.tests_run = 2U;
  greatest_report_suite();

  /* GREATEST_PRINT_REPORT: LIST_ONLY vs 1 test / 1 assertion vs 2 / 2 */
  greatest_list_only();
  GREATEST_PRINT_REPORT();
  greatest_info.flags = 0U;
  greatest_update_counts_and_reset_suite();
  greatest_info.tests_run = 1U;
  greatest_info.assertions = 1U;
  GREATEST_PRINT_REPORT();
  greatest_info.tests_run = 2U;
  greatest_info.assertions = 2U;
  GREATEST_PRINT_REPORT();

  /* greatest_all_passed and greatest_get_report */
  rc = greatest_all_passed(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  greatest_info.failed = 0U;
  rc = greatest_all_passed(&all_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, all_ok);
  greatest_info.failed = 1U;
  rc = greatest_all_passed(&all_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, all_ok);

  greatest_get_report(NULL);
  greatest_get_report(&rep);

  /* greatest_suite_pre & greatest_run_suite */
  rc = greatest_suite_pre("s", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_suite_pre(NULL, &should_run);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_suite(NULL, "s");
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_suite(sample_suite_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  greatest_set_suite_filter("nomatch");
  rc = greatest_run_suite(sample_suite_cb, "s1");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_set_suite_filter(NULL);

  /* GREATEST_FAILURE_ABORT in greatest_suite_pre: suite.failed vs failed */
  greatest_info.flags = GREATEST_FLAG_FIRST_FAIL;
  greatest_info.suite.failed = 1U;
  greatest_info.failed = 0U;
  rc = greatest_suite_pre("s2", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_info.suite.failed = 0U;
  greatest_info.failed = 1U;
  rc = greatest_suite_pre("s2", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_info.failed = 0U;
  rc = greatest_suite_pre("s2_ok", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, should_run);
  greatest_info.flags = 0U;

  /* PRNG suite shuffling in greatest_suite_pre */
  greatest_info.prng[0].random_order = 1U;
  greatest_info.prng[0].initialized = 0U;
  rc = greatest_suite_pre("s3", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_info.prng[0].initialized = 1U;
  greatest_info.prng[0].count = 0UL;
  greatest_info.prng[0].state = 3UL;
  rc = greatest_suite_pre("s3", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  greatest_info.prng[0].count = 3UL;
  greatest_info.prng[0].state = 3UL;
  rc = greatest_suite_pre("s3", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, should_run);
  greatest_info.prng[0].random_order = 0U;

  g_suite_hits = 0U;
  rc = greatest_run_suite(sample_suite_cb, "s4");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1U, g_suite_hits);

  /* Execute inner tests including setjmp/longjmp */
  GREATEST_INIT();
  RUN_TEST(inner_pass_test);
  RUN_TEST(inner_fail_test);
  RUN_TEST(inner_longjmp_fail_test);
  RUN_TEST(inner_assert_longjmp_test);

  end_capture();
  GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved, sizeof(*saved));
  greatest_free_run_info(saved);
  PASS();
}

/**
 * @brief Test all branches of greatest_do_assert_equal_t, string callbacks,
 * memory callbacks, and PRNG helpers.
 * @return greatest_test_res status.
 */
TEST test_type_callbacks_and_prng(void) {
  greatest_run_info *saved = NULL;
  greatest_type_info custom_ti;
  greatest_memory_cmp_env mem_env;
  unsigned char exp_bytes[20];
  unsigned char got_bytes[20];
  size_t prefix_len = 2U;
  int eq_out = 0;
  int prng_ok = 0;
  int step_i = 0;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info, sizeof(greatest_info));

  begin_capture();
  GREATEST_INIT();

  /* greatest_do_assert_equal_t edge cases */
  rc = greatest_do_assert_equal_t("a", "a", &greatest_type_info_string, NULL,
                                  NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_equal_t("a", "a", NULL, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);

  custom_ti.equal = NULL;
  custom_ti.print = NULL;
  rc = greatest_do_assert_equal_t("a", "a", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);

  /* Equal strings & unequal strings without print cb */
  custom_ti.equal = greatest_type_info_string.equal;
  custom_ti.print = NULL;
  rc = greatest_do_assert_equal_t("abc", "abc", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);
  rc = greatest_do_assert_equal_t("abc", "xyz", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);

  /* Print callback failure on 1st call (expd) and 2nd call (got) */
  custom_ti.equal = always_unequal_cb;
  custom_ti.print = fallible_print_cb;
  g_custom_print_fail_on = 1;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_custom_print_fail_on = 2;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_string_equal_cb & greatest_string_printf_cb branches */
  ASSERT_EQ(1, greatest_type_info_string.equal(NULL, NULL, NULL));
  ASSERT_EQ(0, greatest_type_info_string.equal(NULL, "a", NULL));
  ASSERT_EQ(0, greatest_type_info_string.equal("a", NULL, NULL));
  ASSERT_EQ(1, greatest_type_info_string.equal("abX", "abY", &prefix_len));
  ASSERT_EQ(0, greatest_type_info_string.equal("axX", "abY", &prefix_len));
  ASSERT(greatest_type_info_string.print("hello", NULL) >= 0);
  ASSERT(greatest_type_info_string.print(NULL, NULL) >= 0);
  g_mock_fprintf_fail_countdown = 1;
  ASSERT_EQ(-1, greatest_type_info_string.print("fail", NULL));

  /* greatest_memory_equal_cb & greatest_memory_printf_cb branches */
  ASSERT_EQ(0, greatest_type_info_memory.equal("a", "a", NULL));
  mem_env.exp = exp_bytes;
  mem_env.got = got_bytes;
  mem_env.size = 0U;
  ASSERT_EQ(1, greatest_type_info_memory.equal(NULL, "a", &mem_env));
  mem_env.size = 4U;
  ASSERT_EQ(1, greatest_type_info_memory.equal(NULL, NULL, &mem_env));
  ASSERT_EQ(0, greatest_type_info_memory.equal(NULL, got_bytes, &mem_env));
  ASSERT_EQ(0, greatest_type_info_memory.equal(exp_bytes, NULL, &mem_env));

  ASSERT_EQ(-1, greatest_type_info_memory.print(got_bytes, NULL));
  ASSERT_EQ(-1, greatest_type_info_memory.print(NULL, &mem_env));
  mem_env.exp = NULL;
  ASSERT_EQ(-1, greatest_type_info_memory.print(got_bytes, &mem_env));
  mem_env.exp = exp_bytes;
  mem_env.got = NULL;
  ASSERT_EQ(-1, greatest_type_info_memory.print(got_bytes, &mem_env));

  /* 20-byte hexdump: line 1 (16 matching bytes), line 2 (4 bytes w/ diffs,
   * printable, < 0x20 control, and > 0x7e high byte) */
  memset(exp_bytes, 'A', sizeof(exp_bytes));
  memset(got_bytes, 'A', sizeof(got_bytes));
  got_bytes[16] = 'B';
  got_bytes[17] = 0x01U;
  got_bytes[18] = 0xFFU;
  mem_env.exp = exp_bytes;
  mem_env.got = got_bytes;
  mem_env.size = sizeof(exp_bytes);
  rc = greatest_do_assert_equal_t(
      exp_bytes, got_bytes, &greatest_type_info_memory, &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);
  mem_env.size = 0U;
  ASSERT(greatest_type_info_memory.print(got_bytes, &mem_env) >= 0);

  /* PRNG bounds and LCG branches */
  greatest_prng_init_first_pass(-1);
  greatest_prng_init_first_pass(2);
  greatest_prng_init_first_pass(0);
  greatest_prng_step(-1);
  greatest_prng_step(2);

  rc = greatest_prng_init_second_pass(0, 0UL, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_prng_init_second_pass(-1, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_prng_init_second_pass(2, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  greatest_info.prng[0].count = 0UL;
  rc = greatest_prng_init_second_pass(0, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, prng_ok);

  greatest_info.prng[0].count = 1UL;
  rc = greatest_prng_init_second_pass(0, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, prng_ok);

  greatest_info.prng[0].count = 5UL;
  rc = greatest_prng_init_second_pass(0, 12345UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, prng_ok);
  for (step_i = 0; step_i < 16; step_i++) {
    greatest_prng_step(0);
  }

  end_capture();
  GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved, sizeof(*saved));
  greatest_free_run_info(saved);
  PASS();
}

/**
 * @brief Helper triggering FAILm under GREATEST_ABORT_ON_FAIL to test
 * mock_abort interception.
 * @return greatest_test_res status.
 */
static greatest_test_res trigger_abort_on_fail_helper(void) {
  FAILm("trigger_abort");
}

/**
 * @brief Test CLI option parsing, exit() interception, abort() interception,
 * and all 6 clock() failure sites.
 * @return greatest_test_res status.
 */
TEST test_cli_exit_abort_and_clock_failures(void) {
  greatest_run_info *saved = NULL;
  char arg_prog[] = "runner";
  char arg_s[] = "-s";
  char arg_sval[] = "suite_f";
  char arg_t[] = "-t";
  char arg_tval[] = "test_f";
  char arg_x[] = "-x";
  char arg_xval[] = "excl_f";
  char arg_e[] = "-e";
  char arg_f[] = "-f";
  char arg_a[] = "-a";
  char arg_l[] = "-l";
  char arg_v[] = "-v";
  char arg_pos[] = "positional";
  char arg_dd[] = "--";
  char arg_after[] = "-z";
  char arg_h[] = "-h";
  char arg_help[] = "--help";
  char arg_unk_short[] = "-z";
  char arg_unk_long[] = "--unknown";
  char *argv_full[16];
  char *argv_short[4];
  int should_run = 0;
  volatile int exited = 0;
  volatile int aborted = 0;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info, sizeof(greatest_info));

  begin_capture();
  GREATEST_INIT();

  /* greatest_usage with NULL and non-NULL */
  greatest_usage(NULL);
  greatest_usage("runner");

  /* greatest_parse_options: NULL argv, NULL entry, positional, all valid flags,
   * and '--' terminator */
  greatest_parse_options(2, NULL);

  argv_full[0] = arg_prog;
  argv_full[1] = NULL;
  argv_full[2] = arg_pos;
  argv_full[3] = arg_s;
  argv_full[4] = arg_sval;
  argv_full[5] = arg_t;
  argv_full[6] = arg_tval;
  argv_full[7] = arg_x;
  argv_full[8] = arg_xval;
  argv_full[9] = arg_e;
  argv_full[10] = arg_f;
  argv_full[11] = arg_a;
  argv_full[12] = arg_l;
  argv_full[13] = arg_v;
  argv_full[14] = arg_dd;
  argv_full[15] = arg_after;
  greatest_parse_options(16, argv_full);

  /* Intercepted CLI exit cases: -h, --help, missing -s/-t/-x value, -z,
   * --unknown */
  argv_short[0] = arg_prog;

  exited = 0;
  argv_short[1] = arg_h;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_SUCCESS, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_help;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_SUCCESS, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_s;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_t;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_x;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_unk_short;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  exited = 0;
  argv_short[1] = arg_unk_long;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_parse_options(2, argv_short);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  /* Intercepted abort() when GREATEST_FLAG_ABORT_ON_FAIL is active */
  GREATEST_INIT();
  greatest_abort_on_fail();
  aborted = 0;
  g_intercept_abort = 1;
  if (setjmp(g_mock_abort_jmp) == 0) {
    if (trigger_abort_on_fail_helper() != GREATEST_TEST_RES_FAIL) {
      aborted = -1;
    }
  } else {
    aborted = 1;
  }
  g_intercept_abort = 0;
  ASSERT_EQ(1, aborted);

  /* Intercepted clock() == (clock_t)-1 across all 6 GREATEST_SET_TIME sites */
  /* 1. GREATEST_INIT */
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    GREATEST_INIT();
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 2. greatest_test_pre */
  GREATEST_INIT();
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_err_t pre_rc = greatest_test_pre("clk_t", &should_run);
    if (pre_rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 3. greatest_test_post */
  GREATEST_INIT();
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_test_post(GREATEST_TEST_RES_PASS);
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 4. greatest_suite_pre */
  GREATEST_INIT();
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_err_t spre_rc = greatest_suite_pre("clk_s", &should_run);
    if (spre_rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 5. greatest_suite_post */
  GREATEST_INIT();
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_suite_post();
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 6. GREATEST_PRINT_REPORT */
  GREATEST_INIT();
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    GREATEST_PRINT_REPORT();
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  end_capture();
  GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved, sizeof(*saved));
  greatest_free_run_info(saved);
  PASS();
}

/** @brief Exhaustive coverage suite for greatest.h. */
SUITE(coverage_suite) {
  RUN_TEST(test_oom_and_alloc_run_info);
  RUN_TEST(test_name_match_and_buffering);
  RUN_TEST(test_runner_lifecycle_branches);
  RUN_TEST(test_type_callbacks_and_prng);
  RUN_TEST(test_cli_exit_abort_and_clock_failures);
}

/**
 * @brief Entry point for exhaustive greatest.h coverage test binary.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 when all coverage tests pass.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(coverage_suite);
  GREATEST_MAIN_END();
}
