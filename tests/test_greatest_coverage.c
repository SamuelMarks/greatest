/**
 * @file test_greatest_coverage.c
 * @brief Core runner, filtering, PRNG, CLI, and CRT-fault coverage unit for
 * greatest.h.
 */

/* clang-format off */
/** @brief Instantiate full greatest implementation in this unit. */
#define GREATEST_IMPLEMENTATION
#include "test_cov_common.h"
/* clang-format on */

/** @brief Non-zero while capturing simulated runner output off-console. */
int g_capture_output = 0;
/** @brief Countdown until mock_fprintf returns -1 (0 = disabled). */
int g_mock_fprintf_fail_countdown = 0;
/** @brief Countdown until mock_fflush returns -1 (0 = disabled). */
int g_mock_fflush_fail_countdown = 0;
/** @brief Capture buffer storing recent mock_fprintf output. */
char g_capture_buf[2048];
/** @brief Current write offset in g_capture_buf. */
size_t g_capture_len = 0;

/** @brief Non-zero when g_mock_exit_jmp is armed to intercept exit(). */
int g_intercept_exit = 0;
/** @brief Last exit status code captured by mock_exit(). */
int g_last_exit_code = -999;
/** @brief Jump buffer restored by mock_exit(). */
jmp_buf g_mock_exit_jmp;

/** @brief Non-zero when g_mock_abort_jmp is armed to intercept abort(). */
int g_intercept_abort = 0;
/** @brief Count of intercepted abort() invocations. */
int g_abort_count = 0;
/** @brief Jump buffer restored by mock_abort(). */
jmp_buf g_mock_abort_jmp;

/** @brief Countdown until mock_clock() returns (clock_t)-1 (0 = disabled). */
int g_mock_clock_fail_countdown = 0;
/** @brief Monotonic simulated tick counter for mock_clock(). */
clock_t g_mock_clock_ticks = 100;

/** @brief Countdown until mock_malloc() returns NULL (0 = disabled). */
int g_mock_oom_countdown = 0;
/** @brief Total mock_malloc() calls observed. */
unsigned int g_malloc_calls = 0;
/** @brief Total mock_free() calls observed. */
unsigned int g_free_calls = 0;

/** @brief Counter tracking setup callback invocations. */
unsigned int g_setup_hits = 0;
/** @brief Counter tracking teardown callback invocations. */
unsigned int g_teardown_hits = 0;
/** @brief Counter tracking dummy suite callback invocations. */
unsigned int g_suite_hits = 0;
/** @brief Countdown controlling custom print_cb failure injection. */
int g_custom_print_fail_on = 0;
/** @brief Countdown until mock_fopen_write() sets *out_fp = NULL (0 = off). */
int g_mock_fopen_fail_countdown = 0;
/** @brief Non-zero to force mock_fread() to return 0 and arm ferror. */
int g_mock_fread_fail = 0;
/** @brief Countdown until mock_fwrite() returns 0 (0 = disabled). */
int g_mock_fwrite_fail_countdown = 0;
/** @brief Non-zero to force mock_ferror() to return 1. */
int g_mock_ferror_flag = 0;
/** @brief Countdown until mock_fclose() returns EOF (0 = disabled). */
int g_mock_fclose_fail_countdown = 0;

