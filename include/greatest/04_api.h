/**
 * @file 04_api.h
 * @brief Public function declarations for greatest.h.
 */

#ifndef GREATEST_INTERNAL_04_API_H
/** @brief Internal include guard for 04_api.h. */
#define GREATEST_INTERNAL_04_API_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/**********************
 * Exported functions *
 **********************/

/**
 * @brief Bounds-checked memory copy wrapper using Safe CRT on MSVC.
 * @param dest Destination buffer pointer.
 * @param dest_sz Destination buffer capacity in bytes.
 * @param src Source buffer pointer.
 * @param count Number of bytes to copy.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if dest or src
 * is NULL, or GREATEST_ERR_FAILURE if count exceeds dest_sz.
 */
NO_DISCARD greatest_err_t greatest_memcpy(void *dest, size_t dest_sz,
                                          const void *src, size_t count);

/**
 * @brief Record failure location and message, optionally aborting when
 * GREATEST_FLAG_ABORT_ON_FAIL is active.
 * @param file Source filename where the failure occurred.
 * @param line Source line number where the failure occurred.
 * @param msg Optional custom failure message (may be NULL).
 * @return GREATEST_TEST_RES_FAIL unless GREATEST_ABORT() terminates execution.
 */
NO_DISCARD greatest_test_res greatest_record_fail(const char *file,
                                                  unsigned int line,
                                                  const char *msg);

/**
 * @brief Mark a test function symbol as intentionally ignored without casts.
 * @param tag Reserved tag parameter (must be 0).
 * @return GREATEST_ERR_SUCCESS when tag is 0, GREATEST_ERR_FAILURE otherwise.
 */
NO_DISCARD greatest_err_t greatest_ignore_test_fn(int tag, ...);

/**
 * @brief Check whether a filter string matches a suite or test name.
 * @param name Candidate suite or test name.
 * @param filter Optional substring or exact-match filter (may be NULL).
 * @param res_if_none Default match value returned when filter is NULL or empty.
 * @param out_match Output flag set to 1 on match, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if name or
 * out_match is NULL, or GREATEST_ERR_FAILURE if exact_name_match state is
 * invalid.
 */
NO_DISCARD greatest_err_t greatest_name_match(const char *name,
                                              const char *filter,
                                              int res_if_none, int *out_match);

/**
 * @brief Format test name and optional suffix into greatest_info.name_buf.
 * @param name Base test name string.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if name is
 * NULL.
 */
NO_DISCARD greatest_err_t greatest_buffer_test_name(const char *name);

/**
 * @brief Internal pre-test hook that checks filters, shuffling, and runs setup.
 * @param name Name of the test being considered.
 * @param out_should_run Output flag set to 1 if test should run, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on invalid args or
 * output/setup failure.
 */
NO_DISCARD greatest_err_t greatest_test_pre(const char *name,
                                            int *out_should_run);

/**
 * @brief Record a passing test result into the active suite counters.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_do_pass(void);

/**
 * @brief Record a failing test result into the active suite counters.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_do_fail(void);

/**
 * @brief Record a skipped test result into the active suite counters.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_do_skip(void);

/**
 * @brief Internal post-test hook that runs teardown and records test result.
 * @param res Result code from the test (pass, fail, or skip).
 * @return GREATEST_ERR_SUCCESS on success, or percolated teardown/output error.
 */
NO_DISCARD greatest_err_t greatest_test_post(int res);

/**
 * @brief Print summary statistics for the most recently executed suite.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_report_suite(void);

/**
 * @brief Accumulate suite totals into global counters and clear suite state.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE if invoked
 * while a test is actively running.
 */
NO_DISCARD greatest_err_t greatest_update_counts_and_reset_suite(void);

/**
 * @brief Internal pre-suite hook checking suite filters and shuffling state.
 * @param suite_name Display name of the suite.
 * @param out_should_run Output flag set to 1 if suite should run, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on invalid args.
 */
NO_DISCARD greatest_err_t greatest_suite_pre(const char *suite_name,
                                             int *out_should_run);

/**
 * @brief Internal post-suite hook recording end time and reporting suite stats.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_suite_post(void);

/**
 * @brief Execute a registered test suite callback if matched by active filters.
 * @param suite_cb Suite function pointer.
 * @param suite_name Name of the suite.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL, or
 * percolated error from suite hooks/callback.
 */
NO_DISCARD greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,
                                             const char *suite_name);

/**
 * @brief Internal helper for GREATEST_ASSERT_EQUAL_Tm.
 * @param expd Pointer to expected value.
 * @param got Pointer to actual value.
 * @param type_info Type comparison and print callbacks.
 * @param udata Arbitrary user closure data.
 * @param out_eq Output flag set to non-zero if equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or percolated callback/output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_equal_t(
    const void *expd, const void *got, greatest_type_info *type_info,
    void *udata, int *out_eq);

/**
 * @brief Print CLI usage help banner to GREATEST_STDOUT.
 * @param name Program executable name (argv[0]).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * failure.
 */
