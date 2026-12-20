/**
 * @file test_greatest_cov_mocks_reporters.c
 * @brief Parametric tables, virtual clock, chunked fault stream, call-order
 * spy, 13 structured reporters, CDash Dart, wall-clock, and locking coverage.
 */

/* clang-format off */
#include "test_cov_common.h"
/* clang-format on */

/** @brief Row struct for strict-C89 parametric table testing. */
typedef struct phase4_table_row {
  /** @brief Case suffix name. */
  const char *case_name;
  /** @brief Input operand A. */
  int a;
  /** @brief Input operand B. */
  int b;
  /** @brief Expected sum A + B. */
  int sum;
} phase4_table_row_t;

/**
 * @brief Parametric test callback invoked via RUN_TABLE / RUN_TEST_WITH_SUFFIX.
 * @param row_ptr Pointer to const phase4_table_row_t.
 * @return greatest_test_res status.
 */
TEST inner_phase4_table_case(const phase4_table_row_t *row_ptr) {
  ASSERT_NOT_NULL(row_ptr);
  ASSERT_EQ_INT(row_ptr->sum, row_ptr->a + row_ptr->b);
  PASS();
}

/**
 * @brief Inner test exercising ASSERT_SPY_* and non-fatal EXPECT_SPY_* macros.
 * @return greatest_test_res status.
 */
TEST inner_phase4_spy_macros_test(void) {
  greatest_spy_t spy;
  const char *exp_ok[2];
  const char *exp_bad[2];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  exp_ok[0] = "open";
  exp_ok[1] = "close";
  exp_bad[0] = "open";
  exp_bad[1] = "crash";
  rc = greatest_spy_init(&spy);
  ASSERT_OK(rc);
  rc = greatest_spy_record(&spy, "open");
  ASSERT_OK(rc);
  rc = greatest_spy_record(&spy, "close");
  ASSERT_OK(rc);
  ASSERT_SPY_SEQ(&spy, exp_ok, 2U);
  ASSERT_SPY_CSV(&spy, "open,close");
  EXPECT_SPY_SEQ(&spy, exp_ok, 2U);
  EXPECT_SPY_SEQ(&spy, exp_bad, 2U);
  EXPECT_SPY_CSV(&spy, "open,close");
  EXPECT_SPY_CSV(&spy, "open,crash");
  PASS();
}

/**
 * @brief Exhaustively test all branches of Phase 4 parametric tables, virtual
 * clock, chunked/fault-injecting stream, and call-sequence spy ring.
 * @return greatest_test_res status.
 */
