/**
 * @file 03_types.h
 * @brief Core enumerations, callback typedefs, and runner state structures.
 */

#ifndef GREATEST_INTERNAL_03_TYPES_H
/** @brief Internal include guard for 03_types.h. */
#define GREATEST_INTERNAL_03_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/*********
 * Types *
 *********/

/**
 * @brief Unified error enumeration returned by all fallible greatest APIs.
 */
typedef enum greatest_err {
  /** @brief Operation succeeded. */
  GREATEST_ERR_SUCCESS = 0,
  /** @brief Operation failed. */
  GREATEST_ERR_FAILURE = 1,
  /** @brief Required pointer argument was NULL. */
  GREATEST_ERR_NULL_ARG = 2,
  /** @brief Dynamic memory allocation failed (out of memory). */
  GREATEST_ERR_OUT_OF_MEMORY = 3,
  /** @brief Index out of bounds or destination buffer capacity exceeded. */
  GREATEST_ERR_BOUNDS = 4,
  /** @brief Invalid runner state or illegal nested operation. */
  GREATEST_ERR_BAD_STATE = 5,
  /** @brief Stream or file I/O operation failed. */
  GREATEST_ERR_IO = 6,
  /** @brief Unfreed heap allocations detected during leak verification. */
  GREATEST_ERR_LEAK_DETECTED = 7,
  /** @brief Double-free or untracked pointer deallocation detected. */
  GREATEST_ERR_DOUBLE_FREE = 8,
  /** @brief Golden snapshot file content or byte length did not match. */
  GREATEST_ERR_SNAPSHOT_MISMATCH = 9
} greatest_err_t;

/** @brief PASS/FAIL/SKIP result from a test. Used internally. */
typedef enum greatest_test_res {
  /** @brief Test passed. */
  GREATEST_TEST_RES_PASS = 0,
  /** @brief Test failed. */
  GREATEST_TEST_RES_FAIL = -1,
  /** @brief Test was skipped. */
  GREATEST_TEST_RES_SKIP = 1
} greatest_test_res;

/** @brief Info for the current running suite. */
typedef struct greatest_suite_info {
  /** @brief Number of tests executed in the suite. */
  unsigned int tests_run;
  /** @brief Number of passing tests in the suite. */
  unsigned int passed;
  /** @brief Number of failing tests in the suite. */
  unsigned int failed;
  /** @brief Number of skipped tests in the suite. */
  unsigned int skipped;

#if GREATEST_USE_TIME
  /** @brief Timer timestamp before running suite. */
  clock_t pre_suite;
  /** @brief Timer timestamp after running suite. */
  clock_t post_suite;
  /** @brief Timer timestamp before running individual test. */
  clock_t pre_test;
  /** @brief Timer timestamp after running individual test. */
  clock_t post_test;
#endif
} greatest_suite_info;

/**
 * @brief Type for a suite function (void signature matching upstream; internal
 * greatest_err_t errors percolate automatically via greatest_info.suite_err).
 */
typedef void greatest_suite_cb(void);

/**
 * @brief Type for setup callback. If non-NULL, this will be run
 * before each test case and passed the pointer to its additional data.
 * @param udata User-supplied context pointer.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on setup failure.
 */
typedef greatest_err_t greatest_setup_cb(void *udata);

/**
 * @brief Type for teardown callback. If non-NULL, this will be run
 * after each test case and passed the pointer to its additional data.
 * @param udata User-supplied context pointer.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on teardown
 * failure.
 */
typedef greatest_err_t greatest_teardown_cb(void *udata);

/**
 * @brief Deferred per-test cleanup callback drained in LIFO order.
 * @param udata User-supplied resource pointer.
 * @return GREATEST_ERR_SUCCESS on clean release, or error code on failure.
 */
typedef greatest_err_t greatest_defer_cb(void *udata);

/**
 * @brief Suite-level setup or teardown callback signature.
 * @param udata User-supplied suite fixture pointer.
 * @return GREATEST_ERR_SUCCESS on success, or percolated error code.
 */
typedef greatest_err_t greatest_suite_lifecycle_cb(void *udata);

/** @brief Single entry in the per-test LIFO deferred cleanup stack. */
typedef struct greatest_defer_entry {
  /** @brief Cleanup callback function pointer. */
  greatest_defer_cb *cb;
  /** @brief User resource pointer passed to cb. */
  void *udata;
} greatest_defer_entry_t;