NO_DISCARD greatest_err_t greatest_usage(const char *name);

/**
 * @brief Parse command-line flags for the standalone greatest test runner.
 * @param argc Argument count from main().
 * @param argv Argument vector from main().
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if argv is
 * NULL, or GREATEST_ERR_FAILURE on invalid arguments/output error.
 */
NO_DISCARD greatest_err_t greatest_parse_options(int argc, char **argv);

/**
 * @brief Initialize first pass (counting pass) of PRNG shuffler.
 * @param id PRNG index (0 for suites, 1 for tests).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE if id is out
 * of bounds.
 */
NO_DISCARD greatest_err_t greatest_prng_init_first_pass(int id);

/**
 * @brief Initialize second pass (execution pass) of PRNG shuffler.
 * @param id PRNG index (0 for suites, 1 for tests).
 * @param seed Seed value for the linear congruential generator.
 * @param out_success Output flag set to 1 if initialized, 0 if count is 0.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_success
 * is NULL, or GREATEST_ERR_FAILURE if id is out of bounds or logging fails.
 */
NO_DISCARD greatest_err_t greatest_prng_init_second_pass(int id,
                                                         unsigned long seed,
                                                         int *out_success);

/**
 * @brief Step the PRNG to the next valid index.
 * @param id PRNG index (0 for suites, 1 for tests).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE if id is out
 * of bounds or PRNG modulus is uninitialized.
 */
NO_DISCARD greatest_err_t greatest_prng_step(int id);

/**
 * @brief Register a setup callback to run before each test in the suite.
 * @param cb Setup callback function pointer (may be NULL to clear).
 * @param udata User data pointer passed to callback.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_setup_cb(greatest_setup_cb *cb,
                                                void *udata);

/**
 * @brief Register a teardown callback to run after each test in the suite.
 * @param cb Teardown callback function pointer (may be NULL to clear).
 * @param udata User data pointer passed to callback.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_teardown_cb(greatest_teardown_cb *cb,
                                                   void *udata);

/**
 * @brief Initialize greatest global runner state.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_init(void);

/**
 * @brief Print summary report of passes, failures, skips, and assertions.
 * @return GREATEST_ERR_SUCCESS on success, or percolated state/output error.
 */
NO_DISCARD greatest_err_t greatest_print_report(void);

/**
 * @brief Check whether all executed tests passed (0 failures).
 * @param out_passed Output flag set to 1 if no failures occurred, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_passed is NULL.
 */
NO_DISCARD greatest_err_t greatest_all_passed(int *out_passed);

/**
 * @brief Set substring filter for suite names.
 * @param filter Suite name filter string (may be NULL to clear).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_suite_filter(const char *filter);

/**
 * @brief Set substring filter for test names.
 * @param filter Test name filter string (may be NULL to clear).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_test_filter(const char *filter);

/**
 * @brief Set substring exclusion filter for test names.
 * @param filter Test name exclusion string (may be NULL to clear).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_test_exclude(const char *filter);

/**
 * @brief Require exact name matches for suite and test filters.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_exact_name_match(void);

/**
 * @brief Stop running further tests after the first failure.
 * @return GREATEST_ERR_SUCCESS on success, or percolated flag error.
 */
NO_DISCARD greatest_err_t greatest_stop_at_first_fail(void);

/**
 * @brief Call abort() immediately when a test fails.
 * @return GREATEST_ERR_SUCCESS on success, or percolated flag error.
 */
NO_DISCARD greatest_err_t greatest_abort_on_fail(void);

/**
 * @brief List matching tests without executing them.
 * @return GREATEST_ERR_SUCCESS on success, or percolated flag error.
 */
NO_DISCARD greatest_err_t greatest_list_only(void);

/**
 * @brief Copy overall pass, fail, skip, and assertion counts into report.
 * @param report Pointer to report structure to populate.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if report
 * is NULL.
 */
NO_DISCARD greatest_err_t greatest_get_report(struct greatest_report_t *report);

/**
 * @brief Retrieve the current verbosity level.
 * @param out_verbosity Output pointer receiving the verbosity level.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_verbosity is NULL.
 */
NO_DISCARD greatest_err_t greatest_get_verbosity(unsigned int *out_verbosity);

/**
 * @brief Set the runner verbosity level.
 * @param verbosity Verbosity level (0..255; 0 for concise dots, >0 verbose).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE if verbosity
 * exceeds 255.
 */
NO_DISCARD greatest_err_t greatest_set_verbosity(unsigned int verbosity);

/**
 * @brief Enable a behavioral flag in greatest_info.
 * @param flag Non-zero valid greatest_flag_t bitmask (within 0x7F).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on invalid
 * flag bits.
 */
NO_DISCARD greatest_err_t greatest_set_flag(greatest_flag_t flag);

