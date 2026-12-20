/**
 * @file 08_impl_core.h
 * @brief Core runner, option parsing, shuffling, and type callback definitions.
 */

#ifndef GREATEST_INTERNAL_08_IMPL_CORE_H
/** @brief Internal include guard for 08_impl_core.h. */
#define GREATEST_INTERNAL_08_IMPL_CORE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/**
 * @brief Internal structured reporter pre-suite hook.
 * @param suite_name Name of entering suite.
 * @return GREATEST_ERR_SUCCESS on success, or output error.
 */
NO_DISCARD static greatest_err_t
greatest_report_on_suite_pre(const char *suite_name);

/**
 * @brief Internal structured reporter per-test result hook.
 * @param effective_res Test result (PASS, FAIL, or SKIP).
 * @return GREATEST_ERR_SUCCESS on success, or output error.
 */
NO_DISCARD static greatest_err_t
greatest_report_on_test_result(int effective_res);

/**
 * @brief Internal structured reporter post-suite hook.
 * @return GREATEST_ERR_SUCCESS on success, or output error.
 */
NO_DISCARD static greatest_err_t greatest_report_on_suite_post(void);

/**
 * @brief Internal structured reporter end-of-run hook.
 * @return GREATEST_ERR_SUCCESS on success, or output/close error.
 */
NO_DISCARD static greatest_err_t greatest_report_on_finish(void);

/**
 * @brief Internal CTest/CDash `<DartMeasurement>` summary emitter hook.
 * @return GREATEST_ERR_SUCCESS on success, or output error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_ctest_summary(void);

/**
 * @brief Compare two strings using strcmp (or strncmp if udata points to
 * size_t).
 * @param expd Expected string pointer.
 * @param got Actual string pointer.
 * @param udata Optional pointer to size_t byte bound, or NULL.
 * @param out_equal Output pointer set to non-zero when equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_equal is NULL.
 */
