/**
 * @file test_greatest_cov_oom_diffs.c
 * @brief OOM fault-sweep, LIFO DEFER, EXPECT_*, float/rect/span/text diffs,
 * snapshot, and RGBA pixel heatmap coverage unit for greatest.h.
 */

/* clang-format off */
#include "test_cov_common.h"
/* clang-format on */

/**
 * @brief Sample OOM-resilient multi-step pipeline with fallback allocation
 * branch for exhaustive OOM sweep testing.
 * @param udata Pointer to int mode (0 = clean, 1 = dry-run fail, 2 = dry-run
 * leak, 3 = unexpected mid-sweep error, 4 = mid-sweep leak, 5 = runaway steps).
 * @return GREATEST_ERR_SUCCESS or percolated OOM/test error.
 */
NO_DISCARD static greatest_err_t sample_oom_pipeline_cb(void *udata) {
  int mode = udata != NULL ? *(const int *)udata : 0;
  void *a = NULL;
  void *b = NULL;
  void *fallback = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  greatest_err_t fr_rc = GREATEST_ERR_SUCCESS;

  if (mode == 1) {
    return GREATEST_ERR_FAILURE;
  }
  if (mode == 5) {
    greatest_info.oom.total_allocs =
        (unsigned long)GREATEST_OOM_MAX_SWEEP_STEPS + 1UL;
    return GREATEST_ERR_SUCCESS;
  }
  rc = TRACK_ALLOC(16U, &a);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (mode == 2) {
    /* Intentional dry-run leak */
    return GREATEST_ERR_SUCCESS;
  }
  rc = TRACK_ALLOC(32U, &b);
  if (rc != GREATEST_ERR_SUCCESS) {
    if (mode == 3) {
      fr_rc = TRACK_FREE(a);
      return fr_rc != GREATEST_ERR_SUCCESS ? fr_rc : GREATEST_ERR_BAD_STATE;
    }
    if (mode == 4) {
      /* Intentional leak of 'a' when 'b' fails */
      return rc;
    }
    /* Exercise fallback allocation branch in non-sticky mode */
    if (TRACK_ALLOC(8U, &fallback) == GREATEST_ERR_SUCCESS) {
      fr_rc = TRACK_FREE(fallback);
      if (fr_rc != GREATEST_ERR_SUCCESS) {
        return fr_rc;
      }
    }
    fr_rc = TRACK_FREE(a);
    if (fr_rc != GREATEST_ERR_SUCCESS) {
      return fr_rc;
    }
    return rc;
  }
  fr_rc = TRACK_FREE(b);
  if (fr_rc != GREATEST_ERR_SUCCESS) {
    return fr_rc;
  }
  fr_rc = TRACK_FREE(a);
  if (fr_rc != GREATEST_ERR_SUCCESS) {
    return fr_rc;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Test all branches of Phase 1 OOM allocator, vtable, leak/double-free
 * detector, budget assertions, and exhaustive OOM sweep runner.
 * @return greatest_test_res status.
 */
TEST test_phase1_oom_allocator_and_sweep(void) {
  greatest_run_info *saved = NULL;
  greatest_run_info *alt_ctx = NULL;
  greatest_allocator_t vtab;
  void *p1 = NULL;
  void *p2 = NULL;
  void *p3 = NULL;
  void *slots_fill[GREATEST_OOM_TRACK_SLOTS];
  unsigned long st_allocs = 0UL;
  unsigned long st_frees = 0UL;
  unsigned long steps_run = 0UL;
  size_t st_live = 0U;
  size_t st_peak = 0U;
  size_t idx = 0U;
  int mode = 0;
  int dummy_local = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Parameter & NULL checks */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_fail_after(1UL, -1);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_oom_fail_after(1UL, 2);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_oom_alloc(8U, "f.c", 1U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_oom_calloc(2U, 4U, "f.c", 1U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_oom_realloc(NULL, 8U, "f.c", 1U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_oom_get_allocator(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* 0-byte alloc, calloc 0, calloc overflow, normal calloc, stats */
  rc = greatest_oom_alloc(0U, "z.c", 10U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT(p1 != NULL);
  rc = greatest_oom_free(p1, "z.c", 11U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_free(NULL, "z.c", 12U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_calloc(0U, 16U, "c.c", 1U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_free(p1, "c.c", 2U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_calloc((~(size_t)0U), 2U, "c.c", 3U, &p1);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  rc = TRACK_CALLOC(4U, 8U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_get_stats(&st_allocs, &st_frees, &st_live, &st_peak);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ((size_t)32U, st_live);
  ASSERT_EQ((size_t)32U, st_peak);
  rc = greatest_oom_get_stats(NULL, NULL, NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Realloc: NULL->alloc, grow (updates peak), shrink (keeps peak), size 0,
   * injected OOM on realloc, OS malloc fail on realloc, untracked ptr */
  rc = TRACK_REALLOC(p1, 64U, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_REALLOC(p2, 16U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_REALLOC(p1, 0U, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_fail_after(greatest_info.oom.total_allocs + 1UL, 0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_REALLOC(p2, 32U, &p3);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  ASSERT(p3 == NULL);

  g_mock_oom_countdown = 1;
  rc = TRACK_REALLOC(p2, 32U, &p3);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);

  /* OS malloc fail on fresh alloc & calloc OOM propagation */
  g_mock_oom_countdown = 1;
  rc = TRACK_ALLOC(16U, &p3);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  g_mock_oom_countdown = 1;
  rc = TRACK_CALLOC(2U, 8U, &p3);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);

  rc = TRACK_FREE(p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NO_LEAKS();

  rc = greatest_oom_realloc(NULL, 12U, "r.c", 1U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Smaller alloc while peak_bytes > live_bytes */
  rc = TRACK_ALLOC(4U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Fault modes: non-sticky fail_after, sticky fail_after, fail_every,
   * max_single, budget ceiling */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_fail_after(2UL, 0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_ALLOC(8U, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_FREE(p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_fail_after(2UL, 1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_ALLOC(8U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_fail_every(2UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(8U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_set_max_single(16U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(16U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(17U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_set_budget(20U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(12U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_ALLOC(12U, &p2);
  ASSERT_EQ(GREATEST_ERR_OUT_OF_MEMORY, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Slot table exhaustion */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  for (idx = 0U; idx < (size_t)GREATEST_OOM_TRACK_SLOTS; idx++) {
    slots_fill[idx] = NULL;
    rc = TRACK_ALLOC(4U, &slots_fill[idx]);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }
  rc = TRACK_ALLOC(4U, &p1);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  for (idx = 0U; idx < (size_t)GREATEST_OOM_TRACK_SLOTS; idx++) {
    rc = TRACK_FREE(slots_fill[idx]);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }

  /* Double-free / untracked realloc & check_leaks branches (incl. NULL file and
   * fprintf I/O errors) */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_realloc(&dummy_local, 16U, "bad.c", 5U, &p1);
  ASSERT_EQ(GREATEST_ERR_DOUBLE_FREE, rc);
  rc = greatest_oom_check_leaks();
  ASSERT_EQ(GREATEST_ERR_DOUBLE_FREE, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_oom_check_leaks();
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_free(&dummy_local, NULL, 9U);
  ASSERT_EQ(GREATEST_ERR_DOUBLE_FREE, rc);
  rc = greatest_oom_check_leaks();
  ASSERT_EQ(GREATEST_ERR_DOUBLE_FREE, rc);

  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_alloc(10U, "leak.c", 42U, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_alloc(6U, NULL, 0U, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_check_leaks();
  ASSERT_EQ(GREATEST_ERR_LEAK_DETECTED, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_oom_check_leaks();
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  rc = TRACK_FREE(p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = TRACK_FREE(p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Vtable allocator with NULL udata (&greatest_info) and custom alt_ctx */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_oom_get_allocator(&vtab);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.alloc_fn(16U, vtab.udata, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.realloc_fn(p1, 24U, vtab.udata, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.free_fn(p2, vtab.udata);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.calloc_fn(2U, 8U, vtab.udata, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.free_fn(p1, vtab.udata);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_alloc_run_info(&alt_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  vtab.udata = alt_ctx;
  rc = vtab.alloc_fn(12U, vtab.udata, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.realloc_fn(p1, 20U, vtab.udata, &p2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.free_fn(p2, vtab.udata);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.calloc_fn(3U, 4U, vtab.udata, &p1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = vtab.free_fn(p1, vtab.udata);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(alt_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Budget macros: ZERO_ALLOCS, MAX_ALLOCS, MAX_PEAK_BYTES */
  rc = greatest_oom_reset();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_ZERO_ALLOCS({ dummy_local++; });
  ASSERT_MAX_ALLOCS(1UL, {
    rc = TRACK_ALLOC(16U, &p1);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  });
  ASSERT_MAX_PEAK_BYTES(32U, {
    rc = TRACK_FREE(p1);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  });

  /* Exhaustive OOM sweep runner: NULL, bounds, modes 0..5, sticky & non-sticky
   */
  rc = greatest_run_oom_sweep(NULL, NULL, 0, &steps_run);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, NULL, 0, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, NULL, -1, &steps_run);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, NULL, 2, &steps_run);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  mode = 0;
  ASSERT_OOM_SWEEP(sample_oom_pipeline_cb, &mode, 0);
  ASSERT_OOM_SWEEP(sample_oom_pipeline_cb, &mode, 1);

  mode = 1;
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, &mode, 0, &steps_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  mode = 2;
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, &mode, 0, &steps_run);
  ASSERT_EQ(GREATEST_ERR_LEAK_DETECTED, rc);
  rc = TRACK_FREE(greatest_info.oom.slots[0].ptr);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  mode = 3;
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, &mode, 1, &steps_run);
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);

  mode = 4;
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, &mode, 1, &steps_run);
  ASSERT_EQ(GREATEST_ERR_LEAK_DETECTED, rc);
  rc = TRACK_FREE(greatest_info.oom.slots[0].ptr);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  mode = 5;
  rc = greatest_run_oom_sweep(sample_oom_pipeline_cb, &mode, 0, &steps_run);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  /* Also exercise RUN_OOM_TEST macro inside simulated sub-runner */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  mode = 0;
  RUN_OOM_TEST(sample_oom_pipeline_cb, &mode, 1);

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/** @brief Sequence log capturing LIFO defer execution order. */
static int g_defer_order[8];
/** @brief Count of executed defer callbacks in current test sequence. */
static unsigned int g_defer_logged = 0U;

/**
 * @brief Sample defer callback appending its integer tag to g_defer_order.
 * @param udata Pointer to int tag (negative tag returns failure).
 * @return GREATEST_ERR_SUCCESS for non-negative tags, GREATEST_ERR_IO
 * otherwise.
 */
NO_DISCARD static greatest_err_t sample_defer_cb(void *udata) {
  int tag = udata != NULL ? *(const int *)udata : 0;
  if (g_defer_logged < 8U) {
    g_defer_order[g_defer_logged] = tag;
    g_defer_logged++;
  }
  return tag < 0 ? GREATEST_ERR_IO : GREATEST_ERR_SUCCESS;
}

/**
 * @brief Sample suite lifecycle callback incrementing counter or failing.
 * @param udata Pointer to int counter (if < 0, fails with GREATEST_ERR_IO).
 * @return GREATEST_ERR_SUCCESS or GREATEST_ERR_IO.
 */
NO_DISCARD static greatest_err_t sample_suite_lifecycle_cb(void *udata) {
  int *val = (int *)udata;
  if (val == NULL || *val < 0) {
    return GREATEST_ERR_IO;
  }
  (*val)++;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Subfunction helper failing with ASSERT to test CHECK_CALL breadcrumbs.
 * @param x Input value.
 * @return greatest_test_res status.
 */
NO_DISCARD static greatest_test_res failing_subhelper(int x) {
  ASSERT_EQ(99, x);
  PASS();
}

/**
 * @brief Inner test using DEFER, SCOPED_TRACE, CHECK_CALL, and early ASSERT
 * return.
 * @return greatest_test_res status.
 */
TEST inner_defer_and_trace_fail_test(void) {
  static int t1 = 10;
  static int t2 = 20;
  DEFER(sample_defer_cb, &t1);
  DEFER(sample_defer_cb, &t2);
  SCOPED_TRACE_BEGIN("iter_0");
  SCOPED_TRACE_END();
  CHECK_CALL(failing_subhelper(5));
  PASS();
}

/**
 * @brief Inner test exercising non-fatal EXPECT_* macros and continuing to
 * PASS().
 * @return greatest_test_res status.
 */
TEST inner_expect_continues_test(void) {
  EXPECT(1);
  EXPECT(0);
  EXPECT_FALSE(0);
  EXPECT_FALSE(1);
  EXPECT_EQ(4, 4);
  EXPECT_EQ(4, 5);
  EXPECT_NEQ(4, 5);
  EXPECT_NEQ(4, 4);
  EXPECT_GT(5, 4);
  EXPECT_GT(4, 5);
  EXPECT_GTE(5, 5);
  EXPECT_GTE(4, 5);
  EXPECT_LT(4, 5);
  EXPECT_LT(5, 4);
  EXPECT_LTE(5, 5);
  EXPECT_LTE(5, 4);
  EXPECT_EQ_FMT(7, 7, GREATEST_INT_FMT);
  EXPECT_EQ_FMT(7, 8, GREATEST_INT_FMT);
  EXPECT_IN_RANGE(1.0, 1.01, 0.05);
  EXPECT_IN_RANGE(1.0, 2.0, 0.05);
  EXPECT_STR_EQ("hi", "hi");
  EXPECT_STR_EQ("hi", "bye");
  EXPECT_STRN_EQ("abcd", "abxy", 2U);
  EXPECT_STRN_EQ("abcd", "axxy", 2U);
  EXPECT_MEM_EQ("abc", "abc", 3U);
  EXPECT_MEM_EQ("abc", "axc", 3U);
  PASS();
}

/**
 * @brief Inner test exercising SKIP_IF true and false paths.
 * @param flag_ptr Pointer to int skip flag.
 * @return greatest_test_res status.
 */
TEST inner_skip_if_test(void *flag_ptr) {
  int do_skip = flag_ptr != NULL ? *(const int *)flag_ptr : 0;
  SKIP_IF(do_skip, "capability unavailable");
  PASS();
}

/**
 * @brief Test all branches of Phase 2 LIFO DEFER, EXPECT_*, suite setup &
 * teardown, CHECK_CALL breadcrumbs, SCOPED_TRACE, and SKIP_IF.
 * @return greatest_test_res status.
 */
TEST test_phase2_defer_expect_suite_hooks_and_trace(void) {
  greatest_run_info *saved = NULL;
  int tag_a = 1;
  int tag_b = 2;
  int tag_neg1 = -1;
  int tag_neg2 = -2;
  int suite_cnt = 0;
  int suite_fail = -1;
  int skip_yes = 1;
  int skip_no = 0;
  unsigned int idx = 0U;
  volatile int aborted = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Defer push/drain: NULL cb, capacity overflow, LIFO order, multi-error
   * latching, and test_post defer_rc error percolation */
  rc = greatest_defer_push(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  for (idx = 0U; idx < (unsigned int)GREATEST_MAX_DEFERS; idx++) {
    rc = greatest_defer_push(sample_defer_cb, &tag_a);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }
  rc = greatest_defer_push(sample_defer_cb, &tag_b);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_defer_drain();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_defer_logged = 0U;
  rc = greatest_defer_push(sample_defer_cb, &tag_a);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_defer_push(sample_defer_cb, &tag_b);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_defer_push(greatest_defer_free_cb, GREATEST_MALLOC(8U));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_defer_drain();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(2U, g_defer_logged);
  ASSERT_EQ(2, g_defer_order[0]);
  ASSERT_EQ(1, g_defer_order[1]);

  rc = greatest_defer_push(sample_defer_cb, &tag_neg1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_defer_push(sample_defer_cb, &tag_neg2);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  /* Record expect fail: msg/file NULL vs non-NULL, fprintf failure, abort on
   * fail, and conversion of PASS->FAIL in test_post */
  rc = greatest_record_expect_fail("exp.c", 12U, "bad val");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_record_expect_fail(NULL, 0U, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_record_expect_fail("exp.c", 13U, "io err");
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  greatest_info.current_test_failures = 1U;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0U, greatest_info.current_test_failures);

  rc = greatest_abort_on_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  aborted = 0;
  g_intercept_abort = 1;
  if (setjmp(g_mock_abort_jmp) == 0) {
    rc = greatest_record_expect_fail("ab.c", 1U, "abort_exp");
    if (rc != GREATEST_ERR_SUCCESS) {
      aborted = -1;
    }
  } else {
    aborted = 1;
  }
  g_intercept_abort = 0;
  ASSERT_EQ(1, aborted);
  greatest_info.flags = 0U;

  /* Breadcrumb trace push/pop/print: normal, NULL file/label, overflow, pop
   * overflow, pop empty, fprintf failures, and do_fail trace print error */
  greatest_info.trace_depth = 0U;
  greatest_info.trace_overflow = 0U;
  rc = greatest_trace_pop();
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);

  for (idx = 0U; idx < (unsigned int)GREATEST_MAX_TRACE_DEPTH; idx++) {
    rc = greatest_trace_push(idx == 0U ? NULL : "tr.c", idx,
                             idx == 0U ? NULL : "lbl");
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }
  rc = greatest_trace_push("tr.c", 99U, "overflow_1");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_trace_push("tr.c", 100U, "overflow_2");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(2U, greatest_info.trace_overflow);

  rc = greatest_trace_pop();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1U, greatest_info.trace_overflow);

  /* Print failure on frame 1 and on overflow summary line */
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_trace_print();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  g_mock_fprintf_fail_countdown = (int)GREATEST_MAX_TRACE_DEPTH + 1;
  rc = greatest_trace_print();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Successful trace print with overflow > 0 */
  rc = greatest_trace_print();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0U, greatest_info.trace_depth);

  /* Pop valid frame */
  rc = greatest_trace_push("tr.c", 5U, "one");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_trace_pop();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* do_fail percolation when greatest_trace_print fails */
  rc = greatest_set_verbosity(1U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_trace_push("tr.c", 7U, "in_do_fail");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.trace_depth = 0U;
  rc = greatest_set_verbosity(0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Suite-level setup & teardown: success + failure percolation */
  SET_SUITE_SETUP(sample_suite_lifecycle_cb, &suite_cnt);
  SET_SUITE_TEARDOWN(sample_suite_lifecycle_cb, &suite_cnt);
  rc = greatest_run_suite(sample_suite_cb, "s_lifecycle_ok");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(2, suite_cnt);

  rc = greatest_set_suite_setup_cb(sample_suite_lifecycle_cb, &suite_fail);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_run_suite(sample_suite_cb, "s_setup_err");
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  rc = greatest_set_suite_setup_cb(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_suite_teardown_cb(sample_suite_lifecycle_cb, &suite_fail);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_run_suite(sample_suite_cb, "s_teardown_err");
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  rc = greatest_set_suite_teardown_cb(NULL, NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* End-to-end sub-runner execution of DEFER+CHECK_CALL, EXPECT_*, SKIP_IF */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_defer_logged = 0U;
  RUN_TEST(inner_defer_and_trace_fail_test);
  ASSERT_EQ(2U, g_defer_logged);
  ASSERT_EQ(20, g_defer_order[0]);
  ASSERT_EQ(10, g_defer_order[1]);

  RUN_TEST(inner_expect_continues_test);
  RUN_TEST1(inner_skip_if_test, &skip_yes);
  RUN_TEST1(inner_skip_if_test, &skip_no);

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
 * @brief Inner test exercising Phase 3 single-eval typed ASSERT_* and non-fatal
 * EXPECT_* pass/fail branches.
 * @return greatest_test_res status.
 */
TEST inner_phase3_macros_test(void) {
  volatile double zero_d = 0.0;
  double zero_num = 0.0;
  double nan_v = 0.0;
  double pos_inf = 0.0;
  int eval_a = 0;
  int eval_b = 0;
  int dummy_obj = 42;
  int other_obj = 99;
  greatest_rect_t r1;
  greatest_rect_t r2;
#if GREATEST_USE_DISPLAY
  unsigned char px_a[4];
  unsigned char px_b[4];
  greatest_image_view_t img_a;
  greatest_image_view_t img_b;
#endif

  zero_num = zero_d;
  nan_v = zero_num / zero_d;
  pos_inf = 1.0 / zero_d;
  r1.x = 1.0;
  r1.y = 2.0;
  r1.w = 10.0;
  r1.h = 20.0;
  r2 = r1;
  r2.w = 99.0;

#if GREATEST_USE_DISPLAY
  px_a[0] = 10U;
  px_a[1] = 20U;
  px_a[2] = 30U;
  px_a[3] = 255U;
  px_b[0] = 200U;
  px_b[1] = 20U;
  px_b[2] = 30U;
  px_b[3] = 255U;
  img_a.rgba = px_a;
  img_a.width = 1U;
  img_a.height = 1U;
  img_a.stride = 4U;
  img_b = img_a;
  img_b.rgba = px_b;
#endif

  /* Verify single-evaluation of side-effecting expressions */
  ASSERT_EQ_INT(++eval_a, ++eval_b);
  ASSERT_EQ_INT(1, eval_a);
  ASSERT_EQ_INT(1, eval_b);
  ASSERT_EQ_UINT(7U, 7U);
  ASSERT_EQ_LONG(-10L, -10L);
  ASSERT_EQ_ULONG(10UL, 10UL);
  ASSERT_EQ_I64((greatest_i64_t)-100, (greatest_i64_t)-100);
  ASSERT_EQ_U64((greatest_u64_t)100, (greatest_u64_t)100);
  ASSERT_EQ_SIZE((size_t)16U, (size_t)16U);
  ASSERT_EQ_PTR(&dummy_obj, &dummy_obj);
  ASSERT_NULL(NULL);
  ASSERT_NOT_NULL(&dummy_obj);
  ASSERT_OK(GREATEST_ERR_SUCCESS);
  ASSERT_FINITE(3.14);
  ASSERT_NAN(nan_v);
  ASSERT_RECT_IN_RANGE(r1, r1, 0.01);
  ASSERT_SPAN_EQ("abcd", 3U, "abcX", 3U);
  ASSERT_SPAN_CASE_EQ("AbCd", 4U, "aBcD", 4U);
  ASSERT_STR_SPAN_EQ("abc", "abcXYZ", 3U);
  ASSERT_STRCASE_EQ("Hello", "hELLo");
  ASSERT_STR_CONTAINS("http://example.com/api", "example.com");
  ASSERT_STR_PREFIX("Content-Type: text/css", "Content-Type:");
  ASSERT_STR_SUFFIX("style.css", ".css");
  ASSERT_TEXT_EQ("a\nb\n", "a\nb\n");
#if GREATEST_USE_DISPLAY
  ASSERT_PIXELS_NEAR(&img_a, &img_a, 0U, 0UL);
#endif

  /* Non-fatal EXPECT_* pass and fail branches */
  EXPECT_EQ_INT(1, 1);
  EXPECT_EQ_INT(1, 2);
  EXPECT_EQ_UINT(1U, 1U);
  EXPECT_EQ_UINT(1U, 2U);
  EXPECT_EQ_LONG(1L, 1L);
  EXPECT_EQ_LONG(1L, 2L);
  EXPECT_EQ_ULONG(1UL, 1UL);
  EXPECT_EQ_ULONG(1UL, 2UL);
  EXPECT_EQ_I64((greatest_i64_t)5, (greatest_i64_t)5);
  EXPECT_EQ_I64((greatest_i64_t)5, (greatest_i64_t)6);
  EXPECT_EQ_U64((greatest_u64_t)5, (greatest_u64_t)5);
  EXPECT_EQ_U64((greatest_u64_t)5, (greatest_u64_t)6);
  EXPECT_EQ_SIZE((size_t)4U, (size_t)4U);
  EXPECT_EQ_SIZE((size_t)4U, (size_t)5U);
  EXPECT_EQ_PTR(&dummy_obj, &dummy_obj);
  EXPECT_EQ_PTR(&dummy_obj, &other_obj);
  EXPECT_NULL(NULL);
  EXPECT_NULL(&dummy_obj);
  EXPECT_NOT_NULL(&dummy_obj);
  EXPECT_NOT_NULL(NULL);
  EXPECT_OK(0);
  EXPECT_OK(1);
  EXPECT_FINITE(1.5);
  EXPECT_FINITE(pos_inf);
  EXPECT_FINITE(nan_v);
  EXPECT_NAN(nan_v);
  EXPECT_NAN(1.5);
  EXPECT_NAN(pos_inf);
  EXPECT_RECT_IN_RANGE(r1, r1, 0.01);
  EXPECT_RECT_IN_RANGE(r1, r2, 0.01);
  EXPECT_SPAN_EQ("ab", 2U, "ab", 2U);
  EXPECT_SPAN_EQ("ab", 2U, "ac", 2U);
  EXPECT_SPAN_CASE_EQ("aB", 2U, "Ab", 2U);
  EXPECT_SPAN_CASE_EQ("aB", 2U, "Ac", 2U);
  EXPECT_STR_SPAN_EQ("ab", "abX", 2U);
  EXPECT_STR_SPAN_EQ(NULL, "ab", 2U);
  EXPECT_STR_SPAN_EQ("ab", "ac", 2U);
  EXPECT_STRCASE_EQ("aa", "AA");
  EXPECT_STRCASE_EQ("aa", "bb");
  EXPECT_STR_CONTAINS("abc", "b");
  EXPECT_STR_CONTAINS("abc", "z");
  EXPECT_STR_PREFIX("abc", "a");
  EXPECT_STR_PREFIX("abc", "z");
  EXPECT_STR_SUFFIX("abc", "c");
  EXPECT_STR_SUFFIX("abc", "z");
  EXPECT_TEXT_EQ("l1\nl2", "l1\nl2");
  EXPECT_TEXT_EQ("l1\nl2", "l1\nl3");
#if GREATEST_USE_DISPLAY
  EXPECT_PIXELS_NEAR(&img_a, &img_a, 0U, 0UL);
  EXPECT_PIXELS_NEAR(&img_a, &img_b, 0U, 0UL);
#endif
  PASS();
}

/**
 * @brief Exhaustively test all branches of Phase 3 comparators, snapshots,
 * CLI -u/--update-snapshots flags, text diffs, and RGBA pixel heatmaps.
 * @return greatest_test_res status.
 */
TEST test_phase3_rich_assertions_diffs_snapshots_pixels(void) {
  static const char snap_file[] = "SNAP_01.TXT";
  greatest_run_info *saved = NULL;
  volatile double zero_d = 0.0;
  double zero_num = 0.0;
  double nan_v = 0.0;
  greatest_rect_t ra;
  greatest_rect_t rb;
  unsigned char big_data[80];
  unsigned char alt_data[80];
  unsigned char img1_buf[64];
  unsigned char img2_buf[64];
  greatest_image_view_t v1;
  greatest_image_view_t v2;
  char arg0[] = "prog";
  char arg_u[] = "-u";
  char arg_long_u[] = "--update-snapshots";
  char *argv_u[3];
  int eq = 0;
  size_t k = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  zero_num = zero_d;
  nan_v = zero_num / zero_d;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* CLI -u and --update-snapshots + greatest_set_update_snapshots(0/1) */
  argv_u[0] = arg0;
  argv_u[1] = arg_u;
  argv_u[2] = NULL;
  rc = greatest_parse_options(2, argv_u);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0U, greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS);
  argv_u[1] = arg_long_u;
  rc = greatest_parse_options(2, argv_u);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* 1. Rect & float_near branches */
  ra.x = 10.0;
  ra.y = 20.0;
  ra.w = 30.0;
  ra.h = 40.0;
  rb = ra;
  rc = greatest_do_assert_rect_in_range(NULL, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_rect_in_range(&ra, NULL, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Exact match + within tolerance (< and >) */
  rb.x = 9.95;
  rb.y = 20.05;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);

  /* NaN in exp, got, tol, negative tol, and mismatch on each of x, y, w, h */
  rb = ra;
  ra.x = nan_v;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  ra.x = 10.0;
  rb.x = nan_v;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rb.x = 10.0;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, nan_v, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_rect_in_range(&ra, &rb, -0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);

  rb = ra;
  rb.x = 5.0; /* exp > got && exp - got > tol */
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rb = ra;
  rb.y = 25.0; /* exp < got && got - exp > tol */
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rb = ra;
  rb.w = 99.0;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rb = ra;
  rb.h = 99.0;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_rect_in_range(&ra, &rb, 0.1, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 2. Span & escaped printing branches */
  rc = greatest_do_assert_span_eq("a", 1U, "a", 1U, 0, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_span_eq(NULL, 0U, NULL, 0U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  rc = greatest_do_assert_span_eq(NULL, 2U, "ab", 2U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_span_eq("ab", 2U, NULL, 2U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_span_eq("ab", 2U, "abc", 3U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_span_eq("A-z", 3U, "a-Z", 3U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  /* Escape all control/special bytes: \n \r \t \\ \" \x01 \x80 printable */
  rc = greatest_do_assert_span_eq("\n\r\t\\\"\x01\x80z", 8U, "x", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);

  /* Span fprintf failure branches */
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* (null) print failure */
  rc = greatest_do_assert_span_eq(NULL, 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* opening quote failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3; /* loop char failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4; /* closing quote/len failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 5; /* Got: label failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 6; /* second escaped span failure */
  rc = greatest_do_assert_span_eq("a", 1U, NULL, 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 8; /* second span closing quote/len failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 9; /* trailing newline failure */
  rc = greatest_do_assert_span_eq("a", 1U, "b", 1U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 3. Strcase & str_rel branches */
  rc = greatest_do_assert_strcase_eq("a", "a", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_strcase_eq(NULL, NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  rc = greatest_do_assert_strcase_eq(NULL, "a", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_strcase_eq("a", NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_strcase_eq(NULL, "a", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_do_assert_str_rel("abc", "a", GREATEST_STR_REL_CONTAINS, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_str_rel("abc", "a", (greatest_str_rel_mode_t)99, &eq);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_do_assert_str_contains(NULL, "a", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_str_contains("a", NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_str_prefix("ab", "abcd", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_str_suffix("ab", "abcd", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_str_suffix("ab", "z", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 4. Multi-line text diff branches */
  rc = greatest_do_assert_text_eq("a", "a", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_text_eq(NULL, NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  rc = greatest_do_assert_text_eq(NULL, "a", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_text_eq("a", NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_text_eq(NULL, "a", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_do_assert_text_eq("l1\r\n\tl2\n", "l1\r\n\tl2\n", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  rc = greatest_do_assert_text_eq("l1\n\t\rabX\r\t\n", "l1\n\t\rabY\n", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  rc = greatest_do_assert_text_eq("short", "short_extra", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  /* Visual col > 32 cap */
  rc = greatest_do_assert_text_eq("0123456789012345678901234567890123456789_A",
                                  "0123456789012345678901234567890123456789_B",
                                  &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);

  /* Text diff fprintf failure branches */
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_text_eq("a", "b", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* exp line print fail */
  rc = greatest_do_assert_text_eq("a", "b", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3; /* + prefix fail */
  rc = greatest_do_assert_text_eq("a", "b", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4; /* got line print fail */
  rc = greatest_do_assert_text_eq("a", "b", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 5; /* caret fail */
  rc = greatest_do_assert_text_eq("a", "b", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 5. Snapshot update & verify branches (FAT16 8.3 safe filename) */
  for (k = 0U; k < sizeof(big_data); k++) {
    big_data[k] = (unsigned char)(0x30U + (k & 0x0fU));
    alt_data[k] = big_data[k];
  }
  alt_data[70] = 0xFFU;

  rc = greatest_do_snapshot(NULL, big_data, 4U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_snapshot(snap_file, big_data, 4U, 1, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_snapshot(snap_file, NULL, 4U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Missing file in verify mode + fprintf error */
  remove(snap_file);
  rc = greatest_do_snapshot("NO_SUCH.TXT", "abc", 3U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SNAPSHOT_MISMATCH, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_snapshot("NO_SUCH.TXT", "abc", 3U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  /* Update mode: fopen error, fwrite error, fclose error, 0-byte, 64-byte,
   * and 80-byte multi-chunk writes */
  rc = greatest_set_update_snapshots(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fopen_fail_countdown = 1;
  rc = greatest_do_snapshot("BAD_OPEN.TXT", "abc", 3U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  g_mock_fwrite_fail_countdown = 1;
  rc = greatest_do_snapshot(snap_file, big_data, sizeof(big_data), 0, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  g_mock_fclose_fail_countdown = 1;
  rc = greatest_do_snapshot(snap_file, big_data, 8U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  /* 0-byte snapshot write & verify */
  rc = greatest_do_snapshot(snap_file, NULL, 0U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_snapshot(snap_file, NULL, 0U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);

  /* Exact 64-byte boundary write & verify (hits got_n == 64 then got_n == 0) */
  rc = greatest_set_update_snapshots(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_snapshot(snap_file, big_data, 64U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_snapshot(snap_file, big_data, 64U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  /* File (64B) longer than expected (10B) */
  rc = greatest_do_snapshot(snap_file, big_data, 10U, 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SNAPSHOT_MISMATCH, rc);
  /* File (64B) shorter than expected (80B) */
  rc = greatest_do_snapshot(snap_file, big_data, 80U, 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SNAPSHOT_MISMATCH, rc);

  /* 80-byte multi-chunk write & verify + byte mismatch + I/O error branches */
  rc = greatest_set_update_snapshots(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_snapshot(snap_file, big_data, sizeof(big_data), 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_snapshot(snap_file, big_data, sizeof(big_data), 0, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);

  rc = greatest_do_snapshot(snap_file, alt_data, sizeof(alt_data), 1, &eq);
  ASSERT_EQ(GREATEST_ERR_SNAPSHOT_MISMATCH, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_snapshot(snap_file, alt_data, sizeof(alt_data), 0, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  g_mock_fread_fail = 1;
  rc = greatest_do_snapshot(snap_file, big_data, sizeof(big_data), 0, &eq);
  g_mock_fread_fail = 0;
  g_mock_ferror_flag = 0;
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  g_mock_fclose_fail_countdown = 1;
  rc = greatest_do_snapshot(snap_file, big_data, sizeof(big_data), 0, &eq);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  /* Macro snapshot test (both ASSERT and EXPECT pass/fail) */
  rc = greatest_set_update_snapshots(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_SNAPSHOT_TEXT(snap_file, "golden css tree\n");
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_SNAPSHOT_TEXT(snap_file, "golden css tree\n");
  EXPECT_SNAPSHOT_TEXT(snap_file, "golden css tree\n");
  EXPECT_SNAPSHOT_TEXT(snap_file, "wrong css\n");
  EXPECT_SNAPSHOT_TEXT(snap_file, NULL);

  rc = greatest_set_update_snapshots(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_SNAPSHOT_BIN(snap_file, big_data, 12U);
  rc = greatest_set_update_snapshots(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_SNAPSHOT_BIN(snap_file, big_data, 12U);
  EXPECT_SNAPSHOT_BIN(snap_file, big_data, 12U);
  EXPECT_SNAPSHOT_BIN(snap_file, big_data, 5U);
  greatest_info.current_test_failures = 0U;
  remove(snap_file);

  /* 6. RGBA pixel tolerance & 16x8 ASCII heatmap branches */
  memset(img1_buf, 100, sizeof(img1_buf));
  memset(img2_buf, 100, sizeof(img2_buf));
  v1.rgba = img1_buf;
  v1.width = 4U;
  v1.height = 4U;
  v1.stride = 16U;
  v2 = v1;
  v2.rgba = img2_buf;

  rc = greatest_do_assert_pixels_near(NULL, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_pixels_near(&v1, NULL, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Dimension mismatch (width, height, and fprintf failure) */
  v2.width = 3U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  v2 = v1;
  v2.height = 2U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Zero-dimension views */
  v2 = v1;
  v1.width = 0U;
  v2.width = 0U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  v1.width = 4U;
  v2.width = 4U;
  v1.height = 0U;
  v2.height = 0U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);
  v1.height = 4U;
  v2.height = 4U;

  /* NULL rgba and invalid stride */
  v1.rgba = NULL;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  v1.rgba = img1_buf;
  v2.rgba = NULL;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  v2.rgba = img2_buf;

  v1.stride = 12U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  v1.stride = 16U;
  v2.stride = 12U;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 0U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  v2.stride = 16U;

  /* Tolerated bad pixels (both ea > ga and ea < ga, plus multiple bad pixels
   * mapping into the same 16x8 cell when width=32, height=1) */
  img2_buf[1 * 16 + 2 * 4 + 0] = 200U; /* (2,1) delta 100, ea < ga */
  img2_buf[2 * 16 + 1 * 4 + 1] = 20U;  /* (1,2) delta 80, ea > ga: min_x<2! */
  img2_buf[3 * 16 + 3 * 4 + 2] = 250U; /* (3,3) delta 150 */
  rc = greatest_do_assert_pixels_near(&v1, &v2, 10U, 3UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(1, eq);

  /* Same cell overwrite vs non-overwrite (16 pixels wide in 32x1 view: x=0
   * and x=1 both map to hx=0, hy=0) */
  v1.width = 16U;
  v1.height = 1U;
  v1.stride = 64U;
  v2 = v1;
  v2.rgba = img2_buf;
  memset(img2_buf, 100, sizeof(img2_buf));
  v1.width = 8U;
  v1.height = 2U;
  v1.stride = 32U;
  v2 = v1;
  v2.rgba = img2_buf;
  img2_buf[0] = 220U;      /* (0,0) delta 120 */
  img2_buf[4] = 150U;      /* (1,0) delta 50 */
  img2_buf[32 + 4] = 130U; /* (1,1) delta 30 */
  /* Also test 16-px wide 1-row buffer? Wait: 16*4=64 bytes fits img1_buf[64]!
   * Let's use width=32? No, 16x1 has 1px/cell; if width=16 isn't >16, use a
   * small stride=0? Stride must be >= width*4! With 32x1 we need 128B. Let's
   * test heatmap + fprintf failures on 8x2 first, and 32x1 with big_data! */
  rc = greatest_do_assert_pixels_near(&v1, &v2, 5U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 5U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 5U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 17x1 image (68 bytes <= sizeof(big_data)=80!) so x=0 and x=1 both map to
   * hx = (0*16)/17 = 0 and (1*16)/17 = 0, exercising heat[cell_idx] > and <= */
  memset(big_data, 50, sizeof(big_data));
  memset(alt_data, 50, sizeof(alt_data));
  alt_data[0] = 200U; /* x=0 -> hx=0, delta=150 (updates heat[0] from 0->150) */
  alt_data[4] = 100U; /* x=1 -> hx=0, delta=50 (50 > 150 is FALSE!) */
  v1.rgba = big_data;
  v1.width = 17U;
  v1.height = 1U;
  v1.stride = 68U;
  v2 = v1;
  v2.rgba = alt_data;
  rc = greatest_do_assert_pixels_near(&v1, &v2, 10U, 0UL, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0, eq);

  /* Run inner macro exercise test */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  RUN_TEST(inner_phase3_macros_test);

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/** @brief OOM, lifecycle hooks, and rich assertion/diff coverage suite. */
SUITE(coverage_oom_diffs_suite) {
  RUN_TEST(test_phase1_oom_allocator_and_sweep);
  RUN_TEST(test_phase2_defer_expect_suite_hooks_and_trace);
  RUN_TEST(test_phase3_rich_assertions_diffs_snapshots_pixels);
}

/**
 * @brief Entry point for OOM, lifecycle, and rich-diff coverage test binary.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 when all OOM and diff coverage tests pass.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(coverage_oom_diffs_suite);
  GREATEST_MAIN_END();
}