/**
 * @brief Set a suffix to append to the next executed test's name.
 * @param suffix Null-terminated suffix string (may be NULL to clear).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_test_suffix(const char *suffix);

/**
 * @brief Dynamically allocate and zero-initialize an isolated greatest_run_info
 * state structure (useful for saving/restoring runner context off-stack).
 * @param out_info Output pointer receiving the allocated greatest_run_info.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_info is
 * NULL, or GREATEST_ERR_OUT_OF_MEMORY if allocation fails.
 */
NO_DISCARD greatest_err_t greatest_alloc_run_info(greatest_run_info **out_info);

/**
 * @brief Free a greatest_run_info instance allocated by
 * greatest_alloc_run_info().
 * @param info Pointer to greatest_run_info to release.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if info is
 * NULL.
 */
NO_DISCARD greatest_err_t greatest_free_run_info(greatest_run_info *info);

/**
 * @brief Reset OOM fault injection rules and clear all tracked heap statistics.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_oom_reset(void);

/**
 * @brief Arm OOM fault injection to fail on the call_index-th allocation.
 * @param call_index 1-based allocation index to fail (0 disables countdown).
 * @param sticky 1 to fail all subsequent allocations too, 0 for single-shot.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_BOUNDS if sticky is
 * not 0 or 1.
 */
NO_DISCARD greatest_err_t greatest_oom_fail_after(unsigned long call_index,
                                                  int sticky);

/**
 * @brief Arm periodic OOM fault injection failing every period-th allocation.
 * @param period Failure cadence (0 disables periodic failure).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_oom_fail_every(unsigned long period);

/**
 * @brief Reject any single allocation larger than max_bytes.
 * @param max_bytes Maximum allowed single request in bytes (0 = unlimited).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_oom_set_max_single(size_t max_bytes);

/**
 * @brief Set simulated total live heap ceiling in bytes.
 * @param max_live_bytes Maximum allowed live bytes (0 = unlimited).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_oom_set_budget(size_t max_live_bytes);

/**
 * @brief Allocate tracked heap memory subject to deterministic OOM injection.
 * @param size Number of bytes to allocate.
 * @param file Source filename of caller.
 * @param line Source line number of caller.
 * @param out_ptr Output pointer receiving allocated block.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_ptr is
 * NULL, GREATEST_ERR_BOUNDS if tracking table is full, or
 * GREATEST_ERR_OUT_OF_MEMORY on injected/OS OOM.
 */
NO_DISCARD greatest_err_t greatest_oom_alloc(size_t size, const char *file,
                                             unsigned int line, void **out_ptr);

/**
 * @brief Allocate zero-initialized tracked array memory with overflow guard.
 * @param nmemb Number of elements.
 * @param size Byte size of each element.
 * @param file Source filename of caller.
 * @param line Source line number of caller.
 * @param out_ptr Output pointer receiving zero-initialized block.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_ptr is
 * NULL, GREATEST_ERR_BOUNDS on size_t overflow or full slot table, or
 * GREATEST_ERR_OUT_OF_MEMORY on OOM.
 */
NO_DISCARD greatest_err_t greatest_oom_calloc(size_t nmemb, size_t size,
                                              const char *file,
                                              unsigned int line,
                                              void **out_ptr);

/**
 * @brief Resize tracked heap block, preserving original block intact on OOM.
 * @param ptr Existing tracked pointer (or NULL to allocate fresh block).
 * @param size New byte capacity requested.
 * @param file Source filename of caller.
 * @param line Source line number of caller.
 * @param out_ptr Output pointer receiving new block pointer.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_ptr is
 * NULL, GREATEST_ERR_DOUBLE_FREE if ptr is untracked, or
 * GREATEST_ERR_OUT_OF_MEMORY on OOM.
 */
NO_DISCARD greatest_err_t greatest_oom_realloc(void *ptr, size_t size,
                                               const char *file,
                                               unsigned int line,
                                               void **out_ptr);

/**
 * @brief Release a tracked heap block and detect double/untracked frees.
 * @param ptr Pointer previously allocated via greatest_oom_* (NULL is no-op).
 * @param file Source filename of caller.
 * @param line Source line number of caller.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE if ptr
 * was already freed or not tracked.
 */
NO_DISCARD greatest_err_t greatest_oom_free(void *ptr, const char *file,
                                            unsigned int line);

/**
 * @brief Populate an enum-percolating greatest_allocator_t vtable bound to the
 * OOM tracker.
 * @param out_alloc Output vtable structure to populate.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_alloc is NULL.
 */
NO_DISCARD greatest_err_t
greatest_oom_get_allocator(greatest_allocator_t *out_alloc);