/** @brief Breadcrumb frame recorded by CHECK_CALL or GREATEST_SCOPED_TRACE. */
typedef struct greatest_trace_frame {
  /** @brief Source filename of the frame. */
  const char *file;
  /** @brief Expression or user trace label. */
  const char *label;
  /** @brief Source line number of the frame. */
  unsigned int line;
  /** @brief Explicit alignment padding. */
  unsigned int pad_0;
} greatest_trace_frame_t;

/**
 * @brief Type for an equality comparison between two pointers of the same type.
 * Sets *out_equal to non-0 if equal, otherwise 0.
 * UDATA is a closure value, passed through from ASSERT_EQUAL_T[m].
 * @param expd Pointer to expected value.
 * @param got Pointer to actual value.
 * @param udata User-supplied closure pointer.
 * @param out_equal Output pointer receiving non-zero when equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or error code on invalid arguments.
 */
typedef greatest_err_t greatest_equal_cb(const void *expd, const void *got,
                                         void *udata, int *out_equal);

/**
 * @brief Type for a callback that prints a value pointed to by T.
 * UDATA is a closure value, passed through from ASSERT_EQUAL_T[m].
 * @param t Pointer to value to format.
 * @param udata User-supplied closure pointer.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
typedef greatest_err_t greatest_printf_cb(const void *t, void *udata);

/**
 * @brief Callbacks for an arbitrary type; needed for type-specific
 * comparisons via GREATEST_ASSERT_EQUAL_T[m].
 */
typedef struct greatest_type_info {
  /** @brief Equality comparison callback. */
  greatest_equal_cb *equal;
  /** @brief Value printing callback. */
  greatest_printf_cb *print;
} greatest_type_info;

/** @brief Environment struct for raw memory comparison and hexdump printing. */
typedef struct greatest_memory_cmp_env {
  /** @brief Pointer to expected memory buffer. */
  const unsigned char *exp;
  /** @brief Pointer to actual memory buffer. */
  const unsigned char *got;
  /** @brief Number of bytes to compare. */
  size_t size;
} greatest_memory_cmp_env;

/** @brief Callbacks for string type. */
extern greatest_type_info greatest_type_info_string;
/** @brief Callbacks for raw memory type. */
extern greatest_type_info greatest_type_info_memory;

/** @brief Behavioral flags for the test runner. */
typedef enum greatest_flag_t {
  /** @brief Stop runner after first failure. */
  GREATEST_FLAG_FIRST_FAIL = 0x01,
  /** @brief List suites and tests without running them. */
  GREATEST_FLAG_LIST_ONLY = 0x02,
  /** @brief Call abort() on first failure. */
  GREATEST_FLAG_ABORT_ON_FAIL = 0x04,
  /** @brief Overwrite/create golden snapshot files instead of comparing. */
  GREATEST_FLAG_UPDATE_SNAPSHOTS = 0x08,
  /** @brief Emit ANSI color escapes in console output. */
  GREATEST_FLAG_COLOR = 0x10,
  /** @brief Emit CTest/CDash `<DartMeasurement>` summary tags in classic mode.
   */
  GREATEST_FLAG_CTEST_DART = 0x20,
  /** @brief Format list-only output in GoogleTest Suite./test syntax. */
  GREATEST_FLAG_GTEST_LIST = 0x40
} greatest_flag_t;