TEST test_phase4_tables_vclock_stream_and_spy(void) {
  static const phase4_table_row_t cases[2] = {{"zero_plus_one", 0, 1, 1},
                                              {"two_plus_three", 2, 3, 5}};
  greatest_run_info *saved = NULL;
  greatest_vclock_t c1;
  greatest_vclock_t c2;
  greatest_mock_stream_t st;
  greatest_spy_t spy;
  unsigned char rx_src[6];
  unsigned char rx_dst[6];
  unsigned char tx_dst[5];
  const char *seq2[2];
  unsigned long now_ms = 0UL;
  size_t n_io = 0U;
  size_t idx = 0U;
  int cmp_v = 0;
  int eq = 0;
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

  /* 1. Virtual clock branches */
  rc = greatest_vclock_init(NULL, 0UL, 0UL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_init(&c1, 0UL, 1000000000UL);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_vclock_init(&c1, 1UL, 600000000UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_vclock_advance_ms(NULL, 10UL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_advance_us(NULL, 10UL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Corrupted nsec state guard in advance and now_ms */
  c1.nsec = 1000000000UL;
  rc = greatest_vclock_advance_ms(&c1, 1UL);
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);
  rc = greatest_vclock_now_ms(&c1, &now_ms);
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);

  /* Normal sub-second and carry-across-second advances */
  rc = greatest_vclock_init(&c1, 1UL, 600000000UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_advance_ms(&c1, 100UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_advance_ms(&c1, 500UL); /* carries 1.7s + 0.5s -> 2.2s */
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_advance_us(&c1, 900000UL); /* 2.2s + 0.9s -> 3.1s */
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_now_ms(NULL, &now_ms);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_now_ms(&c1, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_now_ms(&c1, &now_ms);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_ULONG(3100UL, now_ms);

  /* Overflow guards in advance_ms and now_ms */
  c1.sec = ~0UL;
  c1.nsec = 0UL;
  rc = greatest_vclock_advance_ms(&c1, 1000UL);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_vclock_now_ms(&c1, &now_ms);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  /* Comparisons: NULL guards + all 5 ordering outcomes */
  rc = greatest_vclock_init(&c1, 5UL, 100UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_init(&c2, 6UL, 50UL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_vclock_cmp(NULL, &c2, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_cmp(&c1, NULL, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_cmp(&c1, &c2, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_vclock_cmp(&c1, &c2, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(-1, cmp_v);
  rc = greatest_vclock_cmp(&c2, &c1, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(1, cmp_v);
  c2.sec = 5UL;
  rc = greatest_vclock_cmp(&c1, &c2, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(1, cmp_v);
  rc = greatest_vclock_cmp(&c2, &c1, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(-1, cmp_v);
  c2.nsec = 100UL;
  rc = greatest_vclock_cmp(&c1, &c2, &cmp_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, cmp_v);

  /* 2. Chunked & fault-injecting mock stream branches */
  memcpy(rx_src, "ABCDEF", 6U);
  memset(rx_dst, 0, sizeof(rx_dst));
  memset(tx_dst, 0, sizeof(tx_dst));

  rc = greatest_mock_stream_init(NULL, rx_src, 6U, tx_dst, 5U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_init(&st, NULL, 1U, tx_dst, 5U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_init(&st, rx_src, 6U, NULL, 1U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_init(&st, NULL, 0U, NULL, 0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_mock_stream_init(&st, rx_src, 6U, tx_dst, 5U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_mock_stream_set_chunking(NULL, 2U, 2U);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_set_chunking(&st, 2U, 2U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_mock_stream_inject_fault(NULL, 1UL, GREATEST_ERR_IO);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_inject_fault(&st, 1UL, GREATEST_ERR_SUCCESS);
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);
  rc = greatest_mock_stream_inject_fault(&st, 0UL, GREATEST_ERR_SUCCESS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_mock_stream_inject_fault(&st, 2UL, GREATEST_ERR_IO);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Read validation, chunking, fault trigger, and EOF */
  rc = greatest_mock_stream_read(NULL, rx_dst, 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_read(&st, rx_dst, 1U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_read(&st, NULL, 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* op 1: req 5 capped to max_read_chunk 2 */
  rc = greatest_mock_stream_read(&st, rx_dst, 5U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(2U, n_io);
  /* op 2: hits fault_at_op == 2 */
  rc = greatest_mock_stream_read(&st, rx_dst, 2U, &n_io);
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  /* op 3: req 1 <= max_read_chunk 2 */
  rc = greatest_mock_stream_read(&st, &rx_dst[2], 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(1U, n_io);
  /* disable chunking, read remaining 3 bytes when requesting 6 */
  rc = greatest_mock_stream_set_chunking(&st, 0U, 2U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_mock_stream_remaining(NULL, &n_io);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_remaining(&st, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_remaining(&st, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(3U, n_io);
  rc = greatest_mock_stream_read(&st, &rx_dst[3], 6U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(3U, n_io);
  ASSERT_MEM_EQ("ABCDEF", rx_dst, 6U);
  /* EOF read returns 0 */
  rc = greatest_mock_stream_remaining(&st, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(0U, n_io);
  rc = greatest_mock_stream_read(&st, NULL, 0U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(0U, n_io);

  /* Write validation, fault trigger, chunking, partial cap, and full bounds */
  rc = greatest_mock_stream_write(NULL, "a", 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_write(&st, "a", 1U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_mock_stream_write(&st, NULL, 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  rc = greatest_mock_stream_inject_fault(&st, st.op_count + 2UL,
                                         GREATEST_ERR_IO);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_mock_stream_write(&st, NULL, 0U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(0U, n_io);
  rc = greatest_mock_stream_write(&st, "xy", 2U, &n_io);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  /* req 4 capped to max_write_chunk 2, then req 1 <= 2, then unchunked req 5
   * capped to remaining avail 2, then full -> BOUNDS */
  rc = greatest_mock_stream_write(&st, "1234", 4U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(2U, n_io);
  rc = greatest_mock_stream_write(&st, "3", 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(1U, n_io);
  rc = greatest_mock_stream_set_chunking(&st, 0U, 0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_mock_stream_write(&st, "45678", 5U, &n_io);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_SIZE(2U, n_io);
  ASSERT_MEM_EQ("12345", tx_dst, 5U);
  rc = greatest_mock_stream_write(&st, "9", 1U, &n_io);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  /* 3. Call-sequence spy ring branches */
  rc = greatest_spy_init(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_clear(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_init(&spy);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_spy_record(NULL, "ev");
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_record(&spy, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  /* Empty spy matches NULL/0 and "" CSV */
  rc = greatest_spy_check_seq(NULL, NULL, 0U, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_seq(&spy, NULL, 0U, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_seq(&spy, NULL, 1U, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_seq(&spy, NULL, 0U, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(1, eq);

  rc = greatest_spy_check_csv(NULL, "", &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_csv(&spy, NULL, &eq);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_csv(&spy, "", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_spy_check_csv(&spy, "", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(1, eq);

  /* Overflow spy ring + dropped mismatch in check_seq and check_csv */
  for (idx = 0U; idx < (size_t)GREATEST_SPY_MAX_EVENTS; idx++) {
    rc = greatest_spy_record(&spy, "step");
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }
  rc = greatest_spy_record(&spy, "overflow");
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  ASSERT_EQ_SIZE(1U, spy.dropped);
  rc = greatest_spy_check_seq(&spy, NULL, 0U, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  rc = greatest_spy_check_csv(&spy, "step", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);

  /* Clear and test 2-event sequence mismatches + fprintf failure branches */
  rc = greatest_spy_clear(&spy);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_spy_record(&spy, "BEGIN");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_spy_record(&spy, "COMMIT");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  seq2[0] = "BEGIN";
  seq2[1] = NULL; /* NULL item in expected array */
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  seq2[1] = "ROLLBACK";
  rc = greatest_spy_check_seq(&spy, seq2, 1U, &eq); /* count mismatch */
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4;
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 5;
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 7;
  rc = greatest_spy_check_seq(&spy, seq2, 2U, &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* CSV mismatch shapes: empty CSV on non-empty spy, extra CSV token, token
   * length diff, token content diff, fewer CSV tokens, and fprintf failures */
  rc = greatest_spy_check_csv(&spy, "", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  rc = greatest_spy_check_csv(&spy, "BEGIN,COMMIT,EXTRA", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  rc = greatest_spy_check_csv(&spy, "BEGIN,SHORT", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  rc = greatest_spy_check_csv(&spy, "BEGIN,COMMIZ", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  rc = greatest_spy_check_csv(&spy, "BEGIN", &eq);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(0, eq);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_spy_check_csv(&spy, "BEGIN", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_spy_check_csv(&spy, "BEGIN", &eq);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* 4. Run parametric C89 RUN_TABLE and spy assertion macros */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  RUN_TABLE(cases, 2U, case_name, inner_phase4_table_case);
  ASSERT_EQ(2U, greatest_info.suite.passed);
  RUN_TEST(inner_phase4_spy_macros_test);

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
 * @brief Dummy fast statement helper for wall-time budget tests.
 * @param val_ptr Pointer to int counter to increment.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD static greatest_err_t phase5_fast_work(int *val_ptr) {
  if (val_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  (*val_ptr)++;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Inner test exercising ASSERT_COMPLETED_WITHIN_MS and
 * EXPECT_COMPLETED_WITHIN_MS branches.
 * @return greatest_test_res status.
 */
TEST inner_phase5_wall_budget_test(void) {
  int work_cnt = 0;
  greatest_err_t w_rc = GREATEST_ERR_SUCCESS;
  ASSERT_COMPLETED_WITHIN_MS(1000000UL, {
    w_rc = phase5_fast_work(&work_cnt);
    ASSERT_OK(w_rc);
  });
  EXPECT_COMPLETED_WITHIN_MS(1000000UL, {
    w_rc = phase5_fast_work(&work_cnt);
    ASSERT_OK(w_rc);
  });
  /* Advance mock clock sharply inside STMT so elapsed ms exceeds 0ms budget */
  EXPECT_COMPLETED_WITHIN_MS(
      0UL, { g_mock_clock_ticks += (clock_t)(CLOCKS_PER_SEC * 2); });
  /* Simulate clock rollback (t1 < t0 -> clamped to 0ms <= budget) */
  EXPECT_COMPLETED_WITHIN_MS(10UL, {
    if (g_mock_clock_ticks > (clock_t)100) {
      g_mock_clock_ticks -= (clock_t)50;
    }
  });
#if !defined(_WIN32)
  /* Start and end clock() failure branches on non-Win32 mock_clock targets */
  g_mock_clock_fail_countdown = 1;
  EXPECT_COMPLETED_WITHIN_MS(100UL, { work_cnt++; });
  g_mock_clock_fail_countdown = 2;
  EXPECT_COMPLETED_WITHIN_MS(100UL, { work_cnt++; });
#endif
  PASS();
}

/**
 * @brief Run a single parse_options invocation expecting mock_exit().
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param out_code Output pointer receiving captured exit code.
 * @return GREATEST_ERR_SUCCESS if mock_exit intercepted, or
 * GREATEST_ERR_FAILURE if parse_options returned normally.
 */
NO_DISCARD static greatest_err_t run_parse_expecting_exit(int argc, char **argv,
                                                          int *out_code) {
  volatile int exited = 0;
  greatest_err_t p_rc = GREATEST_ERR_SUCCESS;
  if (out_code == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_code = -999;
  g_intercept_exit = 1;
  if (setjmp(g_mock_exit_jmp) == 0) {
    p_rc = greatest_parse_options(argc, argv);
    if (p_rc != GREATEST_ERR_SUCCESS) {
      g_intercept_exit = 0;
      return p_rc;
    }
  } else {
    exited = 1;
  }
  g_intercept_exit = 0;
  if (!exited) {
    return GREATEST_ERR_FAILURE;
  }
  *out_code = g_last_exit_code;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Minimal passing inner test used for CLI seed override verification.
 * @return greatest_test_res status.
 */
TEST inner_phase5_noop_test(void) { PASS(); }

/**
 * @brief Exhaustively test all branches of Phase 5 TAP/JUnit/JSON/Color
 * reporters, -S/-R CLI flags, wall-clock timer, context swap, and spinlock.
 * @return greatest_test_res status.
 */
TEST test_phase5_reporters_cli_walltime_and_locking(void) {
  static const char junit_path[] = "JUNIT01.XML";
  static const char json_path[] = "REP_01.JSN";
  greatest_run_info *saved = NULL;
  greatest_run_info *alt_ctx = NULL;
  greatest_run_info *prev_ctx = NULL;
  greatest_run_info *root_ctx = NULL;
  char a_prog[] = "app";
  char a_S[] = "-S";
  char a_R[] = "-R";
  char a_empty[] = "";
  char a_lt0[] = "/";
  char a_gt9[] = "12x";
  char a_ovf[] = "999999999999999999999999999";
  char a_zero[] = "0";
  char a_huge_r[] = "70000";
  char a_seed[] = "4242";
  char a_rep[] = "3";
  char a_color[] = "--color";
  char a_tap[] = "--tap";
  char a_junit[] = "--junit";
  char a_json[] = "--json";
  char a_junit_f[] = "--junit-file";
  char a_json_f[] = "--json-file";
  char a_junit_p[] = "JUNIT01.XML";
  char a_json_p[] = "REP_01.JSN";
  char a_bad_p[] = "BAD_OPEN.XML";
  char *av[4];
  unsigned long seed_out = 0UL;
  unsigned long wall_ms = 0UL;
  unsigned int rep_out = 0U;
  int exit_code = 0;
  int should_run = 0;
  int step_n = 0;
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

  /* 1. Color mode + shuffled [seed: N] failure printing in classic mode */
  rc = greatest_set_color(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_pass();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_skip();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.prng[0].random_order = 1U;
  greatest_info.prng[0].seed = 77UL;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_set_verbosity(1U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_pass();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_do_skip();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.prng[0].random_order = 0U;
  greatest_info.prng[1].random_order = 1U;
  greatest_info.prng[1].seed = 88UL;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  /* fprintf failure on [seed: N] line (2nd fprintf in verbose do_fail) */
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_do_fail();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  greatest_info.prng[0].random_order = 0U;
  greatest_info.prng[1].random_order = 0U;
  rc = greatest_set_color(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_verbosity(0U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* 2. Seed, repeat, and new CLI options (-S, -R, --color, --tap, --junit,
   * --json, --junit-file, --json-file) */
  rc = greatest_get_seed(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_get_seed(&seed_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_ULONG(0UL, seed_out);

  rc = greatest_get_repeat(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_set_repeat(0U);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  av[0] = a_prog;
  av[1] = a_S;
  av[2] = NULL;
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(EXIT_FAILURE, exit_code);

  av[1] = a_R;
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT(EXIT_FAILURE, exit_code);

  /* Invalid -S values: NULL, empty, <'0', >'9', overflow, usage fprintf err */
  av[1] = a_S;
  av[2] = NULL;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_empty;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_lt0;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_gt9;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_ovf;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Invalid -R values: non-digit, 0, >65535, usage fprintf err */
  av[1] = a_R;
  av[2] = a_gt9;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_zero;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = a_huge_r;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* Valid -S, -R, --color, --tap, --junit, --json */
  av[1] = a_S;
  av[2] = a_seed;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_get_seed(&seed_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_ULONG(4242UL, seed_out);

  /* Verify SHUFFLE_TESTS uses cli_seed when has_cli_seed == 1U */
  SHUFFLE_TESTS(1UL, { RUN_TEST(inner_phase5_noop_test); });

  av[1] = a_R;
  av[2] = a_rep;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_get_repeat(&rep_out);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_UINT(3U, rep_out);

  av[1] = a_color;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[1] = a_tap;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[1] = a_junit;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[1] = a_json;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* --junit-file and --json-file missing argument, bad path, and valid path */
  av[1] = a_junit_f;
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  av[1] = a_json_f;
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  av[1] = a_junit_f;
  av[2] = a_bad_p;
  g_mock_fopen_fail_countdown = 1;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  av[1] = a_junit_f;
  av[2] = a_junit_p;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[1] = a_json_f;
  av[2] = a_json_p;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove(junit_path);
  remove(json_path);

  /* 3. Output format & report file API validation branches */
  rc = greatest_set_output_format(((greatest_output_fmt_t)(-1)));
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_set_output_format((greatest_output_fmt_t)99);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_open_report_file(NULL, GREATEST_OUTPUT_TAP);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_open_report_file(json_path, (greatest_output_fmt_t)99);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  rc = greatest_open_report_file(json_path, GREATEST_OUTPUT_JSON);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fclose_fail_countdown = 1;
  rc = greatest_open_report_file(json_path, GREATEST_OUTPUT_JSON);
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  remove(json_path);

  /* 4. Streaming TAP v13 reporter: full pass/skip/fail + fprintf/fflush errs */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_output_format(GREATEST_OUTPUT_TAP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(GREATEST_STDOUT);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1; /* header fail */
  rc = greatest_suite_pre("tap_s", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* # Suite fail */
  rc = greatest_suite_pre("tap_s", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.report_header_emitted = 0U;
  rc = greatest_suite_pre("tap_s", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* TAP pass, skip (NULL and non-NULL msg), fail (NULL and non-NULL msg/file)
   */
  rc = greatest_buffer_test_name("t_ok");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.msg = "no_gpu";
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.msg = NULL;
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.msg = "boom";
  greatest_info.fail_file = "tap.c";
  greatest_info.fail_line = 9U;
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.msg = NULL;
  greatest_info.fail_file = NULL;
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* TAP test_result header & line fprintf failure */
  greatest_info.report_header_emitted = 0U;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.report_header_emitted = 0U;
  g_mock_fprintf_fail_countdown = 1; /* finish header fail */
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* 1..N fail */
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fflush_fail_countdown = 1; /* finish fflush fail */
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* 5. Streaming JUnit XML reporter: standalone + suite, XML escapes, and every
   * fprintf/fclose failure branch */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_output_format(GREATEST_OUTPUT_JUNIT);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Standalone test (no suite_pre -> auto-opens <testsuite name="default">) */
  rc = greatest_buffer_test_name("t_nosuite");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 2; /* auto-open <testsuite> fail */
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Entering a named suite while previous <testsuite> is open */
  g_mock_fprintf_fail_countdown = 1; /* closing prior </testsuite> fail */
  rc = greatest_suite_pre("s&<>\"'\x01\x80z", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* <testsuite name=" fail */
  rc = greatest_suite_pre("s&<>\"'\x01\x80z", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 3; /* xml_str escape fail */
  rc = greatest_suite_pre("s&<>\"'\x01\x80z", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 11; /* ">\n fail after 8-char suite name */
  rc = greatest_suite_pre("s&<>\"'\x01\x80z", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_suite_pre("s&<>\"'\x01\x80z", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* JUnit PASS, SKIP, FAIL + step-by-step fprintf failure sweep */
  rc = greatest_buffer_test_name("c");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.current_suite_name = "s";
  for (step_n = 1; step_n <= 5; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_PASS);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.msg = "m";
  for (step_n = 5; step_n <= 7; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.msg = "e";
  greatest_info.fail_file = "f";
  greatest_info.fail_line = 3U;
  for (step_n = 5; step_n <= 9; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* JUnit finish while suite is still open: fail on </testsuite> and
   * </testsuites> */
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.report_suite_open = 1U;
  g_mock_fprintf_fail_countdown = 2;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* JUnit suite_post fail, close success, and already-closed no-op */
  greatest_info.report_suite_open = 1U;
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Owned JUnit file close failure & clean file generation */
  rc = greatest_open_report_file(junit_path, GREATEST_OUTPUT_JUNIT);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fclose_fail_countdown = 1;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  rc = greatest_open_report_file(junit_path, GREATEST_OUTPUT_JUNIT);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove(junit_path);

  /* 6. Streaming JSON reporter: escapes, pass/skip/fail, and fprintf sweep */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_output_format(GREATEST_OUTPUT_JSON);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_suite_pre("js", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_buffer_test_name("t\"\\\n\r\t\x01z");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_test_post(GREATEST_TEST_RES_PASS);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_buffer_test_name("c");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.current_suite_name = "s";
  for (step_n = 1; step_n <= 6; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_PASS);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  greatest_info.msg = "m";
  for (step_n = 6; step_n <= 8; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  greatest_info.msg = "e";
  greatest_info.fail_file = "f";
  for (step_n = 6; step_n <= 11; step_n++) {
    g_mock_fprintf_fail_countdown = step_n;
    rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  }
  rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_report_suite();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* 7. Wall-clock timer, context swapping, and spinlock branches */
  rc = greatest_wall_time_ms(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
#if !defined(_WIN32)
  g_mock_clock_fail_countdown = 1;
  rc = greatest_wall_time_ms(&wall_ms);
  ASSERT_EQ(GREATEST_ERR_IO, rc);
#endif
  rc = greatest_wall_time_ms(&wall_ms);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  RUN_TEST(inner_phase5_wall_budget_test);

  /* Context swapping */
  rc = greatest_alloc_run_info(&alt_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_swap_run_info(NULL, &prev_ctx);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_swap_run_info(alt_ctx, NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  greatest_info.passed = 11U;
  rc = greatest_swap_run_info(alt_ctx, &root_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_UINT(0U, greatest_info.passed);
  greatest_info.passed = 77U;
  /* Self-swap &greatest_info exercises both != &greatest_info false branches */
  rc = greatest_swap_run_info(&greatest_info, &prev_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_PTR(alt_ctx, prev_ctx);
  rc = greatest_swap_run_info(alt_ctx, &prev_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_swap_run_info(root_ctx, &prev_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_UINT(11U, greatest_info.passed);
  ASSERT_EQ_UINT(77U, alt_ctx->passed);
  rc = greatest_free_run_info(alt_ctx);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Spinlock acquire/release/deadlock/double-release */
  rc = greatest_lock_release();
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);
  rc = greatest_lock_acquire();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_lock_acquire();
  ASSERT_EQ(GREATEST_ERR_BAD_STATE, rc);
  rc = greatest_lock_release();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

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
 * @brief Exhaustively test all 9 new portable C/C++ reporters (TAP v14,
 * SonarQube XML, Subunit v1, DejaGnu, TeamCity, GitHub Actions, CTRF JSON,
 * GoogleTest JSON, SARIF v2.1.0 JSON) and CTest `<DartMeasurement>` APIs.
 * @return greatest_test_res status.
 */
TEST test_phase6_extended_reporters_and_dart(void) {
  static const char rep_tmp_path[] = "REP_02.OUT";
  static const char special_payload[] = "a'|\n\r[]%:,&<>\"\t\\\x01\x80z";
  static const char *const flag_only_opts[11] = {
      "--ctest-dart", "--tap14",    "--sonarqube", "--subunit",
      "--dejagnu",    "--teamcity", "--github",    "--ctrf",
      "--gtest-json", "--sarif",    "--tap"};
  static const char *const file_opts[7] = {
      "--tap14-file", "--sonarqube-file",  "--subunit-file", "--dejagnu-file",
      "--ctrf-file",  "--gtest-json-file", "--sarif-file"};
  greatest_run_info *saved = NULL;
  char a_prog[] = "app";
  char opt_buf[32];
  char path_buf[] = "REP_02.OUT";
  char *av[4];
  size_t k = 0U;
  int fmt_i = 0;
  int should_run = 0;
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

  /* 1. CLI option parsing for all new format flags & *-file flags */
  av[0] = a_prog;
  av[2] = NULL;
  for (k = 0U; k < 11U; k++) {
    size_t slen = strlen(flag_only_opts[k]) + 1U;
    rc = GREATEST_MEMCPY(opt_buf, sizeof(opt_buf), flag_only_opts[k], slen);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    av[1] = opt_buf;
    rc = greatest_parse_options(2, av);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }
  av[2] = path_buf;
  av[3] = NULL;
  for (k = 0U; k < 7U; k++) {
    size_t slen = strlen(file_opts[k]) + 1U;
    rc = GREATEST_MEMCPY(opt_buf, sizeof(opt_buf), file_opts[k], slen);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    av[1] = opt_buf;
    rc = greatest_parse_options(3, av);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_set_report_stream(NULL);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    remove(rep_tmp_path);
  }

  /* 2. CTest / CDash <DartMeasurement> APIs and classic --ctest-dart summary */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_emit_dart_int(NULL, (greatest_i64_t)1);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_emit_dart_float(NULL, 1.5);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_emit_dart_text(NULL, "ok");
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);
  rc = greatest_emit_dart_text("m", NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_emit_dart_int("k", (greatest_i64_t)5);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4;
  rc = greatest_emit_dart_int("k", (greatest_i64_t)5);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_emit_dart_int("k&v", (greatest_i64_t)5);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_emit_dart_float("k", 2.5);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 4;
  rc = greatest_emit_dart_float("k", 2.5);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_emit_dart_float("k", 2.5);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_emit_dart_text("k", "v");
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_emit_dart_text("k<1>", "v&2");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_set_ctest_dart(1);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  /* Classic print_report has 4 fprintfs before ctest_summary (Total, clock,
   * assertions, Pass/fail/skip); test fail on each of the 3 Dart metrics */
  g_mock_fprintf_fail_countdown = 5;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  /* 4 classic + 14 ("Assertions" = 10 chars + 4 raw/value fprintfs) + 1 = 19 */
  g_mock_fprintf_fail_countdown = 19;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  /* 4 + 14 + 18 ("OomTotalAllocs" = 14 chars + 4) + 1 = 37 */
  g_mock_fprintf_fail_countdown = 37;
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = greatest_print_report();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_ctest_dart(0);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* 3. Sweep all 12 structured formats through standalone + multi-suite +
   * PASS / SKIP / FAIL (with special escape bytes & fail_line 0 vs >0) +
   * fprintf error injection */
  for (fmt_i = (int)GREATEST_OUTPUT_TAP; fmt_i <= (int)GREATEST_OUTPUT_SARIF;
       fmt_i++) {
    greatest_output_fmt_t fmt = (greatest_output_fmt_t)fmt_i;
    rc = greatest_init();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_set_output_format(fmt);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    /* Standalone no-suite PASS (auto-opens "default" suite on suite-scoped
     * formats) */
    rc = greatest_buffer_test_name("t_pre_suite");
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_test_post(GREATEST_TEST_RES_PASS);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    /* Suite transition closes "default" and opens suite with special chars */
    rc = greatest_suite_pre(special_payload, &should_run);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    ASSERT_EQ_INT(1, should_run);

    /* PASS, SKIP (1st finding in SARIF), FAIL (line=0 and line=42) */
    rc = greatest_buffer_test_name(special_payload);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_test_post(GREATEST_TEST_RES_PASS);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    greatest_info.msg = special_payload;
    rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    greatest_info.fail_file = special_payload;
    greatest_info.fail_line = 0U;
    rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    greatest_info.fail_line = 42U;
    rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    rc = greatest_report_suite();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_print_report();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

    /* Targeted fprintf failure branches per format on suite_pre, test_result,
     * suite_post, and finish */
    rc = greatest_init();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_set_output_format(fmt);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    if (fmt != GREATEST_OUTPUT_SUBUNIT) {
      g_mock_fprintf_fail_countdown = 1;
      rc = greatest_suite_pre("s_err", &should_run);
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
      if (fmt == GREATEST_OUTPUT_TAP14 || fmt == GREATEST_OUTPUT_DEJAGNU ||
          fmt == GREATEST_OUTPUT_SONARQUBE ||
          fmt == GREATEST_OUTPUT_GTEST_JSON) {
        greatest_info.report_header_emitted = 1U;
        g_mock_fprintf_fail_countdown = 1;
        rc = greatest_suite_pre("s_err", &should_run);
        ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
      }
    }

    /* Escaper fprintf failures (TeamCity '|', GitHub '%') and test_result
     * failures */
    rc = greatest_init();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_set_output_format(fmt);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    greatest_info.report_header_emitted = 1U;
    greatest_info.report_suite_open = 1U;
    greatest_info.current_suite_name = "s";
    rc = greatest_buffer_test_name("t");
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    greatest_info.msg = "m";
    greatest_info.fail_file = "f";
    if (fmt != GREATEST_OUTPUT_SARIF) {
      g_mock_fprintf_fail_countdown = 1;
      rc = greatest_test_post(GREATEST_TEST_RES_PASS);
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    }
    g_mock_fprintf_fail_countdown = 1;
    rc = greatest_test_post(GREATEST_TEST_RES_SKIP);
    ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    if (fmt != GREATEST_OUTPUT_TAP && fmt != GREATEST_OUTPUT_SUBUNIT &&
        fmt != GREATEST_OUTPUT_DEJAGNU) {
      g_mock_fprintf_fail_countdown = 2;
      rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    } else {
      g_mock_fprintf_fail_countdown = 1;
      rc = greatest_test_post(GREATEST_TEST_RES_FAIL);
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    }

    /* Suite post & finish fprintf failures */
    if (fmt == GREATEST_OUTPUT_SONARQUBE || fmt == GREATEST_OUTPUT_TEAMCITY ||
        fmt == GREATEST_OUTPUT_GITHUB || fmt == GREATEST_OUTPUT_GTEST_JSON) {
      greatest_info.report_suite_open = 1U;
      greatest_info.current_suite_name = "s";
      g_mock_fprintf_fail_countdown = 1;
      rc = greatest_report_suite();
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    }
    greatest_info.report_suite_open = 0U;
    greatest_info.running_test = 0U;
    if (fmt != GREATEST_OUTPUT_SUBUNIT && fmt != GREATEST_OUTPUT_TEAMCITY) {
      greatest_info.report_header_emitted = 1U;
      g_mock_fprintf_fail_countdown = 1;
      rc = greatest_print_report();
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
    }

    /* Standalone no-suite test closed directly by greatest_print_report() +
     * print_report suite_post error percolation */
    if (fmt == GREATEST_OUTPUT_GTEST_JSON || fmt == GREATEST_OUTPUT_TEAMCITY) {
      rc = greatest_init();
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_set_output_format(fmt);
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_buffer_test_name("t_auto");
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      g_mock_fprintf_fail_countdown = (fmt == GREATEST_OUTPUT_TEAMCITY) ? 1 : 2;
      rc = greatest_test_post(GREATEST_TEST_RES_PASS);
      ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
      rc = greatest_init();
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_set_output_format(fmt);
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_buffer_test_name("t_auto");
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_test_post(GREATEST_TEST_RES_PASS);
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
      rc = greatest_print_report();
      ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    }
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

/** @brief Inner suite used to verify --gtest_list_tests suite listing output.
 */
SUITE(inner_gtest_list_suite) { RUN_TEST(inner_phase5_noop_test); }

/**
 * @brief Exhaustively test all branches of greatest_apply_env,
 * greatest_set_gtest_filter, and --gtest_* IDE adapter CLI flags.
 * @return greatest_test_res status.
 */
TEST test_phase7_env_vars_and_gtest_ide_protocol(void) {
  static const char *const env_fmt_names[17] = {
      "CLASSIC",   "TAP",     "tap13",      "TAP14",      "junit", "XML",
      "sonarqube", "SUBUNIT", "dejagnu",    "TEAMCITY",   "clion", "GITHUB",
      "json",      "CTRF",    "gtest-json", "gtest_json", "SARIF"};
  static const char *const noop_gflags[5] = {
      "--gtest_also_run_disabled_tests", "--gtest_shuffle",
      "--gtest_print_time=1", "--gtest_catch_exceptions=0", "--gtest_brief=1"};
  greatest_run_info *saved = NULL;
  char long_pat[GREATEST_FILTER_BUF_SIZE + 8];
  char a_prog[] = "app";
  char opt1[64];
  char opt2[32];
  char *av[4];
  unsigned long seed_v = 0UL;
  unsigned int rep_v = 0U;
  size_t k = 0U;
  int exit_code = 0;
  int should_run = 0;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  rc = greatest_alloc_run_info(&saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(saved, sizeof(*saved), &greatest_info,
                       sizeof(greatest_info));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = begin_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  mock_env_clear();

  /* 1. greatest_set_gtest_filter: NULL, oversized, empty, '*', colon, negative
   * (with/without dot & empty star), positive Suite.Test, default.Test,
   * wildcard Suite.*, *.Test*, plain exact, and '**' */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_gtest_filter(NULL);
  ASSERT_EQ(GREATEST_ERR_NULL_ARG, rc);

  memset(long_pat, 'x', sizeof(long_pat) - 1U);
  long_pat[sizeof(long_pat) - 1U] = '\0';
  rc = greatest_set_gtest_filter(long_pat);
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  rc = greatest_set_gtest_filter("");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.suite_filter);
  ASSERT_NULL(greatest_info.test_filter);

  rc = greatest_set_gtest_filter("*:ignored_second");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.suite_filter);

  rc = greatest_set_gtest_filter("-*slow_case*");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("slow_case", greatest_info.test_exclude);

  rc = greatest_set_gtest_filter("-my_suite.flaky_case");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("flaky_case", greatest_info.test_exclude);

  rc = greatest_set_gtest_filter("-*");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.test_exclude);

  rc = greatest_set_gtest_filter("math_suite.test_add");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("math_suite", greatest_info.suite_filter);
  ASSERT_STR_EQ("test_add", greatest_info.test_filter);
  ASSERT_EQ_UINT(1U, (unsigned int)greatest_info.exact_name_match);

  rc = greatest_set_gtest_filter("default.standalone_t");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.suite_filter);
  ASSERT_STR_EQ("standalone_t", greatest_info.test_filter);
  ASSERT_EQ_UINT(1U, (unsigned int)greatest_info.exact_name_match);

  rc = greatest_set_gtest_filter("math_suite.*");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("math_suite", greatest_info.suite_filter);
  ASSERT_NULL(greatest_info.test_filter);
  ASSERT_EQ_UINT(0U, (unsigned int)greatest_info.exact_name_match);

  rc = greatest_set_gtest_filter("*.sub_case*");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.suite_filter);
  ASSERT_STR_EQ("sub_case", greatest_info.test_filter);
  ASSERT_EQ_UINT(0U, (unsigned int)greatest_info.exact_name_match);

  rc = greatest_set_gtest_filter("plain_exact");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_STR_EQ("plain_exact", greatest_info.test_filter);
  ASSERT_EQ_UINT(1U, (unsigned int)greatest_info.exact_name_match);

  rc = greatest_set_gtest_filter("**");
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NULL(greatest_info.test_filter);
  ASSERT_EQ_UINT(0U, (unsigned int)greatest_info.exact_name_match);

  /* 2. greatest_apply_env: all 17 format names, auto detection, GTEST_OUTPUT,
   * TeamCity auto-detect, color/NO_COLOR, filter, seed, repeat, snapshots,
   * CTest Dart */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT((int)GREATEST_OUTPUT_CLASSIC, (int)greatest_info.output_fmt);

  for (k = 0U; k < 17U; k++) {
    mock_env_clear();
    mock_env_set("GREATEST_OUTPUT", env_fmt_names[k]);
    rc = greatest_init();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_apply_env();
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }

  /* Invalid GREATEST_OUTPUT */
  mock_env_clear();
  mock_env_set("GREATEST_OUTPUT", "unknown_fmt");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  /* GREATEST_OUTPUT=auto: TeamCity, GitHub Actions=true, GitHub=false */
  mock_env_clear();
  mock_env_set("GREATEST_OUTPUT", "AUTO");
  mock_env_set("TEAMCITY_VERSION", "2026.1");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT((int)GREATEST_OUTPUT_TEAMCITY, (int)greatest_info.output_fmt);

  mock_env_clear();
  mock_env_set("GREATEST_OUTPUT", "auto");
  mock_env_set("GITHUB_ACTIONS", "true");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT((int)GREATEST_OUTPUT_GITHUB, (int)greatest_info.output_fmt);

  mock_env_clear();
  mock_env_set("GREATEST_OUTPUT", "auto");
  mock_env_set("GITHUB_ACTIONS", "false");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT((int)GREATEST_OUTPUT_CLASSIC, (int)greatest_info.output_fmt);

  /* GREATEST_OUTPUT + GREATEST_OUTPUT_FILE (classic vs structured + I/O err) */
  mock_env_clear();
  mock_env_set("GREATEST_OUTPUT", "classic");
  mock_env_set("GREATEST_OUTPUT_FILE", "ENV_01.XML");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  mock_env_set("GREATEST_OUTPUT", "junit");
  g_mock_fopen_fail_countdown = 1;
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_IO, rc);

  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("ENV_01.XML");

  /* GTEST_OUTPUT env var: xml, xml:, xml:path, xmlbad, json, json:, json:path,
   * jsonbad, and invalid prefix */
  mock_env_clear();
  mock_env_set("GTEST_OUTPUT", "xml");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("TEST_DTL.XML");

  mock_env_set("GTEST_OUTPUT", "xml:");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("TEST_DTL.XML");

  mock_env_set("GTEST_OUTPUT", "xml:GT_01.XML");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("GT_01.XML");

  mock_env_set("GTEST_OUTPUT", "xmlbad");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  mock_env_set("GTEST_OUTPUT", "json");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("TEST_DTL.JSN");

  mock_env_set("GTEST_OUTPUT", "json:");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("TEST_DTL.JSN");

  mock_env_set("GTEST_OUTPUT", "json:GT_01.JSN");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_set_report_stream(NULL);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  remove("GT_01.JSN");

  mock_env_set("GTEST_OUTPUT", "jsonbad");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  mock_env_set("GTEST_OUTPUT", "csv:out");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);

  /* CLion TEAMCITY_PROCESS_FLOW_ID auto-detection when output vars unset */
  mock_env_clear();
  mock_env_set("TEAMCITY_PROCESS_FLOW_ID", "12345");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_INT((int)GREATEST_OUTPUT_TEAMCITY, (int)greatest_info.output_fmt);

  /* NO_COLOR, GREATEST_COLOR, GTEST_COLOR, CLICOLOR_FORCE, filter, seed,
   * repeat, snapshots, and CTest Dart env vars */
  mock_env_clear();
  mock_env_set("GREATEST_COLOR", "YES");
  mock_env_set("GTEST_FILTER", "s.t");
  mock_env_set("GTEST_RANDOM_SEED", "555");
  mock_env_set("GTEST_REPEAT", "4");
  mock_env_set("GREATEST_UPDATE_SNAPSHOTS", "1");
  mock_env_set("GREATEST_CTEST_DART", "true");
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_COLOR);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_CTEST_DART);
  rc = greatest_get_seed(&seed_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_ULONG(555UL, seed_v);
  rc = greatest_get_repeat(&rep_v);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ_UINT(4U, rep_v);

  mock_env_clear();
  mock_env_set("NO_COLOR", "1");
  mock_env_set("DART_TEST_FROM_DART", "1");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_EQ(0U, greatest_info.flags & GREATEST_FLAG_COLOR);

  mock_env_clear();
  mock_env_set("CLICOLOR_FORCE", "auto");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  mock_env_clear();
  mock_env_set("GREATEST_SEED", "bad_seed");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  mock_env_clear();
  mock_env_set("GREATEST_REPEAT", "bad_rep");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  mock_env_set("GREATEST_REPEAT", "0");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  mock_env_set("GREATEST_REPEAT", "70000");
  rc = greatest_apply_env();
  ASSERT_EQ(GREATEST_ERR_BOUNDS, rc);
  mock_env_clear();

  /* 3. --gtest_* CLI adapter flags & --gtest_list_tests execution */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[0] = a_prog;
  av[1] = opt1;
  av[2] = NULL;

  for (k = 0U; k < 5U; k++) {
    size_t slen = strlen(noop_gflags[k]) + 1U;
    rc = GREATEST_MEMCPY(opt1, sizeof(opt1), noop_gflags[k], slen);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
    rc = greatest_parse_options(2, av);
    ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  }

  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_break_on_failure", 25U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  ASSERT_NEQ(0U, greatest_info.flags & GREATEST_FLAG_ABORT_ON_FAIL);

  /* --gtest_list_tests: standalone ("default.\n") + suite ("suite.\n") +
   * fprintf error paths + gtest_list=1 when LIST_ONLY is 0 */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  greatest_info.flags =
      (unsigned char)(greatest_info.flags | GREATEST_FLAG_GTEST_LIST);
  rc = greatest_suite_pre("norm_s", &should_run);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_suite_post();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_list_tests", 19U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  g_mock_fprintf_fail_countdown = 1; /* "default.\n" fail */
  rc = greatest_test_pre("solo_1", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  g_mock_fprintf_fail_countdown = 2; /* "  solo_1\n" fail */
  greatest_info.current_suite_name = NULL;
  rc = greatest_test_pre("solo_1", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  greatest_info.current_suite_name = NULL;
  RUN_TEST(inner_phase5_noop_test);
  RUN_TEST(inner_phase5_noop_test);

  g_mock_fprintf_fail_countdown = 1; /* "%s.\n" fail in suite_pre */
  rc = greatest_suite_pre("fail_list_s", &should_run);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  RUN_SUITE(inner_gtest_list_suite);

  /* --gtest_filter, --gtest_output, --gtest_color, --gtest_repeat,
   * --gtest_random_seed, and unknown --gtest_bogus */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_filter=s.t", 19U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_filter", 15U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt2, sizeof(opt2), "s2.t2", 6U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = opt2;
  av[3] = NULL;
  rc = greatest_parse_options(3, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  av[2] = NULL;
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  av[2] = long_pat;
  rc = run_parse_expecting_exit(3, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* --gtest_output */
  av[2] = NULL;
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_output=xml:GT_02.XML", 29U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fopen_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_IO, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_close_report_file();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  OPEN_REPORT_FILE("GT_02.XML", GREATEST_OUTPUT_JUNIT);
  CLOSE_REPORT_FILE();
  remove("GT_02.XML");

  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_output", 15U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_output=bad", 19U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* --gtest_color */
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_color=yes", 18U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_color=auto", 19U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_color", 14U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);

  /* --gtest_repeat */
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_repeat=2", 17U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_repeat", 15U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_repeat=bad", 19U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_repeat=0", 17U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_repeat=70000", 21U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* --gtest_random_seed & unknown --gtest_bogus */
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_random_seed=99", 23U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_random_seed", 20U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  g_mock_fprintf_fail_countdown = 1;
  rc = greatest_parse_options(2, av);
  ASSERT_EQ(GREATEST_ERR_FAILURE, rc);
  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_random_seed=bad", 24U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  rc = GREATEST_MEMCPY(opt1, sizeof(opt1), "--gtest_filter_bogus", 21U);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = run_parse_expecting_exit(2, av, &exit_code);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);

  /* Exercise 1-line ergonomic runner & mock macros */
  rc = greatest_init();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  SET_SUITE_FILTER("sf");
  SET_TEST_FILTER("tf");
  SET_TEST_EXCLUDE("ex");
  SET_GTEST_FILTER("S.T:-Bad");
  SET_EXACT_NAME_MATCH();
  STOP_AT_FIRST_FAIL();
  ENABLE_ABORT_ON_FAIL();
  SET_LIST_ONLY();
  SET_VERBOSITY(1U);
  ASSERT_EQ_UINT(1U, GET_VERBOSITY());
  SET_FLAG(GREATEST_FLAG_COLOR);
  SET_UPDATE_SNAPSHOTS(0);
  SET_OUTPUT_FORMAT(GREATEST_OUTPUT_CLASSIC);
  APPLY_ENV();
  OOM_RESET();
  OOM_FAIL_AFTER(0UL, 0);
  OOM_FAIL_EVERY(0UL);
  OOM_SET_MAX_SINGLE(0U);
  OOM_SET_BUDGET(0U);
  EMIT_DART_INT("MInt", 1L);
  EMIT_DART_FLOAT("MFlt", 2.5);
  EMIT_DART_TEXT("MTxt", "ok");

  rc = end_capture();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = GREATEST_MEMCPY(&greatest_info, sizeof(greatest_info), saved,
                       sizeof(*saved));
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  rc = greatest_free_run_info(saved);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/** @brief Mocks, 13 structured reporters, and concurrency coverage suite. */
SUITE(coverage_mocks_reporters_suite) {
  RUN_TEST(test_phase4_tables_vclock_stream_and_spy);
  RUN_TEST(test_phase5_reporters_cli_walltime_and_locking);
  RUN_TEST(test_phase6_extended_reporters_and_dart);
  RUN_TEST(test_phase7_env_vars_and_gtest_ide_protocol);
}

/**
 * @brief Entry point for mocks, 13 structured reporters, and locking coverage
 * test binary.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 when all mocks and reporter coverage tests pass.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(coverage_mocks_reporters_suite);
  GREATEST_MAIN_END();
}