/**
 * @brief Query current OOM allocation counters and live/peak byte usage.
 * @param out_allocs Optional output pointer receiving total allocation calls.
 * @param out_frees Optional output pointer receiving total valid free calls.
 * @param out_live_bytes Optional output pointer receiving current live bytes.
 * @param out_peak_bytes Optional output pointer receiving peak live bytes.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_oom_get_stats(unsigned long *out_allocs,
                                                 unsigned long *out_frees,
                                                 size_t *out_live_bytes,
                                                 size_t *out_peak_bytes);

/**
 * @brief Verify zero leaked allocations and zero double-frees, reporting sites.
 * @return GREATEST_ERR_SUCCESS if clean, GREATEST_ERR_DOUBLE_FREE if invalid
 * frees occurred, GREATEST_ERR_LEAK_DETECTED if live blocks remain, or
 * GREATEST_ERR_IO on diagnostic print failure.
 */
NO_DISCARD greatest_err_t greatest_oom_check_leaks(void);

/**
 * @brief Exhaustively test an operation across all 1..N allocation failure
 * points and verify zero leaks/double-frees on every unwind path.
 * @param cb Operation under test returning GREATEST_ERR_SUCCESS or
 * GREATEST_ERR_OUT_OF_MEMORY.
 * @param udata User closure passed to cb.
 * @param sticky 1 for sticky OOM after failure point, 0 for single-shot OOM.
 * @param out_steps_run Output pointer receiving number of fault steps executed.
 * @return GREATEST_ERR_SUCCESS if resilient across all steps, or first error.
 */
NO_DISCARD greatest_err_t greatest_run_oom_sweep(greatest_oom_target_cb *cb,
                                                 void *udata, int sticky,
                                                 unsigned long *out_steps_run);

/**
 * @brief Push a cleanup callback onto the active test's LIFO defer stack.
 * @param cb Cleanup callback function pointer.
 * @param udata Resource pointer passed to cb at test teardown.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if cb is NULL,
 * or GREATEST_ERR_BOUNDS if GREATEST_MAX_DEFERS is exceeded.
 */
NO_DISCARD greatest_err_t greatest_defer_push(greatest_defer_cb *cb,
                                              void *udata);

/**
 * @brief Built-in LIFO defer callback that releases ptr via GREATEST_FREE.
 * @param ptr Heap pointer to release (NULL is a safe no-op).
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_defer_free_cb(void *ptr);

/**
 * @brief Drain all registered per-test deferred cleanups in LIFO order.
 * @return GREATEST_ERR_SUCCESS if all cleanups succeeded, or first error code.
 */
NO_DISCARD greatest_err_t greatest_defer_drain(void);

/**
 * @brief Record a non-fatal EXPECT_* assertion failure without returning early.
 * @param file Source filename where expectation failed.
 * @param line Source line number where expectation failed.
 * @param msg Optional failure diagnostic message (or NULL).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD greatest_err_t greatest_record_expect_fail(const char *file,
                                                      unsigned int line,
                                                      const char *msg);

/**
 * @brief Register a suite-level setup callback run once before suite execution.
 * @param cb Suite setup callback (or NULL to clear).
 * @param udata User context pointer passed to cb.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t
greatest_set_suite_setup_cb(greatest_suite_lifecycle_cb *cb, void *udata);

/**
 * @brief Register a suite-level teardown callback run once after suite
 * execution.
 * @param cb Suite teardown callback (or NULL to clear).
 * @param udata User context pointer passed to cb.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t
greatest_set_suite_teardown_cb(greatest_suite_lifecycle_cb *cb, void *udata);

/**
 * @brief Push a call-stack or loop-context breadcrumb frame.
 * @param file Source filename of breadcrumb.
 * @param line Source line number of breadcrumb.
 * @param label Human-readable expression or context label.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_trace_push(const char *file,
                                              unsigned int line,
                                              const char *label);

/**
 * @brief Pop the most recently pushed breadcrumb frame.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_BAD_STATE if empty.
 */
NO_DISCARD greatest_err_t greatest_trace_pop(void);

/**
 * @brief Print and clear any accumulated failure breadcrumb frames.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD greatest_err_t greatest_trace_print(void);

/**
 * @brief Enable or disable snapshot update mode (-u).
 * @param enable Non-zero to write snapshots, 0 to verify snapshots.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_update_snapshots(int enable);

/**
 * @brief Pure IEEE-754 byte-level NaN predicate (zero `<math.h>` dependency and
 * immune to x87 FCOM parity folding or fast-math flags).
 * @param val Floating-point value to inspect.
 * @return 1 if val is an IEEE-754 quiet or signaling NaN, 0 otherwise.
 */
NO_DISCARD int greatest_math_is_nan(GREATEST_FLOAT val);

/**
 * @brief Pure IEEE-754 byte-level finiteness predicate (zero `<math.h>`
 * dependency).
 * @param val Floating-point value to inspect.
 * @return 1 if val is finite (neither NaN nor +/-Infinity), 0 otherwise.
 */
NO_DISCARD int greatest_math_is_finite(GREATEST_FLOAT val);