/** @brief Built-in structured test report output formats. */
typedef enum greatest_output_fmt {
  /** @brief Classic human-readable dot/verbose console output. */
  GREATEST_OUTPUT_CLASSIC = 0,
  /** @brief Streaming TAP version 13 output. */
  GREATEST_OUTPUT_TAP = 1,
  /** @brief Streaming TAP version 14 output with YAML diagnostic blocks. */
  GREATEST_OUTPUT_TAP14 = 2,
  /** @brief Streaming JUnit XML report output. */
  GREATEST_OUTPUT_JUNIT = 3,
  /** @brief Streaming SonarQube Generic Test Execution XML output. */
  GREATEST_OUTPUT_SONARQUBE = 4,
  /** @brief Streaming Subunit v1 text protocol output. */
  GREATEST_OUTPUT_SUBUNIT = 5,
  /** @brief Streaming DejaGnu (.sum/.log) toolchain report output. */
  GREATEST_OUTPUT_DEJAGNU = 6,
  /** @brief Streaming JetBrains TeamCity / CLion service messages. */
  GREATEST_OUTPUT_TEAMCITY = 7,
  /** @brief Streaming GitHub Actions workflow annotation commands. */
  GREATEST_OUTPUT_GITHUB = 8,
  /** @brief Streaming flat RFC 8259 JSON report output. */
  GREATEST_OUTPUT_JSON = 9,
  /** @brief Streaming CTRF (Common Test Report Format) JSON output. */
  GREATEST_OUTPUT_CTRF = 10,
  /** @brief Streaming GoogleTest-compatible JSON report output. */
  GREATEST_OUTPUT_GTEST_JSON = 11,
  /** @brief Streaming OASIS SARIF v2.1.0 JSON report output. */
  GREATEST_OUTPUT_SARIF = 12
} greatest_output_fmt_t;

/** @brief 2D floating-point rectangle for UI/CSS layout box assertions. */
typedef struct greatest_rect {
  /** @brief Horizontal origin coordinate. */
  GREATEST_FLOAT x;
  /** @brief Vertical origin coordinate. */
  GREATEST_FLOAT y;
  /** @brief Rectangle width. */
  GREATEST_FLOAT w;
  /** @brief Rectangle height. */
  GREATEST_FLOAT h;
} greatest_rect_t;

/** @brief 2D 8-bit RGBA framebuffer view for tolerant pixel diffing. */
typedef struct greatest_image_view {
  /** @brief Pointer to row-major 4-channel RGBA8888 pixel bytes. */
  const unsigned char *rgba;
  /** @brief Width in pixels. */
  unsigned int width;
  /** @brief Height in pixels. */
  unsigned int height;
  /** @brief Row stride in bytes (>= width * 4). */
  unsigned int stride;
} greatest_image_view_t;

/** @brief String relationship modes for greatest_do_assert_str_rel(). */
typedef enum greatest_str_rel_mode {
  /** @brief Haystack contains needle substring. */
  GREATEST_STR_REL_CONTAINS = 0,
  /** @brief Haystack begins with needle prefix. */
  GREATEST_STR_REL_PREFIX = 1,
  /** @brief Haystack ends with needle suffix. */
  GREATEST_STR_REL_SUFFIX = 2
} greatest_str_rel_mode_t;

/** @brief Deterministic virtual monotonic clock (nanosecond resolution). */
typedef struct greatest_vclock {
  /** @brief Elapsed whole seconds since virtual epoch. */
  unsigned long sec;
  /** @brief Sub-second nanoseconds (0 .. 999999999UL). */
  unsigned long nsec;
} greatest_vclock_t;

/** @brief Deterministic chunked and fault-injecting in-memory byte stream. */
typedef struct greatest_mock_stream {
  /** @brief Caller-supplied readable byte source (NULL allowed iff rx_len==0).
   */
  const unsigned char *rx_buf;
  /** @brief Total readable bytes in rx_buf. */
  size_t rx_len;
  /** @brief Current read cursor in rx_buf. */
  size_t rx_pos;
  /** @brief Caller-supplied writable byte sink (NULL allowed iff tx_cap==0). */
  unsigned char *tx_buf;
  /** @brief Total capacity in bytes of tx_buf. */
  size_t tx_cap;
  /** @brief Current write cursor in tx_buf. */
  size_t tx_pos;
  /** @brief Max bytes transferred per read call (0 = unlimited). */
  size_t max_read_chunk;
  /** @brief Max bytes transferred per write call (0 = unlimited). */
  size_t max_write_chunk;
  /** @brief Total read + write operations attempted. */
  unsigned long op_count;
  /** @brief 1-based op_count index at which to return fault_err (0 = none). */
  unsigned long fault_at_op;
  /** @brief Error code returned when op_count reaches fault_at_op. */
  greatest_err_t fault_err;
  /** @brief Explicit alignment padding. */
  int pad_0;
} greatest_mock_stream_t;

/** @brief Zero-allocation fixed-capacity call-sequence spy recorder. */
typedef struct greatest_spy {
  /** @brief Recorded event name pointers in chronological order. */
  const char *events[GREATEST_SPY_MAX_EVENTS];
  /** @brief Number of events currently stored in events[]. */
  size_t count;
  /** @brief Number of events dropped due to exceeding GREATEST_SPY_MAX_EVENTS.
   */
  size_t dropped;
} greatest_spy_t;