NO_DISCARD static greatest_err_t greatest_string_equal_cb(const void *expd,
                                                          const void *got,
                                                          void *udata,
                                                          int *out_equal) {
  size_t *size = (size_t *)udata;
  if (out_equal == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (expd == NULL || got == NULL) {
    *out_equal = (expd == got);
    return GREATEST_ERR_SUCCESS;
  }
  if (size != NULL) {
    *out_equal = (0 == strncmp((const char *)expd, (const char *)got, *size));
  } else {
    *out_equal = (0 == strcmp((const char *)expd, (const char *)got));
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print a C string value (bounded when udata points to size_t) to
 * GREATEST_STDOUT.
 * @param t Pointer to null-terminated string (or NULL).
 * @param udata Optional pointer to size_t prefix length, or NULL.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_string_printf_cb(const void *t,
                                                           void *udata) {
  size_t *size = (size_t *)udata;
  int rc = 0;
  if (t == NULL) {
    rc = GREATEST_FPRINTF(GREATEST_STDOUT, "(null)");
  } else if (size != NULL) {
    rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%.*s", (int)(*size),
                          (const char *)t);
  } else {
    rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s", (const char *)t);
  }
  if (rc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Compare two raw byte buffers using greatest_memory_cmp_env.
 * @param expd Expected byte buffer pointer.
 * @param got Actual byte buffer pointer.
 * @param udata Pointer to greatest_memory_cmp_env specifying comparison length.
 * @param out_equal Output pointer set to non-zero when buffers match, 0
 * otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_equal or udata is NULL.
 */
NO_DISCARD static greatest_err_t greatest_memory_equal_cb(const void *expd,
                                                          const void *got,
                                                          void *udata,
                                                          int *out_equal) {
  greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;
  if (out_equal == NULL || env == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (env->size == 0U) {
    *out_equal = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (expd == NULL || got == NULL) {
    *out_equal = (expd == got);
    return GREATEST_ERR_SUCCESS;
  }
  *out_equal = (0 == memcmp(expd, got, env->size));
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print a formatted hexdump of memory with differing bytes highlighted.
 * @param t Pointer to byte buffer to dump.
 * @param udata Pointer to greatest_memory_cmp_env containing exp, got, and
 * size.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL
 * inputs, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD static greatest_err_t greatest_memory_printf_cb(const void *t,
                                                           void *udata) {
  greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;
  const unsigned char *buf = (const unsigned char *)t;
  unsigned char diff_mark = ' ';
  FILE *out = GREATEST_STDOUT;
  size_t i = 0;
  size_t line_i = 0;
  size_t line_len = 0;
  if (env == NULL || buf == NULL || env->exp == NULL || env->got == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  for (i = 0; i < env->size; i += line_len) {
    diff_mark = ' ';
    line_len = env->size - i;
    if (line_len > 16U) {
      line_len = 16U;
    }
    for (line_i = i; line_i < i + line_len; line_i++) {
      if (env->exp[line_i] != env->got[line_i]) {
        diff_mark = 'X';
      }
    }
    if (GREATEST_FPRINTF(out, "\n%04x %c ", (unsigned int)i, diff_mark) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    for (line_i = i; line_i < i + line_len; line_i++) {
      int m = env->exp[line_i] == env->got[line_i];
      if (GREATEST_FPRINTF(out, "%02x%c", buf[line_i], m ? ' ' : '<') < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
    for (line_i = 0; line_i < 16U - line_len; line_i++) {
      if (GREATEST_FPRINTF(out, "   ") < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
    if (GREATEST_FPRINTF(out, " ") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    for (line_i = i; line_i < i + line_len; line_i++) {
      unsigned char c = buf[line_i];
      if (GREATEST_FPRINTF(out, "%c",
                           (c >= 0x20U && c <= 0x7eU) ? (int)c : '.') < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
  }
  if (GREATEST_FPRINTF(out, "\n") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_memcpy(void *dest, size_t dest_sz,
                                          const void *src, size_t count) {
  if (dest == NULL || src == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (count > dest_sz) {
    return GREATEST_ERR_FAILURE;
  }
  if (count > 0U) {
    GREATEST_RAW_MEMCPY(dest, dest_sz, src, count);
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_test_res greatest_record_fail(const char *file,
                                                  unsigned int line,
                                                  const char *msg) {
  greatest_info.fail_file = file;
  greatest_info.fail_line = line;
  greatest_info.msg = msg;
  if (GREATEST_ABORT_ON_FAIL()) {
    GREATEST_ABORT();
  }
  return GREATEST_TEST_RES_FAIL;
}

NO_DISCARD greatest_err_t greatest_ignore_test_fn(int tag, ...) {
  if (tag != 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_name_match(const char *name,
                                              const char *filter,
                                              int res_if_none, int *out_match) {
  size_t offset = 0;
  size_t filter_len = 0;
  if (out_match == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_match = 0;
  if (name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  filter_len = filter != NULL ? strlen(filter) : 0U;
  if (filter_len == 0U) {
    *out_match = res_if_none;
    return GREATEST_ERR_SUCCESS;
  }
  if (greatest_info.exact_name_match > 1U) {
    return GREATEST_ERR_FAILURE;
  }
  if (greatest_info.exact_name_match != 0U && strlen(name) != filter_len) {
    return GREATEST_ERR_SUCCESS;
  }
  while (name[offset] != '\0') {
    if (name[offset] == filter[0]) {
      if (0 == strncmp(&name[offset], filter, filter_len)) {
        *out_match = 1;
        return GREATEST_ERR_SUCCESS;
      }
    }
    offset++;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_buffer_test_name(const char *name) {
  struct greatest_run_info *g = &greatest_info;
  size_t len = 0;
  size_t size = sizeof(g->name_buf);
  size_t suffix_len = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  memset(g->name_buf, 0x00, size);
  len = name != NULL ? strlen(name) : 0U;
  if (len >= size) {
    len = size - 1U;
  }
  rc = greatest_memcpy(g->name_buf, size, name, len);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (g->name_suffix != NULL && (len + 1U < size)) {
    g->name_buf[len] = '_';
    suffix_len = strlen(g->name_suffix);
    if (len + 1U + suffix_len >= size) {
      suffix_len = size - (len + 1U) - 1U;
    }
    return greatest_memcpy(&g->name_buf[len + 1U], size - (len + 1U),
                           g->name_suffix, suffix_len);
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_test_pre(const char *name,
                                            int *out_should_run) {
  struct greatest_run_info *g = &greatest_info;
  int match_filter = 0;
  int match_exclude = 0;
  int match = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_should_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_should_run = 0;
  rc = greatest_buffer_test_name(name);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_name_match(g->name_buf, g->test_filter, 1, &match_filter);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_name_match(g->name_buf, g->test_exclude, 0, &match_exclude);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  match = match_filter && !match_exclude;
  if (GREATEST_LIST_ONLY()) {
    if (match) {
      if ((g->flags & GREATEST_FLAG_GTEST_LIST) != 0U &&
          g->current_suite_name == NULL) {
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "default.\n") < 0) {
          return GREATEST_ERR_FAILURE;
        }
        g->current_suite_name = "default";
      }
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", g->name_buf) < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
    goto clear;
  }
  if (match && (!GREATEST_FIRST_FAIL() || g->suite.failed == 0U)) {
    struct greatest_prng *p = &g->prng[1];
    if (p->random_order) {
      p->count++;
      if (!p->initialized || ((p->count - 1UL) != p->state)) {
        goto clear;
      }
    }
    if (g->running_test) {
      if (GREATEST_FPRINTF(GREATEST_STDERR,
                           "Error: Test run inside another test.\n") < 0) {
        return GREATEST_ERR_FAILURE;
      }
      return GREATEST_ERR_SUCCESS;
    }
    GREATEST_SET_TIME(g->suite.pre_test);
    g->current_test_failures = 0U;
    g->defer_count = 0U;
    g->trace_depth = 0U;
    g->trace_overflow = 0U;
    if (g->setup != NULL) {
      rc = g->setup(g->setup_udata);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
    }
    p->count_run++;
    g->running_test = 1;
    *out_should_run = 1;
    return GREATEST_ERR_SUCCESS;
  }
clear:
  g->name_suffix = NULL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_pass(void) {
  struct greatest_run_info *g = &greatest_info;
  int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;
  int fmt_rc = 0;
  if (GREATEST_IS_VERBOSE()) {
    fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s %s: %s",
                              color ? "\x1b[32mPASS\x1b[0m" : "PASS",
                              g->name_buf, g->msg != NULL ? g->msg : "");
  } else {
    fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s",
                              color ? "\x1b[32m.\x1b[0m" : ".");
  }
  if (fmt_rc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  g->suite.passed++;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_fail(void) {
  struct greatest_run_info *g = &greatest_info;
  int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;
  const char *fail_kw = color ? "\x1b[31mFAIL\x1b[0m" : "FAIL";
  if (GREATEST_IS_VERBOSE()) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT, "%s %s: %s (" GREATEST_FILE_LINE_FMT ")", fail_kw,
            g->name_buf, g->msg != NULL ? g->msg : "",
            g->fail_file != NULL ? g->fail_file : "?", g->fail_line) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s",
                         color ? "\x1b[31mF\x1b[0m" : "F") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    g->col++;
    if (g->col != 0U) {
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
        return GREATEST_ERR_FAILURE;
      }
      g->col = 0U;
    }
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT, "%s %s: %s (" GREATEST_FILE_LINE_FMT ")\n",
            fail_kw, g->name_buf, g->msg != NULL ? g->msg : "",
            g->fail_file != NULL ? g->fail_file : "?", g->fail_line) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (g->prng[0].random_order != 0U || g->prng[1].random_order != 0U) {
    unsigned long active_seed =
        g->prng[1].random_order != 0U ? g->prng[1].seed : g->prng[0].seed;
    if (GREATEST_FPRINTF(GREATEST_STDOUT, " [seed: " GREATEST_ULONG_FMT "]%s",
                         active_seed, GREATEST_IS_VERBOSE() ? "" : "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (g->trace_depth > 0U) {
    greatest_err_t tr_rc = greatest_trace_print();
    if (tr_rc != GREATEST_ERR_SUCCESS) {
      return tr_rc;
    }
  }
  g->suite.failed++;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_skip(void) {
  struct greatest_run_info *g = &greatest_info;
  int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;
  int fmt_rc = 0;
  if (GREATEST_IS_VERBOSE()) {
    fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s %s: %s",
                              color ? "\x1b[33mSKIP\x1b[0m" : "SKIP",
                              g->name_buf, g->msg != NULL ? g->msg : "");
  } else {
    fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s",
                              color ? "\x1b[33ms\x1b[0m" : "s");
  }
  if (fmt_rc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  g->suite.skipped++;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_test_post(int res) {
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  greatest_err_t defer_rc = GREATEST_ERR_SUCCESS;
  greatest_err_t td_rc = GREATEST_ERR_SUCCESS;
  int effective_res = res;
  GREATEST_SET_TIME(greatest_info.suite.post_test);
  defer_rc = greatest_defer_drain();
  if (greatest_info.teardown != NULL) {
    void *udata = greatest_info.teardown_udata;
    td_rc = greatest_info.teardown(udata);
  }
  if (greatest_info.current_test_failures > 0U) {
    effective_res = (int)GREATEST_TEST_RES_FAIL;
    greatest_info.current_test_failures = 0U;
  }
  greatest_info.running_test = 0;
  if (defer_rc != GREATEST_ERR_SUCCESS) {
    greatest_info.trace_depth = 0U;
    greatest_info.trace_overflow = 0U;
    return defer_rc;
  }
  if (td_rc != GREATEST_ERR_SUCCESS) {
    greatest_info.trace_depth = 0U;
    greatest_info.trace_overflow = 0U;
    return td_rc;
  }
  if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {
    rc = greatest_report_on_test_result(effective_res);
    greatest_info.trace_depth = 0U;
    greatest_info.trace_overflow = 0U;
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    greatest_info.name_suffix = NULL;
    greatest_info.suite.tests_run++;
    return GREATEST_ERR_SUCCESS;
  }
  if (effective_res <= GREATEST_TEST_RES_FAIL) {
    rc = greatest_do_fail();
  } else if (effective_res >= GREATEST_TEST_RES_SKIP) {
    rc = greatest_do_skip();
  } else {
    rc = greatest_do_pass();
  }
  greatest_info.trace_depth = 0U;
  greatest_info.trace_overflow = 0U;
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  greatest_info.name_suffix = NULL;
  greatest_info.suite.tests_run++;
  greatest_info.col++;
  if (GREATEST_IS_VERBOSE()) {
    GREATEST_CLOCK_DIFF(greatest_info.suite.pre_test,
                        greatest_info.suite.post_test);
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (greatest_info.width > 0U &&
             greatest_info.col % greatest_info.width == 0U) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    greatest_info.col = 0U;
  }
  if (GREATEST_FFLUSH(GREATEST_STDOUT) != 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_report_suite(void) {
  if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {
    return greatest_report_on_suite_post();
  }
  if (greatest_info.suite.tests_run > 0U) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\n" GREATEST_UINT_FMT " test%s - " GREATEST_UINT_FMT
                         " passed, " GREATEST_UINT_FMT
                         " failed, " GREATEST_UINT_FMT " skipped",
                         greatest_info.suite.tests_run,
                         greatest_info.suite.tests_run == 1U ? "" : "s",
                         greatest_info.suite.passed, greatest_info.suite.failed,
                         greatest_info.suite.skipped) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    GREATEST_CLOCK_DIFF(greatest_info.suite.pre_suite,
                        greatest_info.suite.post_suite);
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_update_counts_and_reset_suite(void) {
  if (greatest_info.running_test != 0U) {
    return GREATEST_ERR_FAILURE;
  }
  greatest_info.setup = NULL;
  greatest_info.setup_udata = NULL;
  greatest_info.teardown = NULL;
  greatest_info.teardown_udata = NULL;
  greatest_info.passed += greatest_info.suite.passed;
  greatest_info.failed += greatest_info.suite.failed;
  greatest_info.skipped += greatest_info.suite.skipped;
  greatest_info.tests_run += greatest_info.suite.tests_run;
  memset(&greatest_info.suite, 0, sizeof(greatest_info.suite));
  greatest_info.col = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_suite_pre(const char *suite_name,
                                             int *out_should_run) {
  struct greatest_prng *p = &greatest_info.prng[0];
  int match = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_should_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_should_run = 0;
  rc = greatest_name_match(suite_name, greatest_info.suite_filter, 1, &match);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (!match || (GREATEST_FAILURE_ABORT())) {
    return GREATEST_ERR_SUCCESS;
  }
  if (p->random_order) {
    p->count++;
    if (!p->initialized || ((p->count - 1UL) != p->state)) {
      return GREATEST_ERR_SUCCESS;
    }
  }
  if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC &&
      greatest_info.report_suite_open != 0U) {
    rc = greatest_report_on_suite_post();
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  rc = greatest_update_counts_and_reset_suite();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  greatest_info.current_suite_name = suite_name;
  if (GREATEST_GTEST_LIST() && GREATEST_LIST_ONLY()) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s.\n", suite_name) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    *out_should_run = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {
    rc = greatest_report_on_suite_pre(suite_name);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  } else if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n* Suite %s:\n", suite_name) <
             0) {
    return GREATEST_ERR_FAILURE;
  }
  p->count_run++;
  GREATEST_SET_TIME(greatest_info.suite.pre_suite);
  if (greatest_info.suite_setup != NULL) {
    rc = greatest_info.suite_setup(greatest_info.suite_setup_udata);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  *out_should_run = 1;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_suite_post(void) {
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (GREATEST_GTEST_LIST() && GREATEST_LIST_ONLY()) {
    return GREATEST_ERR_SUCCESS;
  }
  GREATEST_SET_TIME(greatest_info.suite.post_suite);
  if (greatest_info.suite_teardown != NULL) {
    rc = greatest_info.suite_teardown(greatest_info.suite_teardown_udata);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  return greatest_report_suite();
}

NO_DISCARD greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,
                                             const char *suite_name) {
  int greatest_should_run = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (suite_cb == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  rc = greatest_suite_pre(suite_name, &greatest_should_run);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (greatest_should_run) {
    unsigned int prev_in_suite = greatest_info.in_suite;
    greatest_info.suite_err = GREATEST_ERR_SUCCESS;
    greatest_info.in_suite = 1U;
    suite_cb();
    greatest_info.in_suite = prev_in_suite;
    if (greatest_info.suite_err != GREATEST_ERR_SUCCESS) {
      return greatest_info.suite_err;
    }
    return greatest_suite_post();
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_equal_t(
    const void *expd, const void *got, greatest_type_info *type_info,
    void *udata, int *out_eq) {
  int eq = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (type_info == NULL || type_info->equal == NULL) {
    return GREATEST_ERR_SUCCESS;
  }
  rc = type_info->equal(expd, got, udata, &eq);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (!eq) {
    if (type_info->print != NULL) {
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ") < 0) {
        return GREATEST_ERR_FAILURE;
      }
      rc = type_info->print(expd, udata);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ") < 0) {
        return GREATEST_ERR_FAILURE;
      }
      rc = type_info->print(got, udata);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_usage(const char *name) {
  static const char usage_part1[] =
      "  -h, --help  print this Help\n"
      "  -l          List suites and tests, then exit (dry run)\n"
      "  -f          Stop runner after first failure\n"
      "  -a          Abort on first failure (implies -f)\n"
      "  -v          Verbose output\n";
  static const char usage_part2[] =
      "  -s SUITE    only run suites containing substring SUITE\n"
      "  -t TEST     only run tests containing substring TEST\n"
      "  -e          only run exact name match for -s or -t\n"
      "  -x EXCLUDE  exclude tests containing substring EXCLUDE\n"
      "  -u          Update golden snapshot files instead of comparing\n";
  static const char usage_part3[] =
      "  -S SEED     override shuffle PRNG seed\n"
      "  -R COUNT    set repeat iteration count (1..65535)\n"
      "  --color     enable ANSI color output\n"
      "  --ctest-dart  emit CTest/CDash <DartMeasurement> metrics\n"
      "  --tap, --tap14 [--tap14-file PATH]  emit TAP v13 / TAP v14\n"
      "  --junit [--junit-file PATH]         emit JUnit XML\n";
  static const char usage_part4[] =
      "  --sonarqube [--sonarqube-file PATH] emit SonarQube XML\n"
      "  --subunit [--subunit-file PATH]     emit Subunit v1 stream\n"
      "  --dejagnu [--dejagnu-file PATH]     emit DejaGnu summary\n"
      "  --teamcity, --github                emit TeamCity / GitHub CI "
      "logs\n"
      "  --json [--json-file PATH]           emit flat JSON\n"
      "  --ctrf [--ctrf-file PATH]           emit CTRF JSON\n"
      "  --gtest-json [--gtest-json-file P]  emit GoogleTest JSON\n"
      "  --sarif [--sarif-file PATH]         emit SARIF v2.1.0 JSON\n";
  static const char usage_part5[] =
      "This program contains tests written using Google Test compatible "
      "flags:\n"
      "  --gtest_list_tests, --gtest_filter=PAT, "
      "--gtest_output=xml|json[:PATH]\n"
      "  Env: GREATEST_OUTPUT, GREATEST_OUTPUT_FILE, GREATEST_COLOR, "
      "NO_COLOR,\n"
      "       GREATEST_FILTER, GREATEST_SEED, GREATEST_REPEAT\n";
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "Usage: %s [-hlfavexu] [-s SUITE] [-t TEST] "
                       "[-x EXCLUDE] [-S SEED] [-R COUNT]\n%s%s%s%s%s",
                       name != NULL ? name : "test", usage_part1, usage_part2,
                       usage_part3, usage_part4, usage_part5) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Parse a non-empty decimal unsigned long CLI argument without errno.
 * @param str Input decimal string.
 * @param out_val Output pointer receiving parsed unsigned long.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_FAILURE on non-digits,
 * or GREATEST_ERR_BOUNDS on unsigned long overflow.
 */
NO_DISCARD static greatest_err_t
greatest_parse_ulong_arg(const char *str, unsigned long *out_val) {
  unsigned long val = 0UL;
  size_t i = 0U;
  if (str == NULL || str[0] == '\0') {
    return GREATEST_ERR_FAILURE;
  }
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned long digit = 0UL;
    if (str[i] < '0' || str[i] > '9') {
      return GREATEST_ERR_FAILURE;
    }
    digit = (unsigned long)(str[i] - '0');
    if (val > (((~0UL) - digit) / 10UL)) {
      return GREATEST_ERR_BOUNDS;
    }
    val = (val * 10UL) + digit;
  }
  *out_val = val;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Case-insensitive ASCII comparison against a lowercase table literal.
 * @param str Input string (may contain uppercase ASCII).
 * @param lower_lit Lowercase ASCII literal to match.
 * @return 1 when equal ignoring ASCII case, 0 otherwise.
 */
NO_DISCARD static int greatest_ascii_eq_nocase(const char *str,
                                               const char *lower_lit) {
  size_t i = 0U;
  for (i = 0U;; i++) {
    unsigned char ca = (unsigned char)str[i];
    unsigned char cb = (unsigned char)lower_lit[i];
    if (ca >= (unsigned char)'A' && ca <= (unsigned char)'Z') {
      ca = (unsigned char)(ca + ((unsigned char)'a' - (unsigned char)'A'));
    }
    if (ca != cb) {
      return 0;
    }
    if (ca == 0U) {
      return 1;
    }
  }
}

/**
 * @brief Parse common boolean environment/CLI tokens.
 * @param val Null-terminated token string.
 * @return 1 for truthy, 0 for falsy, or -1 for auto/unrecognized.
 */
NO_DISCARD static int greatest_parse_bool_flag(const char *val) {
  static const char *const yes_vals[5] = {"1", "yes", "true", "always", "on"};
  static const char *const no_vals[5] = {"0", "no", "false", "never", "off"};
  size_t i = 0U;
  for (i = 0U; i < 5U; i++) {
    if (greatest_ascii_eq_nocase(val, yes_vals[i])) {
      return 1;
    }
  }
  for (i = 0U; i < 5U; i++) {
    if (greatest_ascii_eq_nocase(val, no_vals[i])) {
      return 0;
    }
  }
  return -1;
}

/**
 * @brief Map a case-insensitive reporter name to greatest_output_fmt_t.
 * @param name Format identifier string.
 * @param out_fmt Output pointer receiving resolved format enum.
 * @return 1 if recognized, 0 otherwise.
 */
NO_DISCARD static int greatest_parse_fmt_name(const char *name,
                                              greatest_output_fmt_t *out_fmt) {
  static const struct {
    const char *name;
    greatest_output_fmt_t fmt;
  } fmt_names[17] = {{"classic", GREATEST_OUTPUT_CLASSIC},
                     {"tap", GREATEST_OUTPUT_TAP},
                     {"tap13", GREATEST_OUTPUT_TAP},
                     {"tap14", GREATEST_OUTPUT_TAP14},
                     {"junit", GREATEST_OUTPUT_JUNIT},
                     {"xml", GREATEST_OUTPUT_JUNIT},
                     {"sonarqube", GREATEST_OUTPUT_SONARQUBE},
                     {"subunit", GREATEST_OUTPUT_SUBUNIT},
                     {"dejagnu", GREATEST_OUTPUT_DEJAGNU},
                     {"teamcity", GREATEST_OUTPUT_TEAMCITY},
                     {"clion", GREATEST_OUTPUT_TEAMCITY},
                     {"github", GREATEST_OUTPUT_GITHUB},
                     {"json", GREATEST_OUTPUT_JSON},
                     {"ctrf", GREATEST_OUTPUT_CTRF},
                     {"gtest-json", GREATEST_OUTPUT_GTEST_JSON},
                     {"gtest_json", GREATEST_OUTPUT_GTEST_JSON},
                     {"sarif", GREATEST_OUTPUT_SARIF}};
  size_t i = 0U;
  for (i = 0U; i < 17U; i++) {
    if (greatest_ascii_eq_nocase(name, fmt_names[i].name)) {
      *out_fmt = fmt_names[i].fmt;
      return 1;
    }
  }
  return 0;
}

/**
 * @brief Strip leading and trailing '*' wildcards from a mutable token.
 * @param s Mutable null-terminated token buffer.
 * @param out_trimmed Output pointer receiving trimmed substring start.
 */
static void greatest_trim_stars(char *s, const char **out_trimmed) {
  size_t len = 0U;
  while (*s == '*') {
    s++;
  }
  len = strlen(s);
  while (len > 0U && s[len - 1U] == '*') {
    len--;
    s[len] = '\0';
  }
  *out_trimmed = s;
}

NO_DISCARD greatest_err_t greatest_set_gtest_filter(const char *pattern) {
  char *buf = greatest_info.filter_buf;
  char *colon = NULL;
  char *dot = NULL;
  const char *s_part = NULL;
  const char *t_part = NULL;
  size_t len = 0U;
  int has_wildcard = 0;
  if (pattern == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  len = strlen(pattern);
  if (len >= sizeof(greatest_info.filter_buf)) {
    return GREATEST_ERR_BOUNDS;
  }
  GREATEST_RAW_MEMCPY(buf, sizeof(greatest_info.filter_buf), pattern, len + 1U);
  greatest_info.suite_filter = NULL;
  greatest_info.test_filter = NULL;
  greatest_info.test_exclude = NULL;
  greatest_info.exact_name_match = 0U;
  colon = (strchr)(buf, ':');
  if (colon != NULL) {
    *colon = '\0';
  }
  if (buf[0] == '\0' || 0 == strcmp(buf, "*")) {
    return GREATEST_ERR_SUCCESS;
  }
  if (buf[0] == '-') {
    dot = (strchr)(&buf[1], '.');
    greatest_trim_stars(dot != NULL ? (dot + 1) : &buf[1], &t_part);
    if (t_part[0] != '\0') {
      greatest_info.test_exclude = t_part;
    }
    return GREATEST_ERR_SUCCESS;
  }
  has_wildcard = ((strchr)(buf, '*') != NULL);
  dot = (strchr)(buf, '.');
  if (dot != NULL) {
    *dot = '\0';
    greatest_trim_stars(buf, &s_part);
    greatest_trim_stars(dot + 1, &t_part);
    if (s_part[0] != '\0' && 0 != strcmp(s_part, "default")) {
      greatest_info.suite_filter = s_part;
    }
    if (t_part[0] != '\0') {
      greatest_info.test_filter = t_part;
    }
  } else {
    greatest_trim_stars(buf, &t_part);
    if (t_part[0] != '\0') {
      greatest_info.test_filter = t_part;
    }
  }
  if (!has_wildcard) {
    greatest_info.exact_name_match = 1U;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Open a GoogleTest --gtest_output / GTEST_OUTPUT xml[:path] or
 * json[:path] report destination (using FAT16 8.3 safe default filenames).
 * @param spec Format and optional ":path" specification string.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_BOUNDS on bad spec, or
 * GREATEST_ERR_IO on file open error.
 */
NO_DISCARD static greatest_err_t greatest_apply_gtest_output(const char *spec) {
  greatest_output_fmt_t fmt = GREATEST_OUTPUT_JUNIT;
  const char *default_path = "TEST_DTL.XML";
  const char *rest = NULL;
  if (0 == strncmp(spec, "xml", 3)) {
    rest = &spec[3];
  } else if (0 == strncmp(spec, "json", 4)) {
    fmt = GREATEST_OUTPUT_GTEST_JSON;
    default_path = "TEST_DTL.JSN";
    rest = &spec[4];
  } else {
    return GREATEST_ERR_BOUNDS;
  }
  if (rest[0] == '\0' || (rest[0] == ':' && rest[1] == '\0')) {
    return greatest_open_report_file(default_path, fmt);
  }
  if (rest[0] == ':') {
    return greatest_open_report_file(&rest[1], fmt);
  }
  return GREATEST_ERR_BOUNDS;
}

/**
 * @brief Read the first non-empty environment variable from a priority list.
 * @param names Ordered array of environment variable names.
 * @param count Number of entries in names.
 * @param buf Destination stack buffer.
 * @param buf_sz Capacity of buf in bytes.
 */
static void greatest_first_env(const char *const *names, size_t count,
                               char *buf, size_t buf_sz) {
  size_t i = 0U;
  buf[0] = '\0';
  for (i = 0U; i < count; i++) {
    GREATEST_GETENV_BUF(names[i], buf, buf_sz);
    if (buf[0] != '\0') {
      return;
    }
  }
}

NO_DISCARD greatest_err_t greatest_apply_env(void) {
  static const char *const tc_vars[2] = {"TEAMCITY_VERSION",
                                         "TEAMCITY_PROCESS_FLOW_ID"};
  static const char *const color_vars[3] = {"GREATEST_COLOR", "GTEST_COLOR",
                                            "CLICOLOR_FORCE"};
  static const char *const filter_vars[2] = {"GREATEST_FILTER", "GTEST_FILTER"};
  static const char *const seed_vars[2] = {"GREATEST_SEED",
                                           "GTEST_RANDOM_SEED"};
  static const char *const repeat_vars[2] = {"GREATEST_REPEAT", "GTEST_REPEAT"};
  char val[GREATEST_FILTER_BUF_SIZE];
  char file_val[GREATEST_FILTER_BUF_SIZE];
  unsigned long parsed_ul = 0UL;
  int bool_v = -1;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  GREATEST_GETENV_BUF("GREATEST_OUTPUT", val, sizeof(val));
  GREATEST_GETENV_BUF("GREATEST_OUTPUT_FILE", file_val, sizeof(file_val));
  if (val[0] != '\0') {
    greatest_output_fmt_t fmt = GREATEST_OUTPUT_CLASSIC;
    if (greatest_ascii_eq_nocase(val, "auto")) {
      greatest_first_env(tc_vars, 2U, val, sizeof(val));
      if (val[0] != '\0') {
        fmt = GREATEST_OUTPUT_TEAMCITY;
      } else {
        GREATEST_GETENV_BUF("GITHUB_ACTIONS", val, sizeof(val));
        if (greatest_parse_bool_flag(val) == 1) {
          fmt = GREATEST_OUTPUT_GITHUB;
        }
      }
    } else if (!greatest_parse_fmt_name(val, &fmt)) {
      return GREATEST_ERR_BOUNDS;
    }
    if (file_val[0] != '\0' && fmt != GREATEST_OUTPUT_CLASSIC) {
      rc = greatest_open_report_file(file_val, fmt);
    } else {
      rc = greatest_set_output_format(fmt);
    }
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  } else {
    GREATEST_GETENV_BUF("GTEST_OUTPUT", val, sizeof(val));
    if (val[0] != '\0') {
      rc = greatest_apply_gtest_output(val);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
    } else {
      greatest_first_env(tc_vars, 2U, val, sizeof(val));
      if (val[0] != '\0') {
        rc = greatest_set_output_format(GREATEST_OUTPUT_TEAMCITY);
      }
    }
  }

  GREATEST_GETENV_BUF("NO_COLOR", val, sizeof(val));
  if (val[0] != '\0') {
    rc = greatest_set_color(0);
  } else {
    greatest_first_env(color_vars, 3U, val, sizeof(val));
    bool_v = greatest_parse_bool_flag(val);
    if (bool_v >= 0) {
      rc = greatest_set_color(bool_v);
    }
  }

  greatest_first_env(filter_vars, 2U, val, sizeof(val));
  if (val[0] != '\0') {
    rc = greatest_set_gtest_filter(val);
  }

  greatest_first_env(seed_vars, 2U, val, sizeof(val));
  if (val[0] != '\0') {
    if (greatest_parse_ulong_arg(val, &parsed_ul) != GREATEST_ERR_SUCCESS) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_set_seed(parsed_ul);
  }

  greatest_first_env(repeat_vars, 2U, val, sizeof(val));
  if (val[0] != '\0') {
    if (greatest_parse_ulong_arg(val, &parsed_ul) != GREATEST_ERR_SUCCESS ||
        parsed_ul == 0UL || parsed_ul > 65535UL) {
      return GREATEST_ERR_BOUNDS;
    }
    rc = greatest_set_repeat((unsigned int)parsed_ul);
  }

  GREATEST_GETENV_BUF("GREATEST_UPDATE_SNAPSHOTS", val, sizeof(val));
  if (greatest_parse_bool_flag(val) == 1) {
    rc = greatest_set_update_snapshots(1);
  }

  GREATEST_GETENV_BUF("GREATEST_CTEST_DART", val, sizeof(val));
  if (greatest_parse_bool_flag(val) == 1) {
    rc = greatest_set_ctest_dart(1);
  } else {
    GREATEST_GETENV_BUF("DART_TEST_FROM_DART", val, sizeof(val));
    if (val[0] != '\0') {
      rc = greatest_set_ctest_dart(1);
    }
  }
  return rc;
}

/**
 * @brief Match a "--key=val" or "--key val" option in argv.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param io_idx In/out current argument index.
 * @param key Option prefix (without '=').
 * @param out_val Output pointer receiving value string (or NULL if missing).
 * @param out_hit Output flag set to 1 when key matched, 0 otherwise.
 */
static void greatest_match_kv_opt(int argc, char **argv, int *io_idx,
                                  const char *key, const char **out_val,
                                  int *out_hit) {
  const char *arg = argv[*io_idx];
  size_t klen = strlen(key);
  *out_val = NULL;
  *out_hit = 0;
  if (0 == strncmp(arg, key, klen)) {
    if (arg[klen] == '=') {
      *out_hit = 1;
      *out_val = &arg[klen + 1U];
    } else if (arg[klen] == '\0') {
      *out_hit = 1;
      if (argc > (*io_idx) + 1) {
        (*io_idx)++;
        *out_val = argv[*io_idx];
      }
    }
  }
}

/**
 * @brief Parse GoogleTest IDE adapter CLI options (--gtest_*).
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param io_idx In/out current argument index.
 * @param out_matched Output flag set to 1 if option was handled, 0 if unknown.
 * @return GREATEST_ERR_SUCCESS on success, or percolated I/O/output error.
 */
NO_DISCARD static greatest_err_t
greatest_parse_gtest_opt(int argc, char **argv, int *io_idx, int *out_matched) {
  static const char *const noop_prefixes[5] = {
      "--gtest_also_run_disabled_tests", "--gtest_shuffle",
      "--gtest_print_time", "--gtest_catch_exceptions", "--gtest_brief"};
  const char *arg = argv[*io_idx];
  const char *opt_val = NULL;
  unsigned long parsed_ul = 0UL;
  size_t k = 0U;
  int hit = 0;
  int bool_v = -1;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  *out_matched = 1;
  if (0 == strcmp("--gtest_list_tests", arg)) {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags | GREATEST_FLAG_GTEST_LIST);
    return greatest_list_only();
  }
  if (0 == strcmp("--gtest_break_on_failure", arg)) {
    return greatest_abort_on_fail();
  }
  for (k = 0U; k < 5U; k++) {
    if (0 == strncmp(arg, noop_prefixes[k], strlen(noop_prefixes[k]))) {
      return GREATEST_ERR_SUCCESS;
    }
  }
  greatest_match_kv_opt(argc, argv, io_idx, "--gtest_filter", &opt_val, &hit);
  if (hit) {
    if (opt_val == NULL ||
        greatest_set_gtest_filter(opt_val) != GREATEST_ERR_SUCCESS) {
      rc = greatest_usage(argv[0]);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      GREATEST_EXIT(EXIT_FAILURE);
    }
    return GREATEST_ERR_SUCCESS;
  }
  greatest_match_kv_opt(argc, argv, io_idx, "--gtest_output", &opt_val, &hit);
  if (hit) {
    if (opt_val == NULL) {
      rc = greatest_usage(argv[0]);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      GREATEST_EXIT(EXIT_FAILURE);
    } else {
      rc = greatest_apply_gtest_output(opt_val);
      if (rc == GREATEST_ERR_BOUNDS) {
        rc = greatest_usage(argv[0]);
        if (rc != GREATEST_ERR_SUCCESS) {
          return rc;
        }
        GREATEST_EXIT(EXIT_FAILURE);
      }
    }
    return rc;
  }
  greatest_match_kv_opt(argc, argv, io_idx, "--gtest_color", &opt_val, &hit);
  if (hit) {
    if (opt_val == NULL) {
      rc = greatest_usage(argv[0]);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      GREATEST_EXIT(EXIT_FAILURE);
    } else {
      bool_v = greatest_parse_bool_flag(opt_val);
      if (bool_v >= 0) {
        rc = greatest_set_color(bool_v);
      }
    }
    return rc;
  }
  greatest_match_kv_opt(argc, argv, io_idx, "--gtest_repeat", &opt_val, &hit);
  if (hit) {
    if (opt_val == NULL ||
        greatest_parse_ulong_arg(opt_val, &parsed_ul) != GREATEST_ERR_SUCCESS ||
        parsed_ul == 0UL || parsed_ul > 65535UL) {
      rc = greatest_usage(argv[0]);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      GREATEST_EXIT(EXIT_FAILURE);
    } else {
      rc = greatest_set_repeat((unsigned int)parsed_ul);
    }
    return rc;
  }
  greatest_match_kv_opt(argc, argv, io_idx, "--gtest_random_seed", &opt_val,
                        &hit);
  if (hit) {
    if (opt_val == NULL ||
        greatest_parse_ulong_arg(opt_val, &parsed_ul) != GREATEST_ERR_SUCCESS) {
      rc = greatest_usage(argv[0]);
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
      GREATEST_EXIT(EXIT_FAILURE);
    } else {
      rc = greatest_set_seed(parsed_ul);
    }
    return rc;
  }
  *out_matched = 0;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_parse_options(int argc, char **argv) {
  int i = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (argv == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (argc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  for (i = 1; i < argc; i++) {
    if (argv[i] != NULL && argv[i][0] == '-') {
      char f = argv[i][1];
      unsigned long parsed_ul = 0UL;
      rc = GREATEST_ERR_SUCCESS;
      if ((f == 's' || f == 't' || f == 'x' || f == 'S' || f == 'R') &&
          argc <= i + 1) {
        rc = greatest_usage(argv[0]);
        if (rc != GREATEST_ERR_SUCCESS) {
          return rc;
        }
        GREATEST_EXIT(EXIT_FAILURE);
      } else if (f == 'h') {
        rc = greatest_usage(argv[0]);
        if (rc != GREATEST_ERR_SUCCESS) {
          return rc;
        }
        GREATEST_EXIT(EXIT_SUCCESS);
      } else {
        switch (f) {
        case 's':
          rc = greatest_set_suite_filter(argv[i + 1]);
          i++;
          break;
        case 't':
          rc = greatest_set_test_filter(argv[i + 1]);
          i++;
          break;
        case 'x':
          rc = greatest_set_test_exclude(argv[i + 1]);
          i++;
          break;
        case 'S':
          if (greatest_parse_ulong_arg(argv[i + 1], &parsed_ul) !=
              GREATEST_ERR_SUCCESS) {
            rc = greatest_usage(argv[0]);
            if (rc != GREATEST_ERR_SUCCESS) {
              return rc;
            }
            GREATEST_EXIT(EXIT_FAILURE);
          } else {
            rc = greatest_set_seed(parsed_ul);
            i++;
          }
          break;
        case 'R':
          if (greatest_parse_ulong_arg(argv[i + 1], &parsed_ul) !=
                  GREATEST_ERR_SUCCESS ||
              parsed_ul == 0UL || parsed_ul > 65535UL) {
            rc = greatest_usage(argv[0]);
            if (rc != GREATEST_ERR_SUCCESS) {
              return rc;
            }
            GREATEST_EXIT(EXIT_FAILURE);
          } else {
            rc = greatest_set_repeat((unsigned int)parsed_ul);
            i++;
          }
          break;
        case 'e':
          rc = greatest_set_exact_name_match();
          break;
        case 'f':
          rc = greatest_stop_at_first_fail();
          break;
        case 'a':
          rc = greatest_abort_on_fail();
          break;
        case 'l':
          rc = greatest_list_only();
          break;
        case 'v':
          rc = greatest_set_verbosity((unsigned int)greatest_info.verbosity +
                                      1U);
          break;
        case 'u':
          rc = greatest_set_update_snapshots(1);
          break;
        default:
        case '-': {
          static const struct {
            const char *opt;
            greatest_output_fmt_t fmt;
            int has_path;
          } fmt_opts[21] = {
              {"--tap", GREATEST_OUTPUT_TAP, 0},
              {"--tap14", GREATEST_OUTPUT_TAP14, 0},
              {"--tap14-file", GREATEST_OUTPUT_TAP14, 1},
              {"--junit", GREATEST_OUTPUT_JUNIT, 0},
              {"--junit-file", GREATEST_OUTPUT_JUNIT, 1},
              {"--sonarqube", GREATEST_OUTPUT_SONARQUBE, 0},
              {"--sonarqube-file", GREATEST_OUTPUT_SONARQUBE, 1},
              {"--subunit", GREATEST_OUTPUT_SUBUNIT, 0},
              {"--subunit-file", GREATEST_OUTPUT_SUBUNIT, 1},
              {"--dejagnu", GREATEST_OUTPUT_DEJAGNU, 0},
              {"--dejagnu-file", GREATEST_OUTPUT_DEJAGNU, 1},
              {"--teamcity", GREATEST_OUTPUT_TEAMCITY, 0},
              {"--github", GREATEST_OUTPUT_GITHUB, 0},
              {"--json", GREATEST_OUTPUT_JSON, 0},
              {"--json-file", GREATEST_OUTPUT_JSON, 1},
              {"--ctrf", GREATEST_OUTPUT_CTRF, 0},
              {"--ctrf-file", GREATEST_OUTPUT_CTRF, 1},
              {"--gtest-json", GREATEST_OUTPUT_GTEST_JSON, 0},
              {"--gtest-json-file", GREATEST_OUTPUT_GTEST_JSON, 1},
              {"--sarif", GREATEST_OUTPUT_SARIF, 0},
              {"--sarif-file", GREATEST_OUTPUT_SARIF, 1}};
          size_t opt_idx = 0U;
          int matched_fmt_opt = 0;
          if (0 == strncmp("--help", argv[i], 6)) {
            rc = greatest_usage(argv[0]);
            if (rc != GREATEST_ERR_SUCCESS) {
              return rc;
            }
            GREATEST_EXIT(EXIT_SUCCESS);
          } else if (0 == strcmp("--update-snapshots", argv[i])) {
            rc = greatest_set_update_snapshots(1);
          } else if (0 == strcmp("--color", argv[i])) {
            rc = greatest_set_color(1);
          } else if (0 == strcmp("--ctest-dart", argv[i])) {
            rc = greatest_set_ctest_dart(1);
          } else if (0 == strcmp("--", argv[i])) {
            return GREATEST_ERR_SUCCESS;
          } else {
            if (0 == strncmp("--gtest_", argv[i], 8)) {
              rc = greatest_parse_gtest_opt(argc, argv, &i, &matched_fmt_opt);
            }
            if (!matched_fmt_opt) {
              for (opt_idx = 0U; opt_idx < 21U; opt_idx++) {
                if (0 == strcmp(fmt_opts[opt_idx].opt, argv[i])) {
                  matched_fmt_opt = 1;
                  if (fmt_opts[opt_idx].has_path != 0) {
                    if (argc <= i + 1) {
                      rc = greatest_usage(argv[0]);
                      if (rc != GREATEST_ERR_SUCCESS) {
                        return rc;
                      }
                      GREATEST_EXIT(EXIT_FAILURE);
                    } else {
                      rc = greatest_open_report_file(argv[i + 1],
                                                     fmt_opts[opt_idx].fmt);
                      i++;
                    }
                  } else {
                    rc = greatest_set_output_format(fmt_opts[opt_idx].fmt);
                  }
                  break;
                }
              }
            }
            if (!matched_fmt_opt) {
              if (GREATEST_FPRINTF(GREATEST_STDOUT, "Unknown argument '%s'\n",
                                   argv[i]) < 0) {
                return GREATEST_ERR_FAILURE;
              }
              rc = greatest_usage(argv[0]);
              if (rc != GREATEST_ERR_SUCCESS) {
                return rc;
              }
              GREATEST_EXIT(EXIT_FAILURE);
            }
          }
        }
        }
      }
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_all_passed(int *out_passed) {
  if (out_passed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_passed = (greatest_info.failed == 0U);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_test_filter(const char *filter) {
  greatest_info.test_filter = filter;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_test_exclude(const char *filter) {
  greatest_info.test_exclude = filter;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_suite_filter(const char *filter) {
  greatest_info.suite_filter = filter;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_exact_name_match(void) {
  greatest_info.exact_name_match = 1U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_stop_at_first_fail(void) {
  return greatest_set_flag(GREATEST_FLAG_FIRST_FAIL);
}

NO_DISCARD greatest_err_t greatest_abort_on_fail(void) {
  return greatest_set_flag(GREATEST_FLAG_ABORT_ON_FAIL);
}

NO_DISCARD greatest_err_t greatest_list_only(void) {
  return greatest_set_flag(GREATEST_FLAG_LIST_ONLY);
}

NO_DISCARD greatest_err_t
greatest_get_report(struct greatest_report_t *report) {
  if (report == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  report->passed = greatest_info.passed;
  report->failed = greatest_info.failed;
  report->skipped = greatest_info.skipped;
  report->assertions = greatest_info.assertions;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_get_verbosity(unsigned int *out_verbosity) {
  if (out_verbosity == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_verbosity = (unsigned int)greatest_info.verbosity;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_verbosity(unsigned int verbosity) {
  if (verbosity > 0xFFU) {
    return GREATEST_ERR_FAILURE;
  }
  greatest_info.verbosity = (unsigned char)verbosity;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_flag(greatest_flag_t flag) {
  if (((unsigned int)flag == 0U) || (((unsigned int)flag & ~0x7FU) != 0U)) {
    return GREATEST_ERR_FAILURE;
  }
  greatest_info.flags =
      (unsigned char)(greatest_info.flags | (unsigned char)flag);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_update_snapshots(int enable) {
  if (enable != 0) {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags |
                        (unsigned char)GREATEST_FLAG_UPDATE_SNAPSHOTS);
  } else {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags &
                        (unsigned char)(~GREATEST_FLAG_UPDATE_SNAPSHOTS));
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_test_suffix(const char *suffix) {
  greatest_info.name_suffix = suffix;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_setup_cb(greatest_setup_cb *cb,
                                                void *udata) {
  greatest_info.setup = cb;
  greatest_info.setup_udata = udata;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_teardown_cb(greatest_teardown_cb *cb,
                                                   void *udata) {
  greatest_info.teardown = cb;
  greatest_info.teardown_udata = udata;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_prng_init_first_pass(int id) {
  if (id < 0 || id > 1) {
    return GREATEST_ERR_FAILURE;
  }
  greatest_info.prng[id].random_order = 1U;
  greatest_info.prng[id].count_run = 0UL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_prng_init_second_pass(int id,
                                                         unsigned long seed,
                                                         int *out_success) {
  struct greatest_prng *p = NULL;
  if (out_success == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_success = 0;
  if (id < 0 || id > 1) {
    return GREATEST_ERR_FAILURE;
  }
  p = &greatest_info.prng[id];
  if (p->count == 0UL) {
    return GREATEST_ERR_SUCCESS;
  }
  p->count_ceil = p->count;
  for (p->m = 1UL; p->m < p->count; p->m <<= 1) {
  }
  p->state = seed & 0x1fffffffUL;
  p->seed = seed;
  p->a = 4UL * p->state;
  p->a = (p->a ? p->a : 4UL) | 1UL;
  p->c = 2147483647UL;
  p->initialized = 1U;
  if (greatest_info.verbosity >= 2U) {
    if (GREATEST_FPRINTF(GREATEST_STDERR,
                         "init_second_pass: a " GREATEST_ULONG_FMT
                         ", c " GREATEST_ULONG_FMT ", state " GREATEST_ULONG_FMT
                         "\n",
                         p->a, p->c, p->state) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_success = 1;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_prng_step(int id) {
  struct greatest_prng *p = NULL;
  if (id < 0 || id > 1) {
    return GREATEST_ERR_FAILURE;
  }
  p = &greatest_info.prng[id];
  if (p->m == 0UL || p->count_ceil == 0UL) {
    return GREATEST_ERR_FAILURE;
  }
  do {
    p->state = ((p->a * p->state) + p->c) & (p->m - 1UL);
  } while (p->state >= p->count_ceil);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_init(void) {
  memset(&greatest_info, 0, sizeof(greatest_info));
  greatest_info.width = GREATEST_DEFAULT_WIDTH;
  greatest_info.repeat_count = 1U;
  GREATEST_SET_TIME(greatest_info.begin);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_print_report(void) {
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (!GREATEST_LIST_ONLY()) {
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC &&
        greatest_info.report_suite_open != 0U) {
      rc = greatest_report_on_suite_post();
      if (rc != GREATEST_ERR_SUCCESS) {
        return rc;
      }
    }
    rc = greatest_update_counts_and_reset_suite();
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    GREATEST_SET_TIME(greatest_info.end);
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {
      return greatest_report_on_finish();
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nTotal: " GREATEST_UINT_FMT " test%s",
                         greatest_info.tests_run,
                         greatest_info.tests_run == 1U ? "" : "s") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    GREATEST_CLOCK_DIFF(greatest_info.begin, greatest_info.end);
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         ", " GREATEST_UINT_FMT " assertion%s\n",
                         greatest_info.assertions,
                         greatest_info.assertions == 1U ? "" : "s") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "Pass: " GREATEST_UINT_FMT ", fail: " GREATEST_UINT_FMT
                         ", skip: " GREATEST_UINT_FMT ".\n",
                         greatest_info.passed, greatest_info.failed,
                         greatest_info.skipped) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    if ((greatest_info.flags & GREATEST_FLAG_CTEST_DART) != 0U) {
      return greatest_report_emit_ctest_summary();
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_alloc_run_info(greatest_run_info **out_info) {
  greatest_run_info *info = NULL;
  if (out_info == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_info = NULL;
  info = (greatest_run_info *)GREATEST_MALLOC(sizeof(*info));
  if (info == NULL) {
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  memset(info, 0, sizeof(*info));
  info->width = GREATEST_DEFAULT_WIDTH;
  info->repeat_count = 1U;
  *out_info = info;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_free_run_info(greatest_run_info *info) {
  if (info == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  GREATEST_FREE(info);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_defer_push(greatest_defer_cb *cb,
                                              void *udata) {
  if (cb == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (greatest_info.defer_count >= (unsigned int)GREATEST_MAX_DEFERS) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.defers[greatest_info.defer_count].cb = cb;
  greatest_info.defers[greatest_info.defer_count].udata = udata;
  greatest_info.defer_count++;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_defer_free_cb(void *ptr) {
  GREATEST_FREE(ptr);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_defer_drain(void) {
  greatest_err_t first_err = GREATEST_ERR_SUCCESS;
  greatest_err_t cb_rc = GREATEST_ERR_SUCCESS;
  while (greatest_info.defer_count > 0U) {
    greatest_defer_cb *cb = NULL;
    void *udata = NULL;
    greatest_info.defer_count--;
    cb = greatest_info.defers[greatest_info.defer_count].cb;
    udata = greatest_info.defers[greatest_info.defer_count].udata;
    greatest_info.defers[greatest_info.defer_count].cb = NULL;
    greatest_info.defers[greatest_info.defer_count].udata = NULL;
    cb_rc = cb(udata);
    if (cb_rc != GREATEST_ERR_SUCCESS && first_err == GREATEST_ERR_SUCCESS) {
      first_err = cb_rc;
    }
  }
  return first_err;
}

NO_DISCARD greatest_err_t greatest_record_expect_fail(const char *file,
                                                      unsigned int line,
                                                      const char *msg) {
  greatest_info.fail_file = file;
  greatest_info.fail_line = line;
  greatest_info.msg = msg;
  greatest_info.current_test_failures++;
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "\nEXPECT FAIL %s: %s (" GREATEST_FILE_LINE_FMT ")\n",
                       greatest_info.name_buf, msg != NULL ? msg : "",
                       file != NULL ? file : "?", line) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  if (GREATEST_ABORT_ON_FAIL()) {
    GREATEST_ABORT();
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_set_suite_setup_cb(greatest_suite_lifecycle_cb *cb, void *udata) {
  greatest_info.suite_setup = cb;
  greatest_info.suite_setup_udata = udata;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_set_suite_teardown_cb(greatest_suite_lifecycle_cb *cb, void *udata) {
  greatest_info.suite_teardown = cb;
  greatest_info.suite_teardown_udata = udata;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_trace_push(const char *file,
                                              unsigned int line,
                                              const char *label) {
  if (greatest_info.trace_depth < (unsigned int)GREATEST_MAX_TRACE_DEPTH) {
    greatest_info.trace_frames[greatest_info.trace_depth].file = file;
    greatest_info.trace_frames[greatest_info.trace_depth].label = label;
    greatest_info.trace_frames[greatest_info.trace_depth].line = line;
    greatest_info.trace_depth++;
  } else {
    greatest_info.trace_overflow++;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_trace_pop(void) {
  if (greatest_info.trace_overflow > 0U) {
    greatest_info.trace_overflow--;
    return GREATEST_ERR_SUCCESS;
  }
  if (greatest_info.trace_depth == 0U) {
    return GREATEST_ERR_BAD_STATE;
  }
  greatest_info.trace_depth--;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_trace_print(void) {
  unsigned int i = 0U;
  for (i = 0U; i < greatest_info.trace_depth; i++) {
    const greatest_trace_frame_t *fr = &greatest_info.trace_frames[i];
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\n  trace: %s (" GREATEST_FILE_LINE_FMT ")",
                         fr->label != NULL ? fr->label : "?",
                         fr->file != NULL ? fr->file : "?", fr->line) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (greatest_info.trace_overflow > 0U) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\n  trace: ... (+" GREATEST_UINT_FMT
                         " truncated frame(s))",
                         greatest_info.trace_overflow) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  greatest_info.trace_depth = 0U;
  greatest_info.trace_overflow = 0U;
  return GREATEST_ERR_SUCCESS;
}
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_08_IMPL_CORE_H */