/**
 * @brief Pure IEEE-754 floating-point range comparison rejecting NaN and
 * negative tolerance.
 * @param exp_v Expected center value.
 * @param got_v Actual floating-point value.
 * @param tol Allowed non-negative tolerance.
 * @return 1 if within +/- tol and non-NaN, 0 otherwise.
 */
NO_DISCARD int greatest_math_float_near(GREATEST_FLOAT exp_v,
                                        GREATEST_FLOAT got_v,
                                        GREATEST_FLOAT tol);

/**
 * @brief Compare two 2D floating-point rectangles within +/- tol per field,
 * rejecting NaN or negative tolerance.
 * @param exp_r Pointer to expected greatest_rect_t.
 * @param got_r Pointer to actual greatest_rect_t.
 * @param tol Non-negative component tolerance.
 * @param out_eq Output flag set to 1 if all 4 components match, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL
 * pointers, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_rect_in_range(
    const greatest_rect_t *exp_r, const greatest_rect_t *got_r,
    GREATEST_FLOAT tol, int *out_eq);

/**
 * @brief Compare two non-NUL-terminated byte/character spans with optional
 * ASCII case-insensitivity and bounded escaped diagnostic output.
 * @param exp_p Expected span pointer (may be NULL iff exp_l == 0).
 * @param exp_l Expected span byte length.
 * @param got_p Actual span pointer (may be NULL iff got_l == 0).
 * @param got_l Actual span byte length.
 * @param ignore_case Non-zero for ASCII case-insensitive comparison.
 * @param out_eq Output flag set to 1 if spans match, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t
greatest_do_assert_span_eq(const char *exp_p, size_t exp_l, const char *got_p,
                           size_t got_l, int ignore_case, int *out_eq);

/**
 * @brief Compare two null-terminated C strings case-insensitively (ASCII).
 * @param exp_s Expected C string (or NULL).
 * @param got_s Actual C string (or NULL).
 * @param out_eq Output flag set to 1 if equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_strcase_eq(const char *exp_s,
                                                        const char *got_s,
                                                        int *out_eq);

/**
 * @brief Check substring, prefix, or suffix relationship on C strings.
 * @param haystack Target C string to inspect.
 * @param needle Expected substring, prefix, or suffix.
 * @param mode Relationship mode (CONTAINS, PREFIX, or SUFFIX).
 * @param out_eq Output flag set to 1 if relationship holds, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, GREATEST_ERR_BOUNDS on invalid mode, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD greatest_err_t
greatest_do_assert_str_rel(const char *haystack, const char *needle,
                           greatest_str_rel_mode_t mode, int *out_eq);

/**
 * @brief Check whether haystack contains needle substring.
 * @param haystack Target C string to inspect.
 * @param needle Expected substring.
 * @param out_eq Output flag set to 1 if substring is present, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_str_contains(const char *haystack,
                                                          const char *needle,
                                                          int *out_eq);

/**
 * @brief Check whether haystack begins with needle prefix.
 * @param haystack Target C string to inspect.
 * @param needle Expected prefix string.
 * @param out_eq Output flag set to 1 if prefix matches, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_str_prefix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq);

/**
 * @brief Check whether haystack ends with needle suffix.
 * @param haystack Target C string to inspect.
 * @param needle Expected suffix string.
 * @param out_eq Output flag set to 1 if suffix matches, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_str_suffix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq);

/**
 * @brief Compare multi-line C strings in O(1) stack memory and print exact
 * line:col caret diff on first divergence.
 * @param exp_s Expected multi-line C string.
 * @param got_s Actual multi-line C string.
 * @param out_eq Output flag set to 1 if identical, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_text_eq(const char *exp_s,
                                                     const char *got_s,
                                                     int *out_eq);

/**
 * @brief Verify or update (-u) a file-backed golden snapshot using 64-byte
 * stack chunks (zero heap allocation, FAT16 8.3 safe).
 * @param path File path of golden snapshot.
 * @param data Pointer to actual byte buffer (may be NULL iff len == 0).
 * @param len Length in bytes of data.
 * @param is_text Non-zero for text snapshot diagnostics, 0 for binary hex diff.
 * @param out_match Output flag set to 1 on match/update, 0 on mismatch/missing.
 * @return GREATEST_ERR_SUCCESS on match/update, GREATEST_ERR_SNAPSHOT_MISMATCH
 * on content/length mismatch or missing file, GREATEST_ERR_NULL_ARG on invalid
 * pointers, or GREATEST_ERR_IO on I/O error.
 */
NO_DISCARD greatest_err_t greatest_do_snapshot(const char *path,
                                               const void *data, size_t len,
                                               int is_text, int *out_match);

/**
 * @brief Compare two RGBA8888 image views with per-channel tolerance and
 * render a 16x8 terminal ASCII error-intensity heatmap on failure.
 * @param exp_img Expected RGBA image view.
 * @param got_img Actual RGBA image view.
 * @param max_channel_delta Allowed per-channel absolute difference (0..255).
 * @param max_bad_pixels Maximum allowed pixels exceeding max_channel_delta.
 * @param out_eq Output flag set to 1 if within tolerance, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL args,
 * GREATEST_ERR_BOUNDS if stride < width * 4, or GREATEST_ERR_FAILURE on I/O
 * error.
 */