/** @brief Internal state for a PRNG, used to shuffle test order. */
struct greatest_prng {
  /** @brief Use random ordering? */
  unsigned char random_order;
  /** @brief Is random ordering initialized? */
  unsigned char initialized;
  /** @brief Explicit padding for alignment. */
  unsigned char pad_0[6];
  /** @brief PRNG state. */
  unsigned long state;
  /** @brief How many tests, this pass. */
  unsigned long count;
  /** @brief Total number of tests. */
  unsigned long count_ceil;
  /** @brief Total tests run. */
  unsigned long count_run;
  /** @brief LCG multiplier. */
  unsigned long a;
  /** @brief LCG increment. */
  unsigned long c;
  /** @brief LCG modulus, based on count_ceil. */
  unsigned long m;
  /** @brief Original seed passed to greatest_prng_init_second_pass. */
  unsigned long seed;
};

/** @brief Tracked active heap allocation record for leak/double-free checks. */
typedef struct greatest_oom_slot {
  /** @brief Allocated heap pointer (NULL when slot is free). */
  void *ptr;
  /** @brief Byte size of the allocation. */
  size_t size;
  /** @brief Source filename of the allocation call site. */
  const char *file;
  /** @brief Source line number of the allocation call site. */
  unsigned int line;
  /** @brief Explicit alignment padding. */
  unsigned int pad_0;
} greatest_oom_slot_t;

/** @brief State for deterministic OOM injection and heap leak tracking. */
typedef struct greatest_oom_info {
  /** @brief Non-zero if fault countdown remains active after hitting zero. */
  unsigned char fail_sticky;
  /** @brief Explicit alignment padding bytes. */
  unsigned char pad_0[7];
  /** @brief 1-based allocation call index to fail (0 = disabled). */
  unsigned long fail_after;
  /** @brief Periodic fault interval failing every Nth call (0 = disabled). */
  unsigned long fail_every;
  /** @brief Maximum allowed single allocation size in bytes (0 = unlimited). */
  size_t max_single_alloc;
  /** @brief Maximum allowed total live heap bytes (0 = unlimited). */
  size_t max_live_bytes;
  /** @brief Total allocation/reallocation attempts observed. */
  unsigned long total_allocs;
  /** @brief Total valid deallocations observed. */
  unsigned long total_frees;
  /** @brief Total deterministic or OS allocation failures observed. */
  unsigned long injected_failures;
  /** @brief Count of double-free or untracked pointer free errors. */
  unsigned long invalid_frees;
  /** @brief Source filename of the most recent invalid free attempt. */
  const char *last_invalid_free_file;
  /** @brief Source line of the most recent invalid free attempt. */
  unsigned int last_invalid_free_line;
  /** @brief Explicit alignment padding. */
  unsigned int pad_1;
  /** @brief Number of currently active heap blocks. */
  size_t live_blocks;
  /** @brief Currently allocated live byte count. */
  size_t live_bytes;
  /** @brief High-water mark of live allocated bytes. */
  size_t peak_bytes;
  /** @brief Fixed-capacity active allocation tracking table. */
  greatest_oom_slot_t slots[GREATEST_OOM_TRACK_SLOTS];
} greatest_oom_info_t;

/**
 * @brief Enum-percolating heap allocation callback signature.
 * @param size Number of bytes requested.
 * @param udata User-supplied allocator context pointer.
 * @param out_ptr Output pointer receiving allocated block.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/invalid args.
 */
typedef greatest_err_t greatest_alloc_fn(size_t size, void *udata,
                                         void **out_ptr);

/**
 * @brief Enum-percolating zeroed array allocation callback signature.
 * @param nmemb Element count.
 * @param size Byte size per element.
 * @param udata User-supplied allocator context pointer.
 * @param out_ptr Output pointer receiving zero-initialized block.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/overflow.
 */
typedef greatest_err_t greatest_calloc_fn(size_t nmemb, size_t size,
                                          void *udata, void **out_ptr);

/**
 * @brief Enum-percolating heap reallocation callback signature.
 * @param ptr Existing block pointer (or NULL).
 * @param size New byte size requested.
 * @param udata User-supplied allocator context pointer.
 * @param out_ptr Output pointer receiving resized block.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/invalid ptr.
 */