int mock_fprintf(FILE *stream, const char *fmt, ...) {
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
    if (rc > 0 && g_capture_len + 1U < sizeof(g_capture_buf)) {
      greatest_err_t cp_rc;
      avail = sizeof(g_capture_buf) - g_capture_len - 1U;
      copy_len = (size_t)rc < avail ? (size_t)rc : avail;
      cp_rc = GREATEST_MEMCPY(&g_capture_buf[g_capture_len], avail + 1U, tmp,
                              copy_len);
      if (cp_rc != GREATEST_ERR_SUCCESS) {
        va_end(ap);
        return -1;
      }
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

int mock_fflush(FILE *stream) {
  if (g_mock_fflush_fail_countdown > 0) {
    g_mock_fflush_fail_countdown--;
    if (g_mock_fflush_fail_countdown == 0) {
      return -1;
    }
  }
  if (g_capture_output) {
    return 0;
  }
  return fflush(stream);
}

MOCK_NORETURN void mock_exit(int code) {
  g_last_exit_code = code;
  if (g_intercept_exit) {
    longjmp(g_mock_exit_jmp, 1);
  }
  exit(code);
}

MOCK_NORETURN void mock_abort(void) {
  g_abort_count++;
  if (g_intercept_abort) {
    longjmp(g_mock_abort_jmp, 1);
  }
  abort();
}

clock_t mock_clock(void) {
  if (g_mock_clock_fail_countdown > 0) {
    g_mock_clock_fail_countdown--;
    if (g_mock_clock_fail_countdown == 0) {
      return ((clock_t)(-1));
    }
  }
  g_mock_clock_ticks += (clock_t)10;
  return g_mock_clock_ticks;
}

void *mock_malloc(size_t sz) {
  g_malloc_calls++;
  if (g_mock_oom_countdown > 0) {
    g_mock_oom_countdown--;
    if (g_mock_oom_countdown == 0) {
      return NULL;
    }
  }
  return malloc(sz);
}

void mock_free(void *ptr) {
  g_free_calls++;
  free(ptr);
}

void mock_fopen_write(FILE **out_fp, const char *path) {
  if (g_mock_fopen_fail_countdown > 0) {
    g_mock_fopen_fail_countdown--;
    if (g_mock_fopen_fail_countdown == 0) {
      *out_fp = NULL;
      return;
    }
  }
#if defined(_MSC_VER)
  if (fopen_s(out_fp, path, "wb") != 0) {
    *out_fp = NULL;
  }
#else
#if defined(__WATCOMC__) && GREATEST_IS_MSDOS
  remove(path);
#endif
  *out_fp = fopen(path, "wb");
#endif
}

size_t mock_fread(void *buf, size_t sz, size_t n, FILE *fp) {
  if (g_mock_fread_fail) {
    g_mock_ferror_flag = 1;
    return 0U;
  }
  return fread(buf, sz, n, fp);
}

size_t mock_fwrite(const void *buf, size_t sz, size_t n, FILE *fp) {
  if (g_mock_fwrite_fail_countdown > 0) {
    g_mock_fwrite_fail_countdown--;
    if (g_mock_fwrite_fail_countdown == 0) {
      return 0U;
    }
  }
  return fwrite(buf, sz, n, fp);
}

int mock_ferror(FILE *fp) {
  if (g_mock_ferror_flag != 0) {
    return 1;
  }
  return ferror(fp);
}

int mock_fclose(FILE *fp) {
  int real_rc = fclose(fp);
  if (g_mock_fclose_fail_countdown > 0) {
    g_mock_fclose_fail_countdown--;
    if (g_mock_fclose_fail_countdown == 0) {
      return EOF;
    }
  }
  return real_rc;
}

/**
 * @brief Reset capture buffer and enable off-console output capture.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t begin_capture(void) {
  g_capture_len = 0;
  g_capture_buf[0] = '\0';
  g_capture_output = 1;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Disable off-console output capture and clear fault counters.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t end_capture(void) {
  g_capture_output = 0;
  g_mock_fprintf_fail_countdown = 0;
  g_mock_fflush_fail_countdown = 0;
  g_mock_clock_fail_countdown = 0;
  g_mock_oom_countdown = 0;
  g_mock_fopen_fail_countdown = 0;
  g_intercept_exit = 0;
  g_intercept_abort = 0;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Sample setup callback incrementing g_setup_hits.
 * @param udata Optional pointer to extra increment value.
 * @return GREATEST_ERR_SUCCESS.
 */
static greatest_err_t sample_setup_cb(void *udata) {
  g_setup_hits++;
  if (udata != NULL) {
    (*(unsigned int *)udata)++;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Failing setup callback used to test error percolation in test_pre.
 * @param udata Optional user data pointer.
 * @return GREATEST_ERR_FAILURE when udata is NULL, GREATEST_ERR_NULL_ARG
 * otherwise.
 */
static greatest_err_t failing_setup_cb(void *udata) {
  return udata == NULL ? GREATEST_ERR_FAILURE : GREATEST_ERR_NULL_ARG;
}

/**
 * @brief Sample teardown callback incrementing g_teardown_hits.
 * @param udata Optional pointer to extra increment value.
 * @return GREATEST_ERR_SUCCESS.
 */
static greatest_err_t sample_teardown_cb(void *udata) {
  g_teardown_hits++;
  if (udata != NULL) {
    (*(unsigned int *)udata)++;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Failing teardown callback used to test error percolation in test_post.
 * @param udata Optional user data pointer.
 * @return GREATEST_ERR_FAILURE when udata is NULL, GREATEST_ERR_NULL_ARG
 * otherwise.
 */
static greatest_err_t failing_teardown_cb(void *udata) {
  return udata == NULL ? GREATEST_ERR_FAILURE : GREATEST_ERR_NULL_ARG;
}

/**
 * @brief Sample suite callback incrementing g_suite_hits.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t sample_suite_cb(void) {
  g_suite_hits++;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Failing suite callback used to test error percolation in run_suite.
 * @return GREATEST_ERR_FAILURE.
 */
static greatest_err_t failing_suite_cb(void) { return GREATEST_ERR_FAILURE; }

/**
 * @brief Always-unequal comparison callback for print failure tests.
 * @param expd Expected value pointer.
 * @param got Actual value pointer.
 * @param udata Optional user data.
 * @param out_equal Output equality flag.
 * @return GREATEST_ERR_SUCCESS, or GREATEST_ERR_NULL_ARG on NULL pointers.
 */
static greatest_err_t always_unequal_cb(const void *expd, const void *got,
                                        void *udata, int *out_equal) {
  if (out_equal == NULL || expd == NULL || got == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_equal = (udata != NULL) ? 0 : 0;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print callback that fails when g_custom_print_fail_on reaches 0.
 * @param t Value pointer.
 * @param udata Optional user data.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_FAILURE on injected
 * failure.
 */
static greatest_err_t fallible_print_cb(const void *t, void *udata) {
  if (t == NULL && udata != NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (g_custom_print_fail_on > 0) {
    g_custom_print_fail_on--;
    if (g_custom_print_fail_on == 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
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
 * @brief Test OOM mocking, greatest_memcpy, greatest_ignore_test_fn,
 * greatest_alloc_run_info, and greatest_free_run_info.
 * @return greatest_test_res status.
 */
TEST test_oom_memcpy_and_alloc_run_info(void) {
  greatest_run_info *info = NULL;
  unsigned int mallocs_before = 0;
  unsigned int frees_before = 0;
  char dst[8];
  greatest_err_t rc;

  /* greatest_memcpy branches */
  rc = greatest_memcpy(NULL, sizeof(dst), "abc", 3U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_memcpy(dst, sizeof(dst), NULL, 3U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_memcpy(dst, 2U, "abc", 3U);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  memset(dst, 0, sizeof(dst));
  rc = greatest_memcpy(dst, sizeof(dst), "abc", 0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("", dst);
  rc = greatest_memcpy(dst, sizeof(dst), "abc", 4U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("abc", dst);

  /* greatest_ignore_test_fn branches */
  rc = greatest_ignore_test_fn(0, &inner_pass_test);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_ignore_test_fn(1, &inner_pass_test);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 1. NULL out_info argument */
  rc = greatest_alloc_run_info(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* 2. Simulated OOM (malloc returns NULL on 1st call) */
  mallocs_before = g_malloc_calls;
  g_mock_oom_countdown = 1;
  rc = greatest_alloc_run_info(&info);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  ASSERT_EQ(mallocs_before + 1U, g_malloc_calls);
  ASSERT(info == NULL);

  /* 3. Successful allocation and zero-initialization */
  rc = greatest_alloc_run_info(&info);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(mallocs_before + 2U, g_malloc_calls);
  ASSERT(info != NULL);
  ASSERT_EQ((unsigned int)GREATEST_DEFAULT_WIDTH, info->width);
  ASSERT_EQ(0U, info->tests_run);

  /* 4. Free NULL pointer and valid pointer */
  frees_before = g_free_calls;
  rc = greatest_free_run_info(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  ASSERT_EQ(frees_before, g_free_calls);
  rc = greatest_free_run_info(info);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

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
  rc = greatest_set_exact_name_match();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  rc = greatest_buffer_test_name(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  ASSERT_STR_EQ("", greatest_info.name_buf);

  rc = greatest_set_test_suffix(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_buffer_test_name("short");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("short", greatest_info.name_buf);

  memset(long_name, 'a', sizeof(long_name) - 1U);
  long_name[sizeof(long_name) - 1U] = '\0';
  rc = greatest_buffer_test_name(long_name);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  /* len == size - 1 with non-NULL suffix -> len + 1 < size is FALSE */
  memset(edge_name, 'b', GREATEST_TESTNAME_BUF_SIZE - 1U);
  edge_name[GREATEST_TESTNAME_BUF_SIZE - 1U] = '\0';
  rc = greatest_set_test_suffix("sfx");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_buffer_test_name(edge_name);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  /* Short name + short suffix */
  rc = greatest_set_test_suffix("sfx");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_buffer_test_name("short");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("short_sfx", greatest_info.name_buf);

  /* Short name + oversized suffix */
  memset(long_suffix, 's', sizeof(long_suffix) - 1U);
  long_suffix[sizeof(long_suffix) - 1U] = '\0';
  rc = greatest_set_test_suffix(long_suffix);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_buffer_test_name("short");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ((size_t)(GREATEST_TESTNAME_BUF_SIZE - 1),
            strlen(greatest_info.name_buf));

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/**
 * @brief Test all branches of greatest_test_pre, greatest_test_post,
 * greatest_do_pass/fail/skip, greatest_suite_pre/post, greatest_run_suite, and
 * greatest_print_report.
 * @return greatest_test_res status.
 */
TEST test_runner_lifecycle_branches(void) {
  greatest_run_info *saved = NULL;
  int should_run = 0;
  int all_ok = 0;
  unsigned int verb = 0;
  unsigned int hook_arg = 0;
  unsigned int setup_before = 0;
  unsigned int teardown_before = 0;
  struct greatest_report_t rep;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* NULL and error-percolation paths in greatest_test_pre */
  rc = greatest_test_pre("t", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_test_pre(NULL, &should_run);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* First and second greatest_name_match failures in greatest_test_pre */
  rc = greatest_set_test_filter("flt");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.exact_name_match = 2U;
  rc = greatest_test_pre("t", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_set_test_filter(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_test_exclude("excl");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("t", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.exact_name_match = 0U;
  rc = greatest_set_test_exclude(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* LIST_ONLY mode: matching, fprintf failure, and non-matching */
  rc = greatest_list_only();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("listed_test", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_pre("listed_test", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_set_test_filter("nomatch");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("listed_test", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  rc = greatest_set_test_filter(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.flags = 0U;

  /* Excluded test in normal mode */
  rc = greatest_set_test_exclude("skip_me");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("skip_me", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  rc = greatest_set_test_exclude(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* FIRST_FAIL mode when suite.failed > 0 vs == 0 */
  rc = greatest_stop_at_first_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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

  /* Setup callback failure and success (udata NULL and non-NULL) */
  greatest_info.prng[1].random_order = 0U;
  rc = greatest_set_setup_cb(failing_setup_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("setup_fail_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  setup_before = g_setup_hits;
  rc = greatest_set_setup_cb(sample_setup_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("setup_null_udata_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(setup_before + 1U, g_setup_hits);
  greatest_info.running_test = 0U;

  greatest_info.prng[1].random_order = 1U;
  greatest_info.prng[1].count = 2UL;
  greatest_info.prng[1].state = 2UL;
  rc = greatest_set_setup_cb(sample_setup_cb, &hook_arg);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_pre("shuf_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, should_run);
  ASSERT_EQ(setup_before + 2U, g_setup_hits);

  /* Nested test guard while running_test == 1 (normal and fprintf fail) */
  greatest_info.prng[1].random_order = 0U;
  rc = greatest_test_pre("nested_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, should_run);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_pre("nested_t", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_update_counts_and_reset_suite while running_test != 0 */
  rc = greatest_update_counts_and_reset_suite();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_set_setup_cb(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Teardown failure percolation in greatest_test_post */
  rc = greatest_set_teardown_cb(failing_teardown_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  teardown_before = g_teardown_hits;
  rc = greatest_set_teardown_cb(sample_teardown_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(teardown_before + 1U, g_teardown_hits);

  /* Verbosity & flag validation */
  rc = greatest_set_verbosity(256U);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_set_verbosity(1U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_get_verbosity(&verb);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1U, verb);
  rc = greatest_get_verbosity(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  rc = greatest_set_flag((greatest_flag_t)0);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_set_flag((greatest_flag_t)0x80);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_test_post + do_pass/do_fail/do_skip across verbose/concise */
  rc = greatest_set_teardown_cb(sample_teardown_cb, &hook_arg);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.msg = "verbose_msg";
  greatest_info.fail_file = "file.c";
  greatest_info.fail_line = 10U;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(teardown_before + 4U, g_teardown_hits);

  /* Verbose test_post fprintf/fflush failures */
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fflush_fail_countdown = 1;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  greatest_info.msg = NULL;
  greatest_info.fail_file = NULL;
  rc = greatest_do_pass();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_skip();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Concise mode: col wrap, width == 0, col overflow wraparound, fprintf fails
   */
  rc = greatest_set_teardown_cb(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_verbosity(0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.msg = "concise_msg";
  greatest_info.fail_file = "f.c";
  greatest_info.col = 1U;
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.col = 1U;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.col = 1U;
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.col = 1U;
  g_mock_fprintf_fail_countdown = 3;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  greatest_info.msg = NULL;
  greatest_info.fail_file = NULL;
  greatest_info.col = (unsigned int)-1;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.width = 1U;
  greatest_info.col = 0U;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.width = 1U;
  greatest_info.col = 0U;
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.width = 72U;
  greatest_info.col = 0U;
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.width = 0U;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.width = 72U;

  /* greatest_report_suite: 0, 1, 2 tests + fprintf failures */
  greatest_info.suite.tests_run = 0U;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.suite.tests_run = 1U;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.suite.tests_run = 2U;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_print_report: LIST_ONLY, running_test error, 1/1, 2/2, fprintf
   * fails */
  rc = greatest_list_only();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.flags = 0U;

  greatest_info.running_test = 1U;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.running_test = 0U;

  rc = greatest_update_counts_and_reset_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.tests_run = 1U;
  greatest_info.assertions = 1U;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.tests_run = 2U;
  greatest_info.assertions = 2U;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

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

  rc = greatest_get_report(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_get_report(&rep);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* greatest_suite_pre & greatest_run_suite */
  rc = greatest_suite_pre("s", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_suite_pre(NULL, &should_run);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_suite(NULL, "s");
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_suite(sample_suite_cb, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  greatest_info.running_test = 1U;
  rc = greatest_suite_pre("s_while_running", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.running_test = 0U;

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_suite_pre("s_fprintf_fail", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_set_suite_filter("nomatch");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_run_suite(sample_suite_cb, "s1");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_suite_filter(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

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

  rc = greatest_run_suite(failing_suite_cb, "s_fail_cb");
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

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

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  int fail_at = 0;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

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

  /* Equal callback returning error */
  custom_ti.equal = always_unequal_cb;
  custom_ti.print = NULL;
  rc = greatest_do_assert_equal_t(NULL, "a", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Equal strings & unequal strings without print cb */
  custom_ti.equal = greatest_type_info_string.equal;
  custom_ti.print = NULL;
  rc = greatest_do_assert_equal_t("abc", "abc", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);
  rc = greatest_do_assert_equal_t("abc", "xyz", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);

  /* Print callback and surrounding fprintf failures in do_assert_equal_t */
  custom_ti.equal = always_unequal_cb;
  custom_ti.print = fallible_print_cb;
  g_custom_print_fail_on = 1;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_custom_print_fail_on = 2;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3;
  rc = greatest_do_assert_equal_t("a", "b", &custom_ti, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_string_equal_cb & greatest_string_printf_cb branches */
  rc = greatest_type_info_string.equal("a", "a", NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_type_info_string.equal(NULL, NULL, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);
  rc = greatest_type_info_string.equal(NULL, "a", NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);
  rc = greatest_type_info_string.equal("a", NULL, NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);
  rc = greatest_type_info_string.equal("abX", "abY", &prefix_len, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);
  rc = greatest_type_info_string.equal("axX", "abY", &prefix_len, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);

  rc = greatest_type_info_string.print("hello", NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_type_info_string.print("hello", &prefix_len);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_type_info_string.print(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_type_info_string.print("fail", NULL);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_memory_equal_cb & greatest_memory_printf_cb branches */
  mem_env.exp = exp_bytes;
  mem_env.got = got_bytes;
  mem_env.size = 4U;
  rc = greatest_type_info_memory.equal(exp_bytes, got_bytes, &mem_env, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_type_info_memory.equal("a", "a", NULL, &eq_out);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  mem_env.size = 0U;
  rc = greatest_type_info_memory.equal(NULL, "a", &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);

  mem_env.size = 4U;
  rc = greatest_type_info_memory.equal(NULL, NULL, &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);
  rc = greatest_type_info_memory.equal(NULL, got_bytes, &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);
  rc = greatest_type_info_memory.equal(exp_bytes, NULL, &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq_out);
  memset(exp_bytes, 'A', sizeof(exp_bytes));
  memset(got_bytes, 'A', sizeof(got_bytes));
  rc = greatest_type_info_memory.equal(exp_bytes, got_bytes, &mem_env, &eq_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq_out);

  rc = greatest_type_info_memory.print(got_bytes, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_type_info_memory.print(NULL, &mem_env);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  mem_env.exp = NULL;
  rc = greatest_type_info_memory.print(got_bytes, &mem_env);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  mem_env.exp = exp_bytes;
  mem_env.got = NULL;
  rc = greatest_type_info_memory.print(got_bytes, &mem_env);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* 20-byte hexdump: line 1 (16 matching bytes), line 2 (4 bytes w/ diffs,
   * printable, < 0x20 control, and > 0x7e high byte) */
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

  /* Inject fprintf failures across all 20 calls of 1-byte hexdump */
  mem_env.size = 1U;
  for (fail_at = 1; fail_at <= 20; fail_at++) {
    g_mock_fprintf_fail_countdown = fail_at;
    rc = greatest_type_info_memory.print(got_bytes, &mem_env);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  mem_env.size = 0U;
  rc = greatest_type_info_memory.print(got_bytes, &mem_env);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* PRNG bounds and LCG branches */
  rc = greatest_prng_init_first_pass(-1);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_prng_init_first_pass(2);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_prng_init_first_pass(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_prng_step(-1);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_prng_step(2);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.prng[0].m = 0UL;
  greatest_info.prng[0].count_ceil = 1UL;
  rc = greatest_prng_step(0);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.prng[0].m = 2UL;
  greatest_info.prng[0].count_ceil = 0UL;
  rc = greatest_prng_step(0);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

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
  greatest_info.verbosity = 2U;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_prng_init_second_pass(0, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_prng_init_second_pass(0, 0UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, prng_ok);
  greatest_info.verbosity = 0U;

  greatest_info.prng[0].count = 5UL;
  rc = greatest_prng_init_second_pass(0, 12345UL, &prng_ok);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, prng_ok);
  for (step_i = 0; step_i < 16; step_i++) {
    rc = greatest_prng_step(0);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  int abort_before = 0;
  volatile int exited = 0;
  volatile int aborted = 0;
  greatest_err_t rc;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* greatest_usage with NULL, non-NULL, and fprintf failure */
  rc = greatest_usage(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_usage("runner");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_usage("runner");
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* greatest_parse_options: NULL argv, negative argc, all valid flags, '--' */
  rc = greatest_parse_options(2, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  argv_short[0] = arg_prog;
  rc = greatest_parse_options(-1, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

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
  rc = greatest_parse_options(16, argv_full);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Verbosity overflow via -v when verbosity == 255 */
  greatest_info.verbosity = 255U;
  argv_short[1] = arg_v;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.verbosity = 0U;

  /* Error percolation from usage/fprintf inside parse_options */
  argv_short[1] = arg_h;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  argv_short[1] = arg_help;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  argv_short[1] = arg_s;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  argv_short[1] = arg_unk_short;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  argv_short[1] = arg_unk_short;
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_parse_options(2, argv_short);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Intercepted CLI exit cases: -h, --help, missing -s/-t/-x value, -z,
   * --unknown */
  exited = 0;
  argv_short[1] = arg_h;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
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
    rc = greatest_parse_options(2, argv_short);
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);
  ASSERT_EQ(EXIT_FAILURE, g_last_exit_code);

  /* Intercepted abort() when GREATEST_FLAG_ABORT_ON_FAIL is active */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_abort_on_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  abort_before = g_abort_count;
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
  ASSERT_EQ(abort_before + 1, g_abort_count);

  /* Intercepted clock() == (clock_t)-1 across all 6 GREATEST_SET_TIME sites */
  /* 1. greatest_init */
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    rc = greatest_init();
    if (rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 2. greatest_test_pre */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_err_t post_rc = greatest_test_post(GREATEST_TEST_RES_PASS);
    if (post_rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 4. greatest_suite_pre */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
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
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_err_t spost_rc = greatest_suite_post();
    if (spost_rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  /* 6. greatest_print_report */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  exited = 0;
  g_mock_clock_fail_countdown = 1;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    greatest_err_t rep_rc = greatest_print_report();
    if (rep_rc != GREATEST_ERR_SUCCESS) {
      exited = -1;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  ASSERT_EQ(1, exited);

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/**
 * @brief Core runner coverage suite for greatest.h.
 * @return GREATEST_ERR_SUCCESS.
 */
SUITE(coverage_suite) {
  RUN_TEST(test_oom_memcpy_and_alloc_run_info);
  RUN_TEST(test_name_match_and_buffering);
  RUN_TEST(test_runner_lifecycle_branches);
  RUN_TEST(test_type_callbacks_and_prng);
  RUN_TEST(test_cli_exit_abort_and_clock_failures);
  return GREATEST_ERR_SUCCESS;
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
  RUN_SUITE(coverage_oom_diffs_suite);
  RUN_SUITE(coverage_mocks_reporters_suite);
  GREATEST_MAIN_END();
}