NO_DISCARD greatest_err_t greatest_do_assert_pixels_near(
    const greatest_image_view_t *exp_img, const greatest_image_view_t *got_img,
    unsigned char max_channel_delta, unsigned long max_bad_pixels, int *out_eq);

/**
 * @brief Initialize a deterministic virtual monotonic clock.
 * @param clk Virtual clock structure to initialize.
 * @param start_sec Initial whole seconds.
 * @param start_nsec Initial nanoseconds (< 1000000000UL).
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if clk is
 * NULL, or GREATEST_ERR_BOUNDS if start_nsec >= 1000000000UL.
 */
NO_DISCARD greatest_err_t greatest_vclock_init(greatest_vclock_t *clk,
                                               unsigned long start_sec,
                                               unsigned long start_nsec);

/**
 * @brief Advance virtual clock monotonically by delta_ms milliseconds.
 * @param clk Virtual clock instance.
 * @param delta_ms Milliseconds to add.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL,
 * GREATEST_ERR_BAD_STATE on corrupted nsec, or GREATEST_ERR_BOUNDS on overflow.
 */
NO_DISCARD greatest_err_t greatest_vclock_advance_ms(greatest_vclock_t *clk,
                                                     unsigned long delta_ms);

/**
 * @brief Advance virtual clock monotonically by delta_us microseconds.
 * @param clk Virtual clock instance.
 * @param delta_us Microseconds to add.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL,
 * GREATEST_ERR_BAD_STATE on corrupted nsec, or GREATEST_ERR_BOUNDS on overflow.
 */
NO_DISCARD greatest_err_t greatest_vclock_advance_us(greatest_vclock_t *clk,
                                                     unsigned long delta_us);

/**
 * @brief Compute elapsed virtual clock timestamp in milliseconds.
 * @param clk Virtual clock instance.
 * @param out_ms Output pointer receiving total milliseconds.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL,
 * GREATEST_ERR_BAD_STATE on corrupted nsec, or GREATEST_ERR_BOUNDS on overflow.
 */
NO_DISCARD greatest_err_t greatest_vclock_now_ms(const greatest_vclock_t *clk,
                                                 unsigned long *out_ms);

/**
 * @brief Compare two virtual clock timestamps (-1, 0, or +1).
 * @param a First virtual clock timestamp.
 * @param b Second virtual clock timestamp.
 * @param out_cmp Output pointer receiving -1 if a < b, 0 if a == b, +1 if
 * a > b.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG on NULL.
 */
NO_DISCARD greatest_err_t greatest_vclock_cmp(const greatest_vclock_t *a,
                                              const greatest_vclock_t *b,
                                              int *out_cmp);

/**
 * @brief Initialize a zero-allocation chunked/fault-injecting byte stream.
 * @param st Mock stream structure to initialize.
 * @param rx_buf Optional readable byte buffer (NULL allowed iff rx_len == 0).
 * @param rx_len Byte length of rx_buf.
 * @param tx_buf Optional writable byte buffer (NULL allowed iff tx_cap == 0).
 * @param tx_cap Byte capacity of tx_buf.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG on invalid
 * pointers.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_init(greatest_mock_stream_t *st,
                                                    const void *rx_buf,
                                                    size_t rx_len, void *tx_buf,
                                                    size_t tx_cap);

/**
 * @brief Configure maximum bytes transferred per read/write call (0 =
 * unlimited).
 * @param st Mock stream instance.
 * @param max_read_chunk Maximum bytes returned by a single read call.
 * @param max_write_chunk Maximum bytes accepted by a single write call.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if st is
 * NULL.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_set_chunking(
    greatest_mock_stream_t *st, size_t max_read_chunk, size_t max_write_chunk);

/**
 * @brief Arm a deterministic I/O fault on the fail_at_op-th stream operation.
 * @param st Mock stream instance.
 * @param fail_at_op 1-based op_count index to fail (0 disables fault).
 * @param err_code Non-zero greatest_err_t returned when fault triggers.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if st is NULL,
 * or GREATEST_ERR_BAD_STATE if fail_at_op > 0 and err_code is SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_inject_fault(
    greatest_mock_stream_t *st, unsigned long fail_at_op,
    greatest_err_t err_code);

/**
 * @brief Read up to req_len bytes (capped by max_read_chunk) from mock stream.
 * @param st Mock stream instance.
 * @param dst Destination byte buffer (NULL allowed iff req_len == 0).
 * @param req_len Maximum bytes requested.
 * @param out_read Output pointer receiving actual bytes read (0 at EOF).
 * @return GREATEST_ERR_SUCCESS on read/EOF, GREATEST_ERR_NULL_ARG on NULL args,
 * or injected fault_err.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_read(greatest_mock_stream_t *st,
                                                    void *dst, size_t req_len,
                                                    size_t *out_read);

/**
 * @brief Write up to req_len bytes (capped by max_write_chunk) into mock
 * stream.
 * @param st Mock stream instance.
 * @param src Source byte buffer (NULL allowed iff req_len == 0).
 * @param req_len Number of bytes requested to write.
 * @param out_written Output pointer receiving actual bytes written.
 * @return GREATEST_ERR_SUCCESS on write, GREATEST_ERR_NULL_ARG on NULL args,
 * GREATEST_ERR_BOUNDS when tx_buf is full, or injected fault_err.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_write(greatest_mock_stream_t *st,
                                                     const void *src,
                                                     size_t req_len,
                                                     size_t *out_written);

/**
 * @brief Query unread bytes remaining in mock stream rx_buf.
 * @param st Mock stream instance.
 * @param out_rem Output pointer receiving unread byte count.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG on NULL.
 */