typedef greatest_err_t greatest_realloc_fn(void *ptr, size_t size, void *udata,
                                           void **out_ptr);

/**
 * @brief Enum-percolating heap deallocation callback signature.
 * @param ptr Block pointer to release (NULL is a safe no-op).
 * @param udata User-supplied allocator context pointer.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE.
 */
typedef greatest_err_t greatest_free_fn(void *ptr, void *udata);

/** @brief Pluggable C89 enum-percolating allocator vtable. */
typedef struct greatest_allocator {
  /** @brief Allocation function pointer. */
  greatest_alloc_fn *alloc_fn;
  /** @brief Zero-initialized array allocation function pointer. */
  greatest_calloc_fn *calloc_fn;
  /** @brief Reallocation function pointer. */
  greatest_realloc_fn *realloc_fn;
  /** @brief Deallocation function pointer. */
  greatest_free_fn *free_fn;
  /** @brief Optional user context pointer (NULL defaults to &greatest_info). */
  void *udata;
} greatest_allocator_t;

/**
 * @brief Target operation callback executed repeatedly by
 * greatest_run_oom_sweep().
 * @param udata User-supplied operation context pointer.
 * @return GREATEST_ERR_SUCCESS on completion, GREATEST_ERR_OUT_OF_MEMORY when
 * handling an injected OOM cleanly, or another error code on unexpected bug.
 */
typedef greatest_err_t greatest_oom_target_cb(void *udata);