NO_DISCARD greatest_err_t greatest_mock_stream_remaining(
    const greatest_mock_stream_t *st, size_t *out_rem);

/**
 * @brief Initialize a zero-allocation call-sequence spy ring.
 * @param spy Spy structure to initialize.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
NO_DISCARD greatest_err_t greatest_spy_init(greatest_spy_t *spy);

/**
 * @brief Clear all recorded events and overflow counters in a spy ring.
 * @param spy Spy structure to reset.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
NO_DISCARD greatest_err_t greatest_spy_clear(greatest_spy_t *spy);

/**
 * @brief Record an event name into the call-sequence spy ring.
 * @param spy Spy structure.
 * @param event_name Null-terminated event identifier string.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL, or
 * GREATEST_ERR_BOUNDS if GREATEST_SPY_MAX_EVENTS is exceeded.
 */
NO_DISCARD greatest_err_t greatest_spy_record(greatest_spy_t *spy,
                                              const char *event_name);

/**
 * @brief Verify spy events match an array of expected C string names in order.
 * @param spy Spy structure to inspect.
 * @param expected Array of expected event strings (NULL iff expected_count==0).
 * @param expected_count Number of entries in expected[].
 * @param out_eq Output flag set to 1 if sequence matches with 0 dropped, else
 * 0.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL args,
 * or GREATEST_ERR_FAILURE on diagnostic output failure.
 */
NO_DISCARD greatest_err_t greatest_spy_check_seq(const greatest_spy_t *spy,
                                                 const char *const *expected,
                                                 size_t expected_count,
                                                 int *out_eq);

/**
 * @brief Verify spy events match a comma-separated sequence ("" for 0 events).
 * @param spy Spy structure to inspect.
 * @param expected_csv Comma-separated expected sequence (e.g. "BEGIN,COMMIT").
 * @param out_eq Output flag set to 1 if sequence matches with 0 dropped, else
 * 0.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL args,
 * or GREATEST_ERR_FAILURE on diagnostic output failure.
 */
NO_DISCARD greatest_err_t greatest_spy_check_csv(const greatest_spy_t *spy,
                                                 const char *expected_csv,
                                                 int *out_eq);

/**
 * @brief Parse a GoogleTest-compatible filter pattern ("Suite.Test",
 * "Suite.*", "*.Test", "*", or "-Exclude") into greatest_info.filter_buf and
 * configure suite_filter, test_filter, test_exclude, and exact_name_match.
 * @param pattern Null-terminated filter pattern string.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if pattern is
 * NULL, or GREATEST_ERR_BOUNDS if pattern exceeds GREATEST_FILTER_BUF_SIZE - 1.
 */
NO_DISCARD greatest_err_t greatest_set_gtest_filter(const char *pattern);

/**
 * @brief Inspect IDE, CI, and runner environment variables (GREATEST_OUTPUT,
 * GREATEST_OUTPUT_FILE, GTEST_OUTPUT, TEAMCITY_VERSION,
 * TEAMCITY_PROCESS_FLOW_ID, GITHUB_ACTIONS under GREATEST_OUTPUT=auto,
 * NO_COLOR, GREATEST_COLOR, GTEST_COLOR, CLICOLOR_FORCE, GREATEST_FILTER,
 * GTEST_FILTER, GREATEST_SEED, GTEST_RANDOM_SEED, GREATEST_REPEAT,
 * GTEST_REPEAT, GREATEST_UPDATE_SNAPSHOTS, GREATEST_CTEST_DART, and
 * DART_TEST_FROM_DART) and apply matching settings to greatest_info.
 * @return GREATEST_ERR_SUCCESS on success, or error code on invalid env value
 * or report file open error.
 */
NO_DISCARD greatest_err_t greatest_apply_env(void);

/**
 * @brief Select active console/structured report format (CLASSIC/TAP/JUNIT/
 * JSON).
 * @param fmt Target greatest_output_fmt_t enum value.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_BOUNDS on invalid
 * format enum.
 */
NO_DISCARD greatest_err_t greatest_set_output_format(greatest_output_fmt_t fmt);

/**
 * @brief Redirect structured report output to a caller-managed FILE stream.
 * @param fp Destination FILE pointer (NULL resets to GREATEST_STDOUT).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_IO if closing a
 * previously owned report file failed.
 */
NO_DISCARD greatest_err_t greatest_set_report_stream(FILE *fp);

/**
 * @brief Open a file for JUnit XML or JSON structured report output.
 * @param path File path to open for binary writing (FAT16 8.3 safe when
 * needed).
 * @param fmt Structured output format to enable.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if path is
 * NULL, GREATEST_ERR_BOUNDS on invalid fmt, or GREATEST_ERR_IO on fopen error.
 */
NO_DISCARD greatest_err_t greatest_open_report_file(const char *path,
                                                    greatest_output_fmt_t fmt);

/**
 * @brief Close any owned structured report file and reset output to
 * GREATEST_STDOUT.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_IO if closing an
 * owned report file failed.
 */
NO_DISCARD greatest_err_t greatest_close_report_file(void);

/**
 * @brief Enable or disable ANSI terminal color escapes in classic output mode.
 * @param enable Non-zero to enable color, 0 to disable.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_color(int enable);

/**
 * @brief Enable or disable automatic CTest/CDash `<DartMeasurement>` summary
 * tags in classic output mode.
 * @param enable Non-zero to enable DartMeasurement tags, 0 to disable.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_ctest_dart(int enable);

/**
 * @brief Emit a numeric integer CTest/CDash `<DartMeasurement>` XML tag to the
 * active report stream.
 * @param name Measurement metric name (XML-escaped).
 * @param value Signed 64-bit integer value.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if name is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_emit_dart_int(const char *name,
                                                 greatest_i64_t value);

/**
 * @brief Emit a floating-point CTest/CDash `<DartMeasurement>` XML tag to the
 * active report stream.
 * @param name Measurement metric name (XML-escaped).
 * @param value Floating-point measurement value.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if name is
 * NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_emit_dart_float(const char *name,
                                                   GREATEST_FLOAT value);

/**
 * @brief Emit a string CTest/CDash `<DartMeasurement>` XML tag to the active
 * report stream.
 * @param name Measurement metric name (XML-escaped).
 * @param value String measurement payload (XML-escaped).
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if name or
 * value is NULL, or GREATEST_ERR_FAILURE on output error.
 */
NO_DISCARD greatest_err_t greatest_emit_dart_text(const char *name,
                                                  const char *value);

/**
 * @brief Override PRNG shuffle seed (equivalent to `-S <seed>`).
 * @param seed Unsigned long PRNG seed value.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t greatest_set_seed(unsigned long seed);

/**
 * @brief Query active CLI shuffle seed override (or 0 if unset).
 * @param out_seed Output pointer receiving active CLI seed.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
NO_DISCARD greatest_err_t greatest_get_seed(unsigned long *out_seed);

/**
 * @brief Set requested repeat count (`-R <count>`, must be >= 1).
 * @param count Positive repeat count.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_BOUNDS if count ==
 * 0.
 */
NO_DISCARD greatest_err_t greatest_set_repeat(unsigned int count);

/**
 * @brief Query requested repeat count (`-R <count>`, defaults to 1).
 * @param out_count Output pointer receiving repeat count.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
NO_DISCARD greatest_err_t greatest_get_repeat(unsigned int *out_count);

/**
 * @brief Query monotonic/processor elapsed timestamp in milliseconds without
 * `windows.h`.
 * @param out_ms Output pointer receiving timestamp in milliseconds.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_ms is
 * NULL, or GREATEST_ERR_IO on clock failure.
 */
NO_DISCARD greatest_err_t greatest_wall_time_ms(unsigned long *out_ms);

/**
 * @brief Atomically/cleanly swap greatest_info runner context with next_info,
 * saving previous state and returning its storage pointer in *out_prev.
 * @param next_info Target runner context to make active.
 * @param out_prev Output pointer receiving previous runner context slot.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG on NULL.
 */
NO_DISCARD greatest_err_t greatest_swap_run_info(greatest_run_info *next_info,
                                                 greatest_run_info **out_prev);

/**
 * @brief Acquire global runner spinlock without `windows.h`.
 * @return GREATEST_ERR_SUCCESS on acquire, or GREATEST_ERR_BAD_STATE on
 * bounded spin timeout / recursive deadlock.
 */
NO_DISCARD greatest_err_t greatest_lock_acquire(void);

/**
 * @brief Release global runner spinlock without `windows.h`.
 * @return GREATEST_ERR_SUCCESS on release, or GREATEST_ERR_BAD_STATE if lock
 * was not held.
 */
NO_DISCARD greatest_err_t greatest_lock_release(void);
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_04_API_H */