/** @brief Struct containing all test runner state. */
typedef struct greatest_run_info {
  /** @brief Bitmask of greatest_flag_t values. */
  unsigned char flags;
  /** @brief Verbosity level. */
  unsigned char verbosity;
  /** @brief Guard for nested RUN_TEST calls. */
  unsigned char running_test;
  /** @brief Require exact name match for filters. */
  unsigned char exact_name_match;

  /** @brief Always-zero guard avoiding C4127 in single-pass do-while macros. */
  unsigned int while_zero;
  /** @brief Total test count. */
  unsigned int tests_run;

  /** @brief Currently running test suite. */
  greatest_suite_info suite;

  /** @brief Overall pass count. */
  unsigned int passed;
  /** @brief Overall fail count. */
  unsigned int failed;
  /** @brief Overall skip count. */
  unsigned int skipped;
  /** @brief Overall assertion count. */
  unsigned int assertions;

  /** @brief Line number of the most recent failure. */
  unsigned int fail_line;
  /** @brief Cached pass status for GREATEST_MAIN_END. */
  int all_passed;
  /** @brief File name of the most recent failure. */
  const char *fail_file;
  /** @brief Message associated with the most recent test result. */
  const char *msg;

  /** @brief Current setup hook. */
  greatest_setup_cb *setup;
  /** @brief User data for setup hook. */
  void *setup_udata;
  /** @brief Current teardown hook. */
  greatest_teardown_cb *teardown;
  /** @brief User data for teardown hook. */
  void *teardown_udata;

  /** @brief Suite-level setup hook invoked once before suite body. */
  greatest_suite_lifecycle_cb *suite_setup;
  /** @brief User data for suite-level setup hook. */
  void *suite_setup_udata;
  /** @brief Suite-level teardown hook invoked once after suite body. */
  greatest_suite_lifecycle_cb *suite_teardown;
  /** @brief User data for suite-level teardown hook. */
  void *suite_teardown_udata;

  /** @brief Non-fatal EXPECT_* failure count accumulated during active test. */
  unsigned int current_test_failures;
  /** @brief Active count of LIFO deferred cleanup entries for active test. */
  unsigned int defer_count;
  /** @brief Fixed-capacity per-test LIFO deferred cleanup table. */
  greatest_defer_entry_t defers[GREATEST_MAX_DEFERS];

  /** @brief Number of stored failure breadcrumb frames. */
  unsigned int trace_depth;
  /** @brief Count of dropped breadcrumb frames beyond GREATEST_MAX_TRACE_DEPTH.
   */
  unsigned int trace_overflow;
  /** @brief Fixed-capacity breadcrumb trace stack. */
  greatest_trace_frame_t trace_frames[GREATEST_MAX_TRACE_DEPTH];

  /** @brief Current column for ".....s...F"-style output. */
  unsigned int col;
  /** @brief Maximum column width for non-verbose output. */
  unsigned int width;

  /** @brief Only run a specific suite. */
  const char *suite_filter;
  /** @brief Only run a specific test. */
  const char *test_filter;
  /** @brief Exclude matching tests. */
  const char *test_exclude;
  /** @brief Optional suffix printed with test name. */
  const char *name_suffix;
  /** @brief Buffer holding formatted test name and suffix. */
  char name_buf[GREATEST_TESTNAME_BUF_SIZE];
  /** @brief Persistent zero-alloc buffer for env/GTest filter tokens. */
  char filter_buf[GREATEST_FILTER_BUF_SIZE];

  /** @brief PRNG state: 0 for suites, 1 for tests. */
  struct greatest_prng prng[2];

  /** @brief Active structured report format (CLASSIC, TAP, JUNIT, JSON). */
  greatest_output_fmt_t output_fmt;
  /** @brief Non-zero if report_out was opened by greatest and must be closed.
   */
  unsigned char owns_report_out;
  /** @brief Non-zero once structured report header has been emitted. */
  unsigned char report_header_emitted;
  /** @brief Non-zero while a structured JUnit `<testsuite>` element is open. */
  unsigned char report_suite_open;
  /** @brief Non-zero when `-S <seed>` CLI override was supplied. */
  unsigned char has_cli_seed;
  /** @brief Stream destination for structured TAP/JUnit/JSON reports. */
  FILE *report_out;
  /** @brief Name of the most recently entered suite (or NULL). */
  const char *current_suite_name;
  /** @brief Count of JSON test records emitted (for comma separation). */
  unsigned int json_emitted_tests;
  /** @brief Count of structured suites emitted (for GTest JSON comma
   * separation). */
  unsigned int report_suite_count;
  /** @brief Requested test repeat iteration count (`-R <count>`, default 1). */
  unsigned int repeat_count;
  /** @brief CLI shuffle seed value supplied via `-S <seed>`. */
  unsigned long cli_seed;
  /** @brief Percolated error code captured during an active void SUITE body. */
  greatest_err_t suite_err;
  /** @brief Percolated error code captured inside macro-defined callbacks. */
  greatest_err_t cb_err;
  /** @brief Non-zero while executing inside greatest_run_suite(). */
  unsigned int in_suite;
  /** @brief Explicit alignment padding preserving 16-byte jmp_buf offset. */
  unsigned int pad_suite;
  /** @brief Last callback udata pointer recorded by zero-arg callback macros.
   */
  const void *cb_udata_last;
  /** @brief Explicit pointer alignment padding preserving 16-byte jmp_buf
   * offset. */
  const void *pad_cb_udata;

  /** @brief OOM fault injection and heap leak tracking state. */
  greatest_oom_info_t oom;

#if GREATEST_USE_TIME
  /** @brief Overall start timer. */
  clock_t begin;
  /** @brief Overall end timer. */
  clock_t end;
#endif

#if GREATEST_USE_LONGJMP
  /** @brief Explicit padding before jmp_buf. */
  int pad_jmp_buf;
  /** @brief Explicit alignment padding. */
  unsigned char pad_2[4];
  /** @brief Jump destination for FAIL_WITH_LONGJMP. */
  jmp_buf jump_dest;
#endif
} greatest_run_info;

/** @brief Summary report struct populated by greatest_get_report(). */
struct greatest_report_t {
  /** @brief Overall pass count. */
  unsigned int passed;
  /** @brief Overall fail count. */
  unsigned int failed;
  /** @brief Overall skip count. */
  unsigned int skipped;
  /** @brief Overall assertion count. */
  unsigned int assertions;
};

/**
 * @brief Global var for the current testing context.
 * Initialized by GREATEST_MAIN_DEFS() or GREATEST_IMPLEMENTATION.
 */
extern greatest_run_info greatest_info;

/**
 * @brief Type for ASSERT_ENUM_EQ's ENUM_STR argument.
 * @param value Integer representation of the enum constant.
 * @param out_str Output pointer receiving null-terminated enum name string.
 * @return GREATEST_ERR_SUCCESS on success, or error code on invalid arguments.
 */
typedef greatest_err_t greatest_enum_str_fun(int value, const char **out_str);
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_03_TYPES_H */
