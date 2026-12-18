/*
 * Copyright (c) 2011-2021 Scott Vokes <vokes.s@gmail.com>
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

/**
 * @file greatest.h
 * @brief A C testing system contained in 1 header file.
 */

#ifndef GREATEST_H
/** @brief Header include guard for greatest.h. */
#define GREATEST_H

/* clang-format off */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/** @brief Set to 1 to enable setjmp/longjmp assertion macros. */
#ifndef GREATEST_USE_LONGJMP
/** @brief Default configuration disabling setjmp/longjmp unless requested. */
#define GREATEST_USE_LONGJMP 0
#endif

#if GREATEST_USE_LONGJMP
#include <setjmp.h>
#endif

/** @brief Set to 0 to disable all use of time.h / clock(). */
#ifndef GREATEST_USE_TIME
#if defined(__EMSCRIPTEN__)
/** @brief Disable clock() timing by default on Emscripten targets. */
#define GREATEST_USE_TIME 0
#else
/** @brief Enable clock() timing by default on standard targets. */
#define GREATEST_USE_TIME 1
#endif
#endif

#if GREATEST_USE_TIME
#include <time.h>
#endif

#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifndef NO_DISCARD
#if (defined(__cplusplus) && __cplusplus >= 201703L) ||                        \
    (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L) ||                          \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD [[nodiscard]]
#elif defined(__clang__)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD __attribute__((warn_unused_result))
#else
/** @brief Fallback no-op attribute when enum nodiscard is unsupported. */
#define NO_DISCARD
#endif
#endif /* NO_DISCARD */

#ifdef _MSC_VER
/** @brief Loop condition for single-pass do-while macros without C4127. */
#define GREATEST_WHILE_0 ((void)0, 0)
/**
 * @brief Conditional wrapper to avoid C4127 on constant expressions.
 * @param C Condition expression to evaluate.
 */
#define GREATEST_COND(C) ((void)0, (C))
#else
/** @brief Loop condition for single-pass do-while macros. */
#define GREATEST_WHILE_0 0
/**
 * @brief Conditional wrapper for assertions.
 * @param C Condition expression to evaluate.
 */
#define GREATEST_COND(C) (C)
#endif

/** @brief Major version number of greatest. */
#define GREATEST_VERSION_MAJOR 1
/** @brief Minor version number of greatest. */
#define GREATEST_VERSION_MINOR 5
/** @brief Patch version number of greatest. */
#define GREATEST_VERSION_PATCH 0

/* A unit testing system for C, contained in 1 file.
 * It doesn't use dynamic allocation by default or depend on anything
 * beyond ANSI C89.
 *
 * An up-to-date version can be found at:
 *     https://github.com/silentbicycle/greatest/
 */

/***********
 * Options *
 ***********/

/** @brief Default column width for non-verbose output. */
#ifndef GREATEST_DEFAULT_WIDTH
/** @brief Default wrap width in columns for dot progress output. */
#define GREATEST_DEFAULT_WIDTH 72
#endif

/** @brief FILE *, for test logging. */
#ifndef GREATEST_STDOUT
/** @brief Default output stream for test reports and progress. */
#define GREATEST_STDOUT stdout
#endif

/** @brief FILE *, for error logging. */
#ifndef GREATEST_STDERR
/** @brief Default error stream for internal diagnostic messages. */
#define GREATEST_STDERR stderr
#endif

/** @brief Remove GREATEST_ prefix from most commonly used symbols? */
#ifndef GREATEST_USE_ABBREVS
/** @brief Enable short unprefixed macro aliases by default. */
#define GREATEST_USE_ABBREVS 1
#endif

/**
 * @brief Make it possible to replace fprintf with another
 * function with the same interface.
 */
#ifndef GREATEST_FPRINTF
#if defined(_MSC_VER)
/** @brief Safe CRT formatted stream output function on MSVC. */
#define GREATEST_FPRINTF fprintf_s
#else
/** @brief Standard C89 formatted stream output function. */
#define GREATEST_FPRINTF fprintf
#endif
#endif

/**
 * @brief Make it possible to replace printf with another
 * function with the same interface.
 */
#ifndef GREATEST_PRINTF
#if defined(_MSC_VER)
/** @brief Safe CRT formatted console output function on MSVC. */
#define GREATEST_PRINTF printf_s
#else
/** @brief Standard C89 formatted console output function. */
#define GREATEST_PRINTF printf
#endif
#endif

#ifndef GREATEST_FFLUSH
/**
 * @brief Flush stream wrapper (overridable in tests).
 * @param STREAM Output FILE pointer to flush.
 */
#define GREATEST_FFLUSH(STREAM) fflush(STREAM)
#endif

#ifndef GREATEST_EXIT
/**
 * @brief Process termination wrapper (overridable in tests).
 * @param CODE Exit status code.
 */
#define GREATEST_EXIT(CODE) exit(CODE)
#endif

#ifndef GREATEST_ABORT
/** @brief Abnormal termination wrapper (overridable in tests). */
#define GREATEST_ABORT() abort()
#endif

#ifndef GREATEST_CLOCK
/** @brief Processor clock query wrapper (overridable in tests). */
#define GREATEST_CLOCK() clock()
#endif

#ifndef GREATEST_MALLOC
/**
 * @brief Heap allocation wrapper (overridable for OOM testing).
 * @param SZ Number of bytes to allocate.
 */
#define GREATEST_MALLOC(SZ) malloc(SZ)
#endif

#ifndef GREATEST_FREE
/**
 * @brief Heap deallocation wrapper (overridable for OOM testing).
 * @param PTR Pointer previously returned by GREATEST_MALLOC.
 */
#define GREATEST_FREE(PTR) free(PTR)
#endif

#if defined(_MSC_VER)
/**
 * @brief Safe CRT wrapper for memcpy.
 * @param DEST Destination buffer pointer.
 * @param DEST_SZ Destination buffer capacity in bytes.
 * @param SRC Source buffer pointer.
 * @param COUNT Number of bytes to copy.
 */
#define GREATEST_MEMCPY(DEST, DEST_SZ, SRC, COUNT)                             \
  memcpy_s((DEST), (DEST_SZ), (SRC), (COUNT))
#else
/**
 * @brief Standard C89 fallback for memcpy.
 * @param DEST Destination buffer pointer.
 * @param DEST_SZ Destination buffer capacity in bytes (unused on C89).
 * @param SRC Source buffer pointer.
 * @param COUNT Number of bytes to copy.
 */
#define GREATEST_MEMCPY(DEST, DEST_SZ, SRC, COUNT)                             \
  ((void)(DEST_SZ), memcpy((DEST), (SRC), (COUNT)))
#endif

/** @brief Floating point type, for ASSERT_IN_RANGE. */
#ifndef GREATEST_FLOAT
/** @brief Default floating-point type for range assertions. */
#define GREATEST_FLOAT double
/** @brief Printf format string for GREATEST_FLOAT. */
#define GREATEST_FLOAT_FMT "%g"
#endif

#if defined(_MSC_VER)
/** @brief Format specifier for signed int. */
#define GREATEST_INT_FMT "%d"
/** @brief Format specifier for unsigned int. */
#define GREATEST_UINT_FMT "%u"
/** @brief Format specifier for signed long. */
#define GREATEST_LONG_FMT "%ld"
/** @brief Format specifier for unsigned long. */
#define GREATEST_ULONG_FMT "%lu"
/** @brief Format specifier for signed 64-bit integer. */
#define GREATEST_INT64_FMT "%I64d"
/** @brief Format specifier for unsigned 64-bit integer. */
#define GREATEST_UINT64_FMT "%I64u"
/** @brief Format specifier for size_t. */
#define GREATEST_SIZE_FMT "%Iu"
#else
/** @brief Format specifier for signed int. */
#define GREATEST_INT_FMT "%d"
/** @brief Format specifier for unsigned int. */
#define GREATEST_UINT_FMT "%u"
/** @brief Format specifier for signed long. */
#define GREATEST_LONG_FMT "%ld"
/** @brief Format specifier for unsigned long. */
#define GREATEST_ULONG_FMT "%lu"
#if defined(__LP64__) || defined(_LP64)
/** @brief Format specifier for signed 64-bit integer on LP64 targets. */
#define GREATEST_INT64_FMT "%ld"
/** @brief Format specifier for unsigned 64-bit integer on LP64 targets. */
#define GREATEST_UINT64_FMT "%lu"
#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) ||            \
    defined(__WATCOMC__) || defined(__MINGW32__)
/** @brief Format specifier for signed 64-bit integer. */
#define GREATEST_INT64_FMT "%lld"
/** @brief Format specifier for unsigned 64-bit integer. */
#define GREATEST_UINT64_FMT "%llu"
#else
/** @brief Format specifier for widest ISO C89 signed integer. */
#define GREATEST_INT64_FMT "%ld"
/** @brief Format specifier for widest ISO C89 unsigned integer. */
#define GREATEST_UINT64_FMT "%lu"
#endif
/** @brief Format specifier for size_t. */
#define GREATEST_SIZE_FMT "%lu"
#endif

/** @brief Size of buffer for test name + optional '_' separator and suffix. */
#ifndef GREATEST_TESTNAME_BUF_SIZE
/** @brief Capacity in bytes of greatest_info.name_buf. */
#define GREATEST_TESTNAME_BUF_SIZE 128
#endif

/*********
 * Types *
 *********/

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

/** @brief Type for a suite function. */
typedef void greatest_suite_cb(void);

/**
 * @brief Type for setup callback. If non-NULL, this will be run
 * before each test case and passed the pointer to its additional data.
 * @param udata User-supplied context pointer.
 */
typedef void greatest_setup_cb(void *udata);

/**
 * @brief Type for teardown callback. If non-NULL, this will be run
 * after each test case and passed the pointer to its additional data.
 * @param udata User-supplied context pointer.
 */
typedef void greatest_teardown_cb(void *udata);

/**
 * @brief Type for an equality comparison between two pointers of the same type.
 * Should return non-0 if equal, otherwise 0.
 * UDATA is a closure value, passed through from ASSERT_EQUAL_T[m].
 * @param expd Pointer to expected value.
 * @param got Pointer to actual value.
 * @param udata User-supplied closure pointer.
 * @return Non-zero when values are equal, 0 otherwise.
 */
typedef int greatest_equal_cb(const void *expd, const void *got, void *udata);

/**
 * @brief Type for a callback that prints a value pointed to by T.
 * Return value has the same meaning as printf's.
 * UDATA is a closure value, passed through from ASSERT_EQUAL_T[m].
 * @param t Pointer to value to format.
 * @param udata User-supplied closure pointer.
 * @return Number of characters written, or negative on output error.
 */
typedef int greatest_printf_cb(const void *t, void *udata);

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
  GREATEST_FLAG_ABORT_ON_FAIL = 0x04
} greatest_flag_t;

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
};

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

  /** @brief PRNG state: 0 for suites, 1 for tests. */
  struct greatest_prng prng[2];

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
 * @return Null-terminated string name for the enum constant.
 */
typedef const char *greatest_enum_str_fun(int value);

/**
 * @brief General error enumeration with NO_DISCARD attached to the typedef
 * so every function returning greatest_err_t / enum greatest_err enforces
 * return-value inspection automatically.
 */
typedef enum NO_DISCARD greatest_err {
  /** @brief Operation succeeded. */
  GREATEST_ERR_SUCCESS = 0,
  /** @brief Operation failed. */
  GREATEST_ERR_FAILURE = 1,
  /** @brief Required pointer argument was NULL. */
  GREATEST_ERR_NULL_ARG = 2,
  /** @brief Dynamic memory allocation failed (out of memory). */
  GREATEST_ERR_OUT_OF_MEMORY = 3
} greatest_err_t;

/** @brief PASS/FAIL/SKIP result from a test. Used internally. */
typedef enum NO_DISCARD greatest_test_res {
  /** @brief Test passed. */
  GREATEST_TEST_RES_PASS = 0,
  /** @brief Test failed. */
  GREATEST_TEST_RES_FAIL = -1,
  /** @brief Test was skipped. */
  GREATEST_TEST_RES_SKIP = 1
} greatest_test_res;

/**********************
 * Exported functions *
 **********************/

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
greatest_err_t greatest_name_match(const char *name, const char *filter,
                                   int res_if_none, int *out_match);

/**
 * @brief Format test name and optional suffix into greatest_info.name_buf.
 * @param name Base test name string.
 */
void greatest_buffer_test_name(const char *name);

/**
 * @brief Internal pre-test hook that checks filters, shuffling, and runs setup.
 * @param name Name of the test being considered.
 * @param out_should_run Output flag set to 1 if test should run, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on invalid args.
 */
greatest_err_t greatest_test_pre(const char *name, int *out_should_run);

/**
 * @brief Record a passing test result into the active suite counters.
 */
void greatest_do_pass(void);

/**
 * @brief Record a failing test result into the active suite counters.
 */
void greatest_do_fail(void);

/**
 * @brief Record a skipped test result into the active suite counters.
 */
void greatest_do_skip(void);

/**
 * @brief Internal post-test hook that runs teardown and records test result.
 * @param res Result code from the test (pass, fail, or skip).
 */
void greatest_test_post(int res);

/**
 * @brief Print summary statistics for the most recently executed suite.
 */
void greatest_report_suite(void);

/**
 * @brief Accumulate suite totals into global counters and clear suite state.
 */
void greatest_update_counts_and_reset_suite(void);

/**
 * @brief Internal pre-suite hook checking suite filters and shuffling state.
 * @param suite_name Display name of the suite.
 * @param out_should_run Output flag set to 1 if suite should run, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or an error code on invalid args.
 */
greatest_err_t greatest_suite_pre(const char *suite_name, int *out_should_run);

/**
 * @brief Internal post-suite hook recording end time and reporting suite stats.
 */
void greatest_suite_post(void);

/**
 * @brief Execute a registered test suite callback if matched by active filters.
 * @param suite_cb Suite function pointer.
 * @param suite_name Name of the suite.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG on NULL.
 */
greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,
                                  const char *suite_name);

/**
 * @brief Internal helper for GREATEST_ASSERT_EQUAL_Tm.
 * @param expd Pointer to expected value.
 * @param got Pointer to actual value.
 * @param type_info Type comparison and print callbacks.
 * @param udata Arbitrary user closure data.
 * @param out_eq Output flag set to non-zero if equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_eq is
 * NULL, or GREATEST_ERR_FAILURE if a print callback fails.
 */
greatest_err_t greatest_do_assert_equal_t(const void *expd, const void *got,
                                          greatest_type_info *type_info,
                                          void *udata, int *out_eq);

/**
 * @brief Print CLI usage help banner to GREATEST_STDOUT.
 * @param name Program executable name (argv[0]).
 */
void greatest_usage(const char *name);

/**
 * @brief Parse command-line flags for the standalone greatest test runner.
 * @param argc Argument count from main().
 * @param argv Argument vector from main().
 */
void greatest_parse_options(int argc, char **argv);

/**
 * @brief Initialize first pass (counting pass) of PRNG shuffler.
 * @param id PRNG index (0 for suites, 1 for tests).
 */
void greatest_prng_init_first_pass(int id);

/**
 * @brief Initialize second pass (execution pass) of PRNG shuffler.
 * @param id PRNG index (0 for suites, 1 for tests).
 * @param seed Seed value for the linear congruential generator.
 * @param out_success Output flag set to 1 if initialized, 0 if count is 0.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_success
 * is NULL, or GREATEST_ERR_FAILURE if id is out of bounds.
 */
greatest_err_t greatest_prng_init_second_pass(int id, unsigned long seed,
                                              int *out_success);

/**
 * @brief Step the PRNG to the next valid index.
 * @param id PRNG index (0 for suites, 1 for tests).
 */
void greatest_prng_step(int id);

/**
 * @brief Register a setup callback to run before each test in the suite.
 * @param cb Setup callback function pointer.
 * @param udata User data pointer passed to callback.
 */
void GREATEST_SET_SETUP_CB(greatest_setup_cb *cb, void *udata);

/**
 * @brief Register a teardown callback to run after each test in the suite.
 * @param cb Teardown callback function pointer.
 * @param udata User data pointer passed to callback.
 */
void GREATEST_SET_TEARDOWN_CB(greatest_teardown_cb *cb, void *udata);

/**
 * @brief Initialize greatest global runner state.
 */
void GREATEST_INIT(void);

/**
 * @brief Print summary report of passes, failures, skips, and assertions.
 */
void GREATEST_PRINT_REPORT(void);

/**
 * @brief Check whether all executed tests passed (0 failures).
 * @param out_passed Output flag set to 1 if no failures occurred, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_passed is NULL.
 */
greatest_err_t greatest_all_passed(int *out_passed);

/**
 * @brief Set substring filter for suite names.
 * @param filter Suite name filter string.
 */
void greatest_set_suite_filter(const char *filter);

/**
 * @brief Set substring filter for test names.
 * @param filter Test name filter string.
 */
void greatest_set_test_filter(const char *filter);

/**
 * @brief Set substring exclusion filter for test names.
 * @param filter Test name exclusion string.
 */
void greatest_set_test_exclude(const char *filter);

/**
 * @brief Require exact name matches for suite and test filters.
 */
void greatest_set_exact_name_match(void);

/**
 * @brief Stop running further tests after the first failure.
 */
void greatest_stop_at_first_fail(void);

/**
 * @brief Call abort() immediately when a test fails.
 */
void greatest_abort_on_fail(void);

/**
 * @brief List matching tests without executing them.
 */
void greatest_list_only(void);

/**
 * @brief Copy overall pass, fail, skip, and assertion counts into report.
 * @param report Pointer to report structure to populate.
 */
void greatest_get_report(struct greatest_report_t *report);

/**
 * @brief Retrieve the current verbosity level.
 * @param out_verbosity Output pointer receiving the verbosity level.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if
 * out_verbosity is NULL.
 */
greatest_err_t greatest_get_verbosity(unsigned int *out_verbosity);

/**
 * @brief Set the runner verbosity level.
 * @param verbosity Verbosity level (0 for concise dots, >0 for verbose).
 */
void greatest_set_verbosity(unsigned int verbosity);

/**
 * @brief Enable a behavioral flag in greatest_info.
 * @param flag Flag bit to enable.
 */
void greatest_set_flag(greatest_flag_t flag);

/**
 * @brief Set a suffix to append to the next executed test's name.
 * @param suffix Null-terminated suffix string.
 */
void greatest_set_test_suffix(const char *suffix);

/**
 * @brief Dynamically allocate and zero-initialize an isolated greatest_run_info
 * state structure (useful for saving/restoring runner context off-stack).
 * @param out_info Output pointer receiving the allocated greatest_run_info.
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG if out_info is
 * NULL, or GREATEST_ERR_OUT_OF_MEMORY if allocation fails.
 */
greatest_err_t greatest_alloc_run_info(greatest_run_info **out_info);

/**
 * @brief Free a greatest_run_info instance allocated by
 * greatest_alloc_run_info().
 * @param info Pointer to greatest_run_info to release (safe if NULL).
 */
void greatest_free_run_info(greatest_run_info *info);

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
 * @brief Define a suite. (The duplication is intentional -- it eliminates
 * a warning from -Wmissing-declarations.)
 * @param NAME Identifier of the suite function.
 */
#define GREATEST_SUITE(NAME)                                                   \
  void NAME(void);                                                             \
  void NAME(void)

/**
 * @brief Declare a suite, provided by another compilation unit.
 * @param NAME Identifier of the external suite function.
 */
#define GREATEST_SUITE_EXTERN(NAME) void NAME(void)

/**
 * @brief Start defining a test function.
 * The arguments are not included, to allow parametric testing.
 */
#define GREATEST_TEST static greatest_test_res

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
    if (greatest_test_pre(#TEST, &greatest_should_run) ==                      \
            GREATEST_ERR_SUCCESS &&                                            \
        greatest_should_run == 1) {                                            \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST();                                                          \
      }                                                                        \
      greatest_test_post(res);                                                 \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Ignore a test, don't warn about it being unused.
 * @param TEST Identifier of the test function to reference without running.
 */
#define GREATEST_IGNORE_TEST(TEST) (void)TEST

/**
 * @brief Run a test in the current suite with one void * argument,
 * which can be a pointer to a struct with multiple arguments.
 * @param TEST Identifier of the single-argument test function.
 * @param ENV Closure argument passed to TEST.
 */
#define GREATEST_RUN_TEST1(TEST, ENV)                                          \
  do {                                                                         \
    int greatest_should_run = 0;                                               \
    if (greatest_test_pre(#TEST, &greatest_should_run) ==                      \
            GREATEST_ERR_SUCCESS &&                                            \
        greatest_should_run == 1) {                                            \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST(ENV);                                                       \
      }                                                                        \
      greatest_test_post(res);                                                 \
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
    if (greatest_test_pre(#TEST, &greatest_should_run) ==                      \
            GREATEST_ERR_SUCCESS &&                                            \
        greatest_should_run == 1) {                                            \
      greatest_test_res res = GREATEST_SAVE_CONTEXT();                         \
      if (res == GREATEST_TEST_RES_PASS) {                                     \
        res = TEST(__VA_ARGS__);                                               \
      }                                                                        \
      greatest_test_post(res);                                                 \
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
 * @brief Omit stringified `#COND` and `#EXP` assertion expression literals
 * when 1 (enabled automatically on 16-bit real-mode OpenWatcom MS-DOS targets
 * to keep multi-file suites within the 64 KiB `CONST`/`DGROUP` limit).
 */
#ifndef GREATEST_COMPACT_ASSERT_STRINGS
#if defined(__WATCOMC__) && (defined(__I86__) || defined(_M_I86))
/** @brief Compact assertion string mode enabled for 16-bit DOS `DGROUP`. */
#define GREATEST_COMPACT_ASSERT_STRINGS 1
#else
/** @brief Compact assertion string mode disabled by default. */
#define GREATEST_COMPACT_ASSERT_STRINGS 0
#endif
#endif

/** @brief Pass the current test without a custom message. */
#define GREATEST_PASS() GREATEST_PASSm(NULL)
/** @brief Fail the current test without a custom message. */
#define GREATEST_FAIL() GREATEST_FAILm(NULL)
/** @brief Skip the current test without a custom message. */
#define GREATEST_SKIP() GREATEST_SKIPm(NULL)

#if GREATEST_COMPACT_ASSERT_STRINGS
/**
 * @brief Assert condition is true (compact 16-bit `DGROUP` form).
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_ASSERT(COND) GREATEST_ASSERTm(NULL, COND)
/**
 * @brief Assert condition or longjmp on failure (compact 16-bit `DGROUP` form).
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_ASSERT_OR_LONGJMP(COND) GREATEST_ASSERT_OR_LONGJMPm(NULL, COND)
/**
 * @brief Assert condition is false (compact 16-bit `DGROUP` form).
 * @param COND Boolean expression expected to evaluate to zero.
 */
#define GREATEST_ASSERT_FALSE(COND) GREATEST_ASSERT_FALSEm(NULL, COND)
/**
 * @brief Assert EXP == GOT (compact 16-bit `DGROUP` form).
 * @param EXP Expected value.
 * @param GOT Actual value.
 */
#define GREATEST_ASSERT_EQ(EXP, GOT) GREATEST_ASSERT_EQm(NULL, EXP, GOT)
/**
 * @brief Assert EXP != GOT (compact 16-bit `DGROUP` form).
 * @param EXP Value not expected.
 * @param GOT Actual value.
 */
#define GREATEST_ASSERT_NEQ(EXP, GOT) GREATEST_ASSERT_NEQm(NULL, EXP, GOT)
/**
 * @brief Assert EXP > GOT (compact 16-bit `DGROUP` form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_GT(EXP, GOT) GREATEST_ASSERT_GTm(NULL, EXP, GOT)
/**
 * @brief Assert EXP >= GOT (compact 16-bit `DGROUP` form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_GTE(EXP, GOT) GREATEST_ASSERT_GTEm(NULL, EXP, GOT)
/**
 * @brief Assert EXP < GOT (compact 16-bit `DGROUP` form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_LT(EXP, GOT) GREATEST_ASSERT_LTm(NULL, EXP, GOT)
/**
 * @brief Assert EXP <= GOT (compact 16-bit `DGROUP` form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_LTE(EXP, GOT) GREATEST_ASSERT_LTEm(NULL, EXP, GOT)
/**
 * @brief Assert EXP == GOT formatted with FMT (compact 16-bit `DGROUP` form).
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string for EXP and GOT.
 */
#define GREATEST_ASSERT_EQ_FMT(EXP, GOT, FMT)                                  \
  GREATEST_ASSERT_EQ_FMTm(NULL, EXP, GOT, FMT)
/**
 * @brief Assert GOT within EXP +/- TOL (compact 16-bit `DGROUP` form).
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Allowed tolerance.
 */
#define GREATEST_ASSERT_IN_RANGE(EXP, GOT, TOL)                                \
  GREATEST_ASSERT_IN_RANGEm(NULL, EXP, GOT, TOL)
/**
 * @brief Assert type-specific equality (compact 16-bit `DGROUP` form).
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_ASSERT_EQUAL_T(EXP, GOT, TYPE_INFO, UDATA)                    \
  GREATEST_ASSERT_EQUAL_Tm(NULL, EXP, GOT, TYPE_INFO, UDATA)
/**
 * @brief Assert C string equality (compact 16-bit `DGROUP` form).
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_ASSERT_STR_EQ(EXP, GOT) GREATEST_ASSERT_STR_EQm(NULL, EXP, GOT)
/**
 * @brief Assert bounded C string equality (compact 16-bit `DGROUP` form).
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum number of bytes to compare.
 */
#define GREATEST_ASSERT_STRN_EQ(EXP, GOT, SIZE)                                \
  GREATEST_ASSERT_STRN_EQm(NULL, EXP, GOT, SIZE)
/**
 * @brief Assert raw memory equality (compact 16-bit `DGROUP` form).
 * @param EXP Pointer to expected byte buffer.
 * @param GOT Pointer to actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_ASSERT_MEM_EQ(EXP, GOT, SIZE)                                 \
  GREATEST_ASSERT_MEM_EQm(NULL, EXP, GOT, SIZE)
/**
 * @brief Assert enum equality printing names (compact 16-bit `DGROUP` form).
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Function converting enum int values to strings.
 */
#define GREATEST_ASSERT_ENUM_EQ(EXP, GOT, ENUM_STR)                            \
  GREATEST_ASSERT_ENUM_EQm(NULL, EXP, GOT, ENUM_STR)
#else
/**
 * @brief Assert condition is true.
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_ASSERT(COND) GREATEST_ASSERTm(#COND, COND)
/**
 * @brief Assert condition is true or longjmp out of test on failure.
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_ASSERT_OR_LONGJMP(COND)                                       \
  GREATEST_ASSERT_OR_LONGJMPm(#COND, COND)
/**
 * @brief Assert condition is false.
 * @param COND Boolean expression expected to evaluate to zero.
 */
#define GREATEST_ASSERT_FALSE(COND) GREATEST_ASSERT_FALSEm(#COND, COND)
/**
 * @brief Assert EXP == GOT.
 * @param EXP Expected value.
 * @param GOT Actual value.
 */
#define GREATEST_ASSERT_EQ(EXP, GOT)                                           \
  GREATEST_ASSERT_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert EXP != GOT.
 * @param EXP Value not expected.
 * @param GOT Actual value.
 */
#define GREATEST_ASSERT_NEQ(EXP, GOT)                                          \
  GREATEST_ASSERT_NEQm(#EXP " == " #GOT, EXP, GOT)
/**
 * @brief Assert EXP > GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_GT(EXP, GOT)                                           \
  GREATEST_ASSERT_GTm(#EXP " <= " #GOT, EXP, GOT)
/**
 * @brief Assert EXP >= GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_GTE(EXP, GOT)                                          \
  GREATEST_ASSERT_GTEm(#EXP " < " #GOT, EXP, GOT)
/**
 * @brief Assert EXP < GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_LT(EXP, GOT)                                           \
  GREATEST_ASSERT_LTm(#EXP " >= " #GOT, EXP, GOT)
/**
 * @brief Assert EXP <= GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_ASSERT_LTE(EXP, GOT)                                          \
  GREATEST_ASSERT_LTEm(#EXP " > " #GOT, EXP, GOT)
/**
 * @brief Assert EXP == GOT, formatting mismatch values with FMT.
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string for EXP and GOT.
 */
#define GREATEST_ASSERT_EQ_FMT(EXP, GOT, FMT)                                  \
  GREATEST_ASSERT_EQ_FMTm(#EXP " != " #GOT, EXP, GOT, FMT)
/**
 * @brief Assert GOT is within EXP +/- TOL.
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Allowed tolerance.
 */
#define GREATEST_ASSERT_IN_RANGE(EXP, GOT, TOL)                                \
  GREATEST_ASSERT_IN_RANGEm(#EXP " != " #GOT " +/- " #TOL, EXP, GOT, TOL)
/**
 * @brief Assert equality using callbacks in TYPE_INFO.
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_ASSERT_EQUAL_T(EXP, GOT, TYPE_INFO, UDATA)                    \
  GREATEST_ASSERT_EQUAL_Tm(#EXP " != " #GOT, EXP, GOT, TYPE_INFO, UDATA)
/**
 * @brief Assert null-terminated C strings EXP and GOT are equal.
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_ASSERT_STR_EQ(EXP, GOT)                                       \
  GREATEST_ASSERT_STR_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert first SIZE bytes of C strings EXP and GOT are equal.
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum number of bytes to compare.
 */
#define GREATEST_ASSERT_STRN_EQ(EXP, GOT, SIZE)                                \
  GREATEST_ASSERT_STRN_EQm(#EXP " != " #GOT, EXP, GOT, SIZE)
/**
 * @brief Assert SIZE bytes of memory at EXP and GOT are equal.
 * @param EXP Pointer to expected byte buffer.
 * @param GOT Pointer to actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_ASSERT_MEM_EQ(EXP, GOT, SIZE)                                 \
  GREATEST_ASSERT_MEM_EQm(#EXP " != " #GOT, EXP, GOT, SIZE)
/**
 * @brief Assert enum values EXP and GOT are equal, printing names via ENUM_STR.
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Function converting enum int values to strings.
 */
#define GREATEST_ASSERT_ENUM_EQ(EXP, GOT, ENUM_STR)                            \
  GREATEST_ASSERT_ENUM_EQm(#EXP " != " #GOT, EXP, GOT, ENUM_STR)
#endif

/* The following forms take an additional message argument first,
 * to be displayed by the test runner. */

/**
 * @brief Fail if a condition is not true, with message.
 * @param MSG Custom failure message string (or NULL).
 * @param COND Boolean condition expected to be true.
 */
#define GREATEST_ASSERTm(MSG, COND)                                            \
  do {                                                                         \
    greatest_info.assertions++;                                                \
    if (GREATEST_COND(!(COND))) {                                              \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if a condition is not true, longjmping out of test.
 * @param MSG Custom failure message string (or NULL).
 * @param COND Boolean condition expected to be true.
 */
#define GREATEST_ASSERT_OR_LONGJMPm(MSG, COND)                                 \
  do {                                                                         \
    volatile int greatest_jmp_fail = !(COND);                                  \
    greatest_info.assertions++;                                                \
    if (greatest_jmp_fail) {                                                   \
      GREATEST_FAIL_WITH_LONGJMPm(MSG);                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if a condition is not false, with message.
 * @param MSG Custom failure message string (or NULL).
 * @param COND Boolean condition expected to be false.
 */
#define GREATEST_ASSERT_FALSEm(MSG, COND)                                      \
  do {                                                                         \
    greatest_info.assertions++;                                                \
    if (GREATEST_COND(COND)) {                                                 \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Internal macro for relational assertions.
 * @param REL Binary relational operator token (==, !=, >, >=, <, <=).
 * @param MSG Custom failure message string (or NULL).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST__REL(REL, MSG, EXP, GOT)                                      \
  do {                                                                         \
    greatest_info.assertions++;                                                \
    if (GREATEST_COND(!((EXP)REL(GOT)))) {                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if E != G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Expected value.
 * @param G Actual value.
 */
#define GREATEST_ASSERT_EQm(MSG, E, G) GREATEST__REL(==, MSG, E, G)

/**
 * @brief Fail if E == G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Unexpected value.
 * @param G Actual value.
 */
#define GREATEST_ASSERT_NEQm(MSG, E, G) GREATEST__REL(!=, MSG, E, G)

/**
 * @brief Fail if E <= G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_ASSERT_GTm(MSG, E, G) GREATEST__REL(>, MSG, E, G)

/**
 * @brief Fail if E < G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_ASSERT_GTEm(MSG, E, G) GREATEST__REL(>=, MSG, E, G)

/**
 * @brief Fail if E >= G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_ASSERT_LTm(MSG, E, G) GREATEST__REL(<, MSG, E, G)

/**
 * @brief Fail if E > G, with custom message.
 * @param MSG Custom failure message string.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_ASSERT_LTEm(MSG, E, G) GREATEST__REL(<=, MSG, E, G)

/**
 * @brief Fail if EXP != GOT (equality comparison by ==), printing formatted
 * values. Warning: FMT, EXP, and GOT will be evaluated more than once on
 * failure.
 * @param MSG Custom failure message string.
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string.
 */
#define GREATEST_ASSERT_EQ_FMTm(MSG, EXP, GOT, FMT)                            \
  do {                                                                         \
    volatile int greatest_not_eq = ((EXP) != (GOT));                           \
    greatest_info.assertions++;                                                \
    if (greatest_not_eq) {                                                     \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ");                       \
      GREATEST_FPRINTF(GREATEST_STDOUT, FMT, EXP);                             \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");                       \
      GREATEST_FPRINTF(GREATEST_STDOUT, FMT, GOT);                             \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                                 \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if EXP is not equal to GOT, printing enum IDs via ENUM_STR.
 * @param MSG Custom failure message string.
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Function converting enum int values to strings.
 */
#define GREATEST_ASSERT_ENUM_EQm(MSG, EXP, GOT, ENUM_STR)                      \
  do {                                                                         \
    int greatest_EXP = (int)(EXP);                                             \
    int greatest_GOT = (int)(GOT);                                             \
    volatile int greatest_enum_neq = (greatest_EXP != greatest_GOT);           \
    greatest_enum_str_fun *greatest_ENUM_STR = ENUM_STR;                       \
    greatest_info.assertions++;                                                \
    if (greatest_enum_neq) {                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s",                      \
                       greatest_ENUM_STR(greatest_EXP));                       \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: %s\n",                    \
                       greatest_ENUM_STR(greatest_GOT));                       \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if GOT not in range of EXP +|- TOL.
 * @param MSG Custom failure message string.
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Allowed tolerance.
 */
#define GREATEST_ASSERT_IN_RANGEm(MSG, EXP, GOT, TOL)                          \
  do {                                                                         \
    GREATEST_FLOAT greatest_EXP = (EXP);                                       \
    GREATEST_FLOAT greatest_GOT = (GOT);                                       \
    GREATEST_FLOAT greatest_TOL = (TOL);                                       \
    volatile int greatest_out_of_range =                                       \
        ((greatest_EXP > greatest_GOT &&                                       \
          greatest_EXP - greatest_GOT > greatest_TOL) ||                       \
         (greatest_EXP < greatest_GOT &&                                       \
          greatest_GOT - greatest_EXP > greatest_TOL));                        \
    greatest_info.assertions++;                                                \
    if (greatest_out_of_range) {                                               \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: " GREATEST_FLOAT_FMT                       \
                       " +/- " GREATEST_FLOAT_FMT                              \
                       "\n     Got: " GREATEST_FLOAT_FMT "\n",                 \
                       greatest_EXP, greatest_TOL, greatest_GOT);              \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if EXP is not equal to GOT, according to strcmp.
 * @param MSG Custom failure message string.
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_ASSERT_STR_EQm(MSG, EXP, GOT)                                 \
  do {                                                                         \
    GREATEST_ASSERT_EQUAL_Tm(MSG, EXP, GOT, &greatest_type_info_string, NULL); \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if EXP is not equal to GOT, according to strncmp.
 * @param MSG Custom failure message string.
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum number of bytes to compare.
 */
#define GREATEST_ASSERT_STRN_EQm(MSG, EXP, GOT, SIZE)                          \
  do {                                                                         \
    size_t size = SIZE;                                                        \
    GREATEST_ASSERT_EQUAL_Tm(MSG, EXP, GOT, &greatest_type_info_string,        \
                             &size);                                           \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if EXP is not equal to GOT, according to memcmp.
 * @param MSG Custom failure message string.
 * @param EXP Pointer to expected byte buffer.
 * @param GOT Pointer to actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_ASSERT_MEM_EQm(MSG, EXP, GOT, SIZE)                           \
  do {                                                                         \
    greatest_memory_cmp_env env;                                               \
    env.exp = (const unsigned char *)EXP;                                      \
    env.got = (const unsigned char *)GOT;                                      \
    env.size = SIZE;                                                           \
    GREATEST_ASSERT_EQUAL_Tm(MSG, env.exp, env.got,                            \
                             &greatest_type_info_memory, &env);                \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if EXP is not equal to GOT, according to a comparison
 * callback in TYPE_INFO. If they are not equal, optionally use a
 * print callback in TYPE_INFO to print them.
 * @param MSG Custom failure message string.
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_ASSERT_EQUAL_Tm(MSG, EXP, GOT, TYPE_INFO, UDATA)              \
  do {                                                                         \
    greatest_type_info *type_info = (TYPE_INFO);                               \
    int greatest_eq = 0;                                                       \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_equal_t(EXP, GOT, type_info, UDATA,                 \
                                   &greatest_eq) != GREATEST_ERR_SUCCESS ||    \
        !greatest_eq) {                                                        \
      if (type_info == NULL || type_info->equal == NULL) {                     \
        GREATEST_FAILm("type_info->equal callback missing!");                  \
      } else {                                                                 \
        GREATEST_FAILm(MSG);                                                   \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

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
  return (greatest_info.fail_file = __FILE__,                                  \
          greatest_info.fail_line = (unsigned int)__LINE__,                    \
          greatest_info.msg = (MSG),                                           \
          (GREATEST_ABORT_ON_FAIL() ? GREATEST_ABORT() : (void)0),             \
          GREATEST_TEST_RES_FAIL)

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

/**
 * @brief Check the result of a subfunction using ASSERT, etc.
 * @param RES Expression returning greatest_test_res.
 */
#define GREATEST_CHECK_CALL(RES)                                               \
  do {                                                                         \
    greatest_test_res greatest_RES = RES;                                      \
    if (greatest_RES != GREATEST_TEST_RES_PASS) {                              \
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
  if (NAME == (clock_t) - 1) {                                                 \
    GREATEST_FPRINTF(GREATEST_STDOUT, "clock error: %s\n", #NAME);             \
    GREATEST_EXIT(EXIT_FAILURE);                                               \
  }

/**
 * @brief Format elapsed ticks and seconds between two clock_t timestamps.
 * @param C1 Start timestamp.
 * @param C2 End timestamp.
 */
#define GREATEST_CLOCK_DIFF(C1, C2)                                            \
  GREATEST_FPRINTF(GREATEST_STDOUT,                                            \
                   " (" GREATEST_ULONG_FMT " ticks, %.3f sec)",                \
                   (unsigned long)(C2) - (unsigned long)(C1),                  \
                   (double)((C2) - (C1)) / (1.0 * (double)CLOCKS_PER_SEC))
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
#define GREATEST_CLOCK_DIFF(UNUSED1, UNUSED2)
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
    greatest_prng_init_first_pass(ID);                                         \
    do {                                                                       \
      prng->count = 0;                                                         \
      if (prng->initialized) {                                                 \
        greatest_prng_step(ID);                                                \
      }                                                                        \
      BODY;                                                                    \
      if (!prng->initialized) {                                                \
        int greatest_prng_success = 0;                                         \
        if (greatest_prng_init_second_pass(ID, (unsigned long)(SD),            \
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

#if defined(GREATEST_IMPLEMENTATION)

/**
 * @brief Compare two strings using strcmp (or strncmp if udata points to
 * size_t).
 * @param expd Expected string pointer.
 * @param got Actual string pointer.
 * @param udata Optional pointer to size_t byte bound, or NULL.
 * @return Non-zero when equal, 0 otherwise.
 */
static int greatest_string_equal_cb(const void *expd, const void *got,
                                    void *udata) {
  size_t *size = (size_t *)udata;
  if (expd == NULL || got == NULL) {
    return expd == got;
  }
  return (size != NULL
              ? (0 == strncmp((const char *)expd, (const char *)got, *size))
              : (0 == strcmp((const char *)expd, (const char *)got)));
}

/**
 * @brief Print a C string value to GREATEST_STDOUT.
 * @param t Pointer to null-terminated string (or NULL).
 * @param udata Unused closure pointer.
 * @return Number of characters written, or negative on error.
 */
static int greatest_string_printf_cb(const void *t, void *udata) {
  (void)udata;
  return GREATEST_FPRINTF(GREATEST_STDOUT, "%s",
                          t != NULL ? (const char *)t : "(null)");
}

/**
 * @brief Compare two raw byte buffers using greatest_memory_cmp_env.
 * @param expd Expected byte buffer pointer.
 * @param got Actual byte buffer pointer.
 * @param udata Pointer to greatest_memory_cmp_env specifying comparison length.
 * @return Non-zero when buffers match, 0 otherwise.
 */
static int greatest_memory_equal_cb(const void *expd, const void *got,
                                    void *udata) {
  greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;
  if (env == NULL) {
    return 0;
  }
  if (env->size == 0) {
    return 1;
  }
  if (expd == NULL || got == NULL) {
    return expd == got;
  }
  return (0 == memcmp(expd, got, env->size));
}

/**
 * @brief Print a formatted hexdump of memory with differing bytes highlighted.
 * @param t Pointer to byte buffer to dump.
 * @param udata Pointer to greatest_memory_cmp_env containing exp, got, and
 * size.
 * @return Total number of characters written.
 */
static int greatest_memory_printf_cb(const void *t, void *udata) {
  greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;
  const unsigned char *buf = (const unsigned char *)t;
  unsigned char diff_mark = ' ';
  FILE *out = GREATEST_STDOUT;
  size_t i = 0;
  size_t line_i = 0;
  size_t line_len = 0;
  int len = 0;
  if (env == NULL || buf == NULL || env->exp == NULL || env->got == NULL) {
    return -1;
  }
  for (i = 0; i < env->size; i += line_len) {
    diff_mark = ' ';
    line_len = env->size - i;
    if (line_len > 16) {
      line_len = 16;
    }
    for (line_i = i; line_i < i + line_len; line_i++) {
      if (env->exp[line_i] != env->got[line_i]) {
        diff_mark = 'X';
      }
    }
    len += GREATEST_FPRINTF(out, "\n%04x %c ", (unsigned int)i, diff_mark);
    for (line_i = i; line_i < i + line_len; line_i++) {
      int m = env->exp[line_i] == env->got[line_i];
      len += GREATEST_FPRINTF(out, "%02x%c", buf[line_i], m ? ' ' : '<');
    }
    for (line_i = 0; line_i < 16 - line_len; line_i++) {
      len += GREATEST_FPRINTF(out, "   ");
    }
    GREATEST_FPRINTF(out, " ");
    for (line_i = i; line_i < i + line_len; line_i++) {
      unsigned char c = buf[line_i];
      len += GREATEST_FPRINTF(out, "%c",
                              (c >= 0x20U && c <= 0x7eU) ? (int)c : '.');
    }
  }
  len += GREATEST_FPRINTF(out, "\n");
  return len;
}

greatest_err_t greatest_name_match(const char *name, const char *filter,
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
  filter_len = filter != NULL ? strlen(filter) : 0;
  if (filter_len == 0) {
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

void greatest_buffer_test_name(const char *name) {
  struct greatest_run_info *g = &greatest_info;
  size_t len = 0;
  size_t size = sizeof(g->name_buf);
  size_t suffix_len = 0;
  memset(g->name_buf, 0x00, size);
  if (name == NULL) {
    return;
  }
  len = strlen(name);
  if (len >= size) {
    len = size - 1;
  }
  GREATEST_MEMCPY(g->name_buf, size, name, len);
  if (g->name_suffix != NULL && (len + 1 < size)) {
    g->name_buf[len] = '_';
    suffix_len = strlen(g->name_suffix);
    if (len + 1 + suffix_len >= size) {
      suffix_len = size - (len + 1) - 1;
    }
    GREATEST_MEMCPY(&g->name_buf[len + 1], size - (len + 1), g->name_suffix,
                    suffix_len);
  }
}

greatest_err_t greatest_test_pre(const char *name, int *out_should_run) {
  struct greatest_run_info *g = &greatest_info;
  int match_filter = 0;
  int match_exclude = 0;
  int match = 0;
  greatest_err_t rc;
  if (out_should_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_should_run = 0;
  greatest_buffer_test_name(name);
  rc = greatest_name_match(name != NULL ? g->name_buf : NULL, g->test_filter, 1,
                           &match_filter);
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
      GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", g->name_buf);
    }
    goto clear;
  }
  if (match && (!GREATEST_FIRST_FAIL() || g->suite.failed == 0)) {
    struct greatest_prng *p = &g->prng[1];
    if (p->random_order) {
      p->count++;
      if (!p->initialized || ((p->count - 1) != p->state)) {
        goto clear;
      }
    }
    if (g->running_test) {
      GREATEST_FPRINTF(GREATEST_STDERR,
                       "Error: Test run inside another test.\n");
      return GREATEST_ERR_SUCCESS;
    }
    GREATEST_SET_TIME(g->suite.pre_test);
    if (g->setup != NULL) {
      g->setup(g->setup_udata);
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

void greatest_do_pass(void) {
  struct greatest_run_info *g = &greatest_info;
  if (GREATEST_IS_VERBOSE()) {
    GREATEST_FPRINTF(GREATEST_STDOUT, "PASS %s: %s", g->name_buf,
                     g->msg != NULL ? g->msg : "");
  } else {
    GREATEST_FPRINTF(GREATEST_STDOUT, ".");
  }
  g->suite.passed++;
}

void greatest_do_fail(void) {
  struct greatest_run_info *g = &greatest_info;
  if (GREATEST_IS_VERBOSE()) {
    GREATEST_FPRINTF(GREATEST_STDOUT, "FAIL %s: %s (%s:" GREATEST_UINT_FMT ")",
                     g->name_buf, g->msg != NULL ? g->msg : "",
                     g->fail_file != NULL ? g->fail_file : "?", g->fail_line);
  } else {
    GREATEST_FPRINTF(GREATEST_STDOUT, "F");
    g->col++;
    if (g->col != 0) {
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");
      g->col = 0;
    }
    GREATEST_FPRINTF(GREATEST_STDOUT,
                     "FAIL %s: %s (%s:" GREATEST_UINT_FMT ")\n", g->name_buf,
                     g->msg != NULL ? g->msg : "",
                     g->fail_file != NULL ? g->fail_file : "?", g->fail_line);
  }
  g->suite.failed++;
}

void greatest_do_skip(void) {
  struct greatest_run_info *g = &greatest_info;
  if (GREATEST_IS_VERBOSE()) {
    GREATEST_FPRINTF(GREATEST_STDOUT, "SKIP %s: %s", g->name_buf,
                     g->msg != NULL ? g->msg : "");
  } else {
    GREATEST_FPRINTF(GREATEST_STDOUT, "s");
  }
  g->suite.skipped++;
}

void greatest_test_post(int res) {
  GREATEST_SET_TIME(greatest_info.suite.post_test);
  if (greatest_info.teardown != NULL) {
    void *udata = greatest_info.teardown_udata;
    greatest_info.teardown(udata);
  }

  greatest_info.running_test = 0;
  if (res <= GREATEST_TEST_RES_FAIL) {
    greatest_do_fail();
  } else if (res >= GREATEST_TEST_RES_SKIP) {
    greatest_do_skip();
  } else {
    greatest_do_pass();
  }
  greatest_info.name_suffix = NULL;
  greatest_info.suite.tests_run++;
  greatest_info.col++;
  if (GREATEST_IS_VERBOSE()) {
    GREATEST_CLOCK_DIFF(greatest_info.suite.pre_test,
                        greatest_info.suite.post_test);
    GREATEST_FPRINTF(GREATEST_STDOUT, "\n");
  } else if (greatest_info.width > 0 &&
             greatest_info.col % greatest_info.width == 0) {
    GREATEST_FPRINTF(GREATEST_STDOUT, "\n");
    greatest_info.col = 0;
  }
  GREATEST_FFLUSH(GREATEST_STDOUT);
}

void greatest_report_suite(void) {
  if (greatest_info.suite.tests_run > 0) {
    GREATEST_FPRINTF(GREATEST_STDOUT,
                     "\n" GREATEST_UINT_FMT " test%s - " GREATEST_UINT_FMT
                     " passed, " GREATEST_UINT_FMT " failed, " GREATEST_UINT_FMT
                     " skipped",
                     greatest_info.suite.tests_run,
                     greatest_info.suite.tests_run == 1 ? "" : "s",
                     greatest_info.suite.passed, greatest_info.suite.failed,
                     greatest_info.suite.skipped);
    GREATEST_CLOCK_DIFF(greatest_info.suite.pre_suite,
                        greatest_info.suite.post_suite);
    GREATEST_FPRINTF(GREATEST_STDOUT, "\n");
  }
}

void greatest_update_counts_and_reset_suite(void) {
  greatest_info.setup = NULL;
  greatest_info.setup_udata = NULL;
  greatest_info.teardown = NULL;
  greatest_info.teardown_udata = NULL;
  greatest_info.passed += greatest_info.suite.passed;
  greatest_info.failed += greatest_info.suite.failed;
  greatest_info.skipped += greatest_info.suite.skipped;
  greatest_info.tests_run += greatest_info.suite.tests_run;
  memset(&greatest_info.suite, 0, sizeof(greatest_info.suite));
  greatest_info.col = 0;
}

greatest_err_t greatest_suite_pre(const char *suite_name, int *out_should_run) {
  struct greatest_prng *p = &greatest_info.prng[0];
  int match = 0;
  greatest_err_t rc;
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
    if (!p->initialized || ((p->count - 1) != p->state)) {
      return GREATEST_ERR_SUCCESS;
    }
  }
  p->count_run++;
  greatest_update_counts_and_reset_suite();
  GREATEST_FPRINTF(GREATEST_STDOUT, "\n* Suite %s:\n", suite_name);
  GREATEST_SET_TIME(greatest_info.suite.pre_suite);
  *out_should_run = 1;
  return GREATEST_ERR_SUCCESS;
}

void greatest_suite_post(void) {
  GREATEST_SET_TIME(greatest_info.suite.post_suite);
  greatest_report_suite();
}

greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,
                                  const char *suite_name) {
  int greatest_should_run = 0;
  greatest_err_t rc;
  if (suite_cb == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  rc = greatest_suite_pre(suite_name, &greatest_should_run);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (greatest_should_run) {
    suite_cb();
    greatest_suite_post();
  }
  return GREATEST_ERR_SUCCESS;
}

greatest_err_t greatest_do_assert_equal_t(const void *expd, const void *got,
                                          greatest_type_info *type_info,
                                          void *udata, int *out_eq) {
  int eq = 0;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (type_info == NULL || type_info->equal == NULL) {
    return GREATEST_ERR_SUCCESS;
  }
  eq = type_info->equal(expd, got, udata);
  if (!eq) {
    if (type_info->print != NULL) {
      GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ");
      if (type_info->print(expd, udata) < 0) {
        return GREATEST_ERR_FAILURE;
      }
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");
      if (type_info->print(got, udata) < 0) {
        return GREATEST_ERR_FAILURE;
      }
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

void greatest_usage(const char *name) {
  GREATEST_FPRINTF(GREATEST_STDOUT,
                   "Usage: %s [-hlfavex] [-s SUITE] [-t TEST] [-x EXCLUDE]\n"
                   "  -h, --help  print this Help\n"
                   "  -l          List suites and tests, then exit (dry run)\n"
                   "  -f          Stop runner after first failure\n"
                   "  -a          Abort on first failure (implies -f)\n"
                   "  -v          Verbose output\n"
                   "  -s SUITE    only run suites containing substring SUITE\n"
                   "  -t TEST     only run tests containing substring TEST\n"
                   "  -e          only run exact name match for -s or -t\n"
                   "  -x EXCLUDE  exclude tests containing substring EXCLUDE\n",
                   name != NULL ? name : "test");
}

void greatest_parse_options(int argc, char **argv) {
  int i = 0;
  if (argv == NULL) {
    return;
  }
  for (i = 1; i < argc; i++) {
    if (argv[i] != NULL && argv[i][0] == '-') {
      char f = argv[i][1];
      if ((f == 's' || f == 't' || f == 'x') && argc <= i + 1) {
        greatest_usage(argv[0]);
        GREATEST_EXIT(EXIT_FAILURE);
      }
      switch (f) {
      case 's':
        greatest_set_suite_filter(argv[i + 1]);
        i++;
        break;
      case 't':
        greatest_set_test_filter(argv[i + 1]);
        i++;
        break;
      case 'x':
        greatest_set_test_exclude(argv[i + 1]);
        i++;
        break;
      case 'e':
        greatest_set_exact_name_match();
        break;
      case 'f':
        greatest_stop_at_first_fail();
        break;
      case 'a':
        greatest_abort_on_fail();
        break;
      case 'l':
        greatest_list_only();
        break;
      case 'v':
        greatest_info.verbosity++;
        break;
      case 'h':
        greatest_usage(argv[0]);
        GREATEST_EXIT(EXIT_SUCCESS);
        break;
      default:
      case '-':
        if (0 == strncmp("--help", argv[i], 6)) {
          greatest_usage(argv[0]);
          GREATEST_EXIT(EXIT_SUCCESS);
        } else if (0 == strcmp("--", argv[i])) {
          return;
        }
        GREATEST_FPRINTF(GREATEST_STDOUT, "Unknown argument '%s'\n", argv[i]);
        greatest_usage(argv[0]);
        GREATEST_EXIT(EXIT_FAILURE);
      }
    }
  }
}

greatest_err_t greatest_all_passed(int *out_passed) {
  if (out_passed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_passed = (greatest_info.failed == 0);
  return GREATEST_ERR_SUCCESS;
}

void greatest_set_test_filter(const char *filter) {
  greatest_info.test_filter = filter;
}

void greatest_set_test_exclude(const char *filter) {
  greatest_info.test_exclude = filter;
}

void greatest_set_suite_filter(const char *filter) {
  greatest_info.suite_filter = filter;
}

void greatest_set_exact_name_match(void) { greatest_info.exact_name_match = 1; }

void greatest_stop_at_first_fail(void) {
  greatest_set_flag(GREATEST_FLAG_FIRST_FAIL);
}

void greatest_abort_on_fail(void) {
  greatest_set_flag(GREATEST_FLAG_ABORT_ON_FAIL);
}

void greatest_list_only(void) { greatest_set_flag(GREATEST_FLAG_LIST_ONLY); }

void greatest_get_report(struct greatest_report_t *report) {
  if (report != NULL) {
    report->passed = greatest_info.passed;
    report->failed = greatest_info.failed;
    report->skipped = greatest_info.skipped;
    report->assertions = greatest_info.assertions;
  }
}

greatest_err_t greatest_get_verbosity(unsigned int *out_verbosity) {
  if (out_verbosity == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_verbosity = (unsigned int)greatest_info.verbosity;
  return GREATEST_ERR_SUCCESS;
}

void greatest_set_verbosity(unsigned int verbosity) {
  greatest_info.verbosity = (unsigned char)verbosity;
}

void greatest_set_flag(greatest_flag_t flag) {
  greatest_info.flags = (unsigned char)(greatest_info.flags | flag);
}

void greatest_set_test_suffix(const char *suffix) {
  greatest_info.name_suffix = suffix;
}

void GREATEST_SET_SETUP_CB(greatest_setup_cb *cb, void *udata) {
  greatest_info.setup = cb;
  greatest_info.setup_udata = udata;
}

void GREATEST_SET_TEARDOWN_CB(greatest_teardown_cb *cb, void *udata) {
  greatest_info.teardown = cb;
  greatest_info.teardown_udata = udata;
}

void greatest_prng_init_first_pass(int id) {
  if (id < 0 || id > 1) {
    return;
  }
  greatest_info.prng[id].random_order = 1;
  greatest_info.prng[id].count_run = 0;
}

greatest_err_t greatest_prng_init_second_pass(int id, unsigned long seed,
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
  if (p->count == 0) {
    return GREATEST_ERR_SUCCESS;
  }
  p->count_ceil = p->count;
  for (p->m = 1; p->m < p->count; p->m <<= 1) {
  }
  p->state = seed & 0x1fffffffUL;
  p->a = 4UL * p->state;
  p->a = (p->a ? p->a : 4UL) | 1UL;
  p->c = 2147483647UL;
  p->initialized = 1;
  GREATEST_FPRINTF(GREATEST_STDERR,
                   "init_second_pass: a " GREATEST_ULONG_FMT
                   ", c " GREATEST_ULONG_FMT ", state " GREATEST_ULONG_FMT "\n",
                   p->a, p->c, p->state);
  *out_success = 1;
  return GREATEST_ERR_SUCCESS;
}

void greatest_prng_step(int id) {
  struct greatest_prng *p = NULL;
  if (id < 0 || id > 1) {
    return;
  }
  p = &greatest_info.prng[id];
  do {
    p->state = ((p->a * p->state) + p->c) & (p->m - 1);
  } while (p->state >= p->count_ceil);
}

void GREATEST_INIT(void) {
  memset(&greatest_info, 0, sizeof(greatest_info));
  greatest_info.width = GREATEST_DEFAULT_WIDTH;
  GREATEST_SET_TIME(greatest_info.begin);
}

void GREATEST_PRINT_REPORT(void) {
  if (!GREATEST_LIST_ONLY()) {
    greatest_update_counts_and_reset_suite();
    GREATEST_SET_TIME(greatest_info.end);
    GREATEST_FPRINTF(GREATEST_STDOUT, "\nTotal: " GREATEST_UINT_FMT " test%s",
                     greatest_info.tests_run,
                     greatest_info.tests_run == 1 ? "" : "s");
    GREATEST_CLOCK_DIFF(greatest_info.begin, greatest_info.end);
    GREATEST_FPRINTF(GREATEST_STDOUT, ", " GREATEST_UINT_FMT " assertion%s\n",
                     greatest_info.assertions,
                     greatest_info.assertions == 1 ? "" : "s");
    GREATEST_FPRINTF(GREATEST_STDOUT,
                     "Pass: " GREATEST_UINT_FMT ", fail: " GREATEST_UINT_FMT
                     ", skip: " GREATEST_UINT_FMT ".\n",
                     greatest_info.passed, greatest_info.failed,
                     greatest_info.skipped);
  }
}

greatest_err_t greatest_alloc_run_info(greatest_run_info **out_info) {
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
  *out_info = info;
  return GREATEST_ERR_SUCCESS;
}

void greatest_free_run_info(greatest_run_info *info) {
  if (info != NULL) {
    GREATEST_FREE(info);
  }
}

/** @brief Built-in string comparison and print callbacks. */
greatest_type_info greatest_type_info_string = {
    greatest_string_equal_cb,
    greatest_string_printf_cb,
};

/** @brief Built-in raw memory comparison and hexdump callbacks. */
greatest_type_info greatest_type_info_memory = {
    greatest_memory_equal_cb,
    greatest_memory_printf_cb,
};

/** @brief Global test runner execution state instance. */
greatest_run_info greatest_info;

/** @brief No-op GREATEST_MAIN_DEFS when GREATEST_IMPLEMENTATION is active. */
#define GREATEST_MAIN_DEFS() typedef int greatest_main_defs_unused_t

#else

/** @brief Include several function definitions in the main test file. */
#define GREATEST_MAIN_DEFS()                                                   \
  static int greatest_string_equal_cb(const void *expd, const void *got,       \
                                      void *udata) {                           \
    size_t *size = (size_t *)udata;                                            \
    if (expd == NULL || got == NULL) {                                         \
      return expd == got;                                                      \
    }                                                                          \
    return (size != NULL                                                       \
                ? (0 == strncmp((const char *)expd, (const char *)got, *size)) \
                : (0 == strcmp((const char *)expd, (const char *)got)));       \
  }                                                                            \
                                                                               \
  static int greatest_string_printf_cb(const void *t, void *udata) {           \
    (void)udata;                                                               \
    return GREATEST_FPRINTF(GREATEST_STDOUT, "%s",                             \
                            t != NULL ? (const char *)t : "(null)");           \
  }                                                                            \
                                                                               \
  static int greatest_memory_equal_cb(const void *expd, const void *got,       \
                                      void *udata) {                           \
    greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;           \
    if (env == NULL) {                                                         \
      return 0;                                                                \
    }                                                                          \
    if (env->size == 0) {                                                      \
      return 1;                                                                \
    }                                                                          \
    if (expd == NULL || got == NULL) {                                         \
      return expd == got;                                                      \
    }                                                                          \
    return (0 == memcmp(expd, got, env->size));                                \
  }                                                                            \
                                                                               \
  static int greatest_memory_printf_cb(const void *t, void *udata) {           \
    greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;           \
    const unsigned char *buf = (const unsigned char *)t;                       \
    unsigned char diff_mark = ' ';                                             \
    FILE *out = GREATEST_STDOUT;                                               \
    size_t i = 0;                                                              \
    size_t line_i = 0;                                                         \
    size_t line_len = 0;                                                       \
    int len = 0;                                                               \
    if (env == NULL || buf == NULL || env->exp == NULL || env->got == NULL) {  \
      return -1;                                                               \
    }                                                                          \
    for (i = 0; i < env->size; i += line_len) {                                \
      diff_mark = ' ';                                                         \
      line_len = env->size - i;                                                \
      if (line_len > 16) {                                                     \
        line_len = 16;                                                         \
      }                                                                        \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        if (env->exp[line_i] != env->got[line_i]) {                            \
          diff_mark = 'X';                                                     \
        }                                                                      \
      }                                                                        \
      len += GREATEST_FPRINTF(out, "\n%04x %c ", (unsigned int)i, diff_mark);  \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        int m = env->exp[line_i] == env->got[line_i];                          \
        len += GREATEST_FPRINTF(out, "%02x%c", buf[line_i], m ? ' ' : '<');    \
      }                                                                        \
      for (line_i = 0; line_i < 16 - line_len; line_i++) {                     \
        len += GREATEST_FPRINTF(out, "   ");                                   \
      }                                                                        \
      GREATEST_FPRINTF(out, " ");                                              \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        unsigned char c = buf[line_i];                                         \
        len += GREATEST_FPRINTF(out, "%c",                                     \
                                (c >= 0x20U && c <= 0x7eU) ? (int)c : '.');    \
      }                                                                        \
    }                                                                          \
    len += GREATEST_FPRINTF(out, "\n");                                        \
    return len;                                                                \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_name_match(const char *name, const char *filter,     \
                                     int res_if_none, int *out_match) {        \
    size_t offset = 0;                                                         \
    size_t filter_len = 0;                                                     \
    if (out_match == NULL) {                                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_match = 0;                                                            \
    if (name == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    filter_len = filter != NULL ? strlen(filter) : 0;                          \
    if (filter_len == 0) {                                                     \
      *out_match = res_if_none;                                                \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (greatest_info.exact_name_match > 1U) {                                 \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    if (greatest_info.exact_name_match != 0U && strlen(name) != filter_len) {  \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    while (name[offset] != '\0') {                                             \
      if (name[offset] == filter[0]) {                                         \
        if (0 == strncmp(&name[offset], filter, filter_len)) {                 \
          *out_match = 1;                                                      \
          return GREATEST_ERR_SUCCESS;                                         \
        }                                                                      \
      }                                                                        \
      offset++;                                                                \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_buffer_test_name(const char *name) {                           \
    struct greatest_run_info *g = &greatest_info;                              \
    size_t len = 0;                                                            \
    size_t size = sizeof(g->name_buf);                                         \
    size_t suffix_len = 0;                                                     \
    memset(g->name_buf, 0x00, size);                                           \
    if (name == NULL) {                                                        \
      return;                                                                  \
    }                                                                          \
    len = strlen(name);                                                        \
    if (len >= size) {                                                         \
      len = size - 1;                                                          \
    }                                                                          \
    GREATEST_MEMCPY(g->name_buf, size, name, len);                             \
    if (g->name_suffix != NULL && (len + 1 < size)) {                          \
      g->name_buf[len] = '_';                                                  \
      suffix_len = strlen(g->name_suffix);                                     \
      if (len + 1 + suffix_len >= size) {                                      \
        suffix_len = size - (len + 1) - 1;                                     \
      }                                                                        \
      GREATEST_MEMCPY(&g->name_buf[len + 1], size - (len + 1), g->name_suffix, \
                      suffix_len);                                             \
    }                                                                          \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_test_pre(const char *name, int *out_should_run) {    \
    struct greatest_run_info *g = &greatest_info;                              \
    int match_filter = 0;                                                      \
    int match_exclude = 0;                                                     \
    int match = 0;                                                             \
    greatest_err_t rc;                                                         \
    if (out_should_run == NULL) {                                              \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_should_run = 0;                                                       \
    greatest_buffer_test_name(name);                                           \
    rc = greatest_name_match(name != NULL ? g->name_buf : NULL,                \
                             g->test_filter, 1, &match_filter);                \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    rc = greatest_name_match(g->name_buf, g->test_exclude, 0, &match_exclude); \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    match = match_filter && !match_exclude;                                    \
    if (GREATEST_LIST_ONLY()) {                                                \
      if (match) {                                                             \
        GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", g->name_buf);              \
      }                                                                        \
      goto clear;                                                              \
    }                                                                          \
    if (match && (!GREATEST_FIRST_FAIL() || g->suite.failed == 0)) {           \
      struct greatest_prng *p = &g->prng[1];                                   \
      if (p->random_order) {                                                   \
        p->count++;                                                            \
        if (!p->initialized || ((p->count - 1) != p->state)) {                 \
          goto clear;                                                          \
        }                                                                      \
      }                                                                        \
      if (g->running_test) {                                                   \
        GREATEST_FPRINTF(GREATEST_STDERR,                                      \
                         "Error: Test run inside another test.\n");            \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
      GREATEST_SET_TIME(g->suite.pre_test);                                    \
      if (g->setup != NULL) {                                                  \
        g->setup(g->setup_udata);                                              \
      }                                                                        \
      p->count_run++;                                                          \
      g->running_test = 1;                                                     \
      *out_should_run = 1;                                                     \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
  clear:                                                                       \
    g->name_suffix = NULL;                                                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_do_pass(void) {                                                \
    struct greatest_run_info *g = &greatest_info;                              \
    if (GREATEST_IS_VERBOSE()) {                                               \
      GREATEST_FPRINTF(GREATEST_STDOUT, "PASS %s: %s", g->name_buf,            \
                       g->msg != NULL ? g->msg : "");                          \
    } else {                                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT, ".");                                  \
    }                                                                          \
    g->suite.passed++;                                                         \
  }                                                                            \
                                                                               \
  void greatest_do_fail(void) {                                                \
    struct greatest_run_info *g = &greatest_info;                              \
    if (GREATEST_IS_VERBOSE()) {                                               \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT, "FAIL %s: %s (%s:" GREATEST_UINT_FMT ")",           \
          g->name_buf, g->msg != NULL ? g->msg : "",                           \
          g->fail_file != NULL ? g->fail_file : "?", g->fail_line);            \
    } else {                                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT, "F");                                  \
      g->col++;                                                                \
      if (g->col != 0) {                                                       \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                               \
        g->col = 0;                                                            \
      }                                                                        \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT, "FAIL %s: %s (%s:" GREATEST_UINT_FMT ")\n",         \
          g->name_buf, g->msg != NULL ? g->msg : "",                           \
          g->fail_file != NULL ? g->fail_file : "?", g->fail_line);            \
    }                                                                          \
    g->suite.failed++;                                                         \
  }                                                                            \
                                                                               \
  void greatest_do_skip(void) {                                                \
    struct greatest_run_info *g = &greatest_info;                              \
    if (GREATEST_IS_VERBOSE()) {                                               \
      GREATEST_FPRINTF(GREATEST_STDOUT, "SKIP %s: %s", g->name_buf,            \
                       g->msg != NULL ? g->msg : "");                          \
    } else {                                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT, "s");                                  \
    }                                                                          \
    g->suite.skipped++;                                                        \
  }                                                                            \
                                                                               \
  void greatest_test_post(int res) {                                           \
    GREATEST_SET_TIME(greatest_info.suite.post_test);                          \
    if (greatest_info.teardown != NULL) {                                      \
      void *udata = greatest_info.teardown_udata;                              \
      greatest_info.teardown(udata);                                           \
    }                                                                          \
    greatest_info.running_test = 0;                                            \
    if (res <= GREATEST_TEST_RES_FAIL) {                                       \
      greatest_do_fail();                                                      \
    } else if (res >= GREATEST_TEST_RES_SKIP) {                                \
      greatest_do_skip();                                                      \
    } else {                                                                   \
      greatest_do_pass();                                                      \
    }                                                                          \
    greatest_info.name_suffix = NULL;                                          \
    greatest_info.suite.tests_run++;                                           \
    greatest_info.col++;                                                       \
    if (GREATEST_IS_VERBOSE()) {                                               \
      GREATEST_CLOCK_DIFF(greatest_info.suite.pre_test,                        \
                          greatest_info.suite.post_test);                      \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                                 \
    } else if (greatest_info.width > 0 &&                                      \
               greatest_info.col % greatest_info.width == 0) {                 \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                                 \
      greatest_info.col = 0;                                                   \
    }                                                                          \
    GREATEST_FFLUSH(GREATEST_STDOUT);                                          \
  }                                                                            \
                                                                               \
  void greatest_report_suite(void) {                                           \
    if (greatest_info.suite.tests_run > 0) {                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\n" GREATEST_UINT_FMT " test%s - " GREATEST_UINT_FMT   \
                       " passed, " GREATEST_UINT_FMT                           \
                       " failed, " GREATEST_UINT_FMT " skipped",               \
                       greatest_info.suite.tests_run,                          \
                       greatest_info.suite.tests_run == 1 ? "" : "s",          \
                       greatest_info.suite.passed, greatest_info.suite.failed, \
                       greatest_info.suite.skipped);                           \
      GREATEST_CLOCK_DIFF(greatest_info.suite.pre_suite,                       \
                          greatest_info.suite.post_suite);                     \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                                 \
    }                                                                          \
  }                                                                            \
                                                                               \
  void greatest_update_counts_and_reset_suite(void) {                          \
    greatest_info.setup = NULL;                                                \
    greatest_info.setup_udata = NULL;                                          \
    greatest_info.teardown = NULL;                                             \
    greatest_info.teardown_udata = NULL;                                       \
    greatest_info.passed += greatest_info.suite.passed;                        \
    greatest_info.failed += greatest_info.suite.failed;                        \
    greatest_info.skipped += greatest_info.suite.skipped;                      \
    greatest_info.tests_run += greatest_info.suite.tests_run;                  \
    memset(&greatest_info.suite, 0, sizeof(greatest_info.suite));              \
    greatest_info.col = 0;                                                     \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_suite_pre(const char *suite_name,                    \
                                    int *out_should_run) {                     \
    struct greatest_prng *p = &greatest_info.prng[0];                          \
    int match = 0;                                                             \
    greatest_err_t rc;                                                         \
    if (out_should_run == NULL) {                                              \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_should_run = 0;                                                       \
    rc = greatest_name_match(suite_name, greatest_info.suite_filter, 1,        \
                             &match);                                          \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (!match || (GREATEST_FAILURE_ABORT())) {                                \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (p->random_order) {                                                     \
      p->count++;                                                              \
      if (!p->initialized || ((p->count - 1) != p->state)) {                   \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
    }                                                                          \
    p->count_run++;                                                            \
    greatest_update_counts_and_reset_suite();                                  \
    GREATEST_FPRINTF(GREATEST_STDOUT, "\n* Suite %s:\n", suite_name);          \
    GREATEST_SET_TIME(greatest_info.suite.pre_suite);                          \
    *out_should_run = 1;                                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_suite_post(void) {                                             \
    GREATEST_SET_TIME(greatest_info.suite.post_suite);                         \
    greatest_report_suite();                                                   \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,               \
                                    const char *suite_name) {                  \
    int greatest_should_run = 0;                                               \
    greatest_err_t rc;                                                         \
    if (suite_cb == NULL) {                                                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    rc = greatest_suite_pre(suite_name, &greatest_should_run);                 \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (greatest_should_run) {                                                 \
      suite_cb();                                                              \
      greatest_suite_post();                                                   \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_do_assert_equal_t(const void *expd, const void *got, \
                                            greatest_type_info *type_info,     \
                                            void *udata, int *out_eq) {        \
    int eq = 0;                                                                \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (type_info == NULL || type_info->equal == NULL) {                       \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    eq = type_info->equal(expd, got, udata);                                   \
    if (!eq) {                                                                 \
      if (type_info->print != NULL) {                                          \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ");                     \
        if (type_info->print(expd, udata) < 0) {                               \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");                     \
        if (type_info->print(got, udata) < 0) {                                \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                               \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_usage(const char *name) {                                      \
    GREATEST_FPRINTF(                                                          \
        GREATEST_STDOUT,                                                       \
        "Usage: %s [-hlfavex] [-s SUITE] [-t TEST] [-x EXCLUDE]\n"             \
        "  -h, --help  print this Help\n"                                      \
        "  -l          List suites and tests, then exit (dry run)\n"           \
        "  -f          Stop runner after first failure\n"                      \
        "  -a          Abort on first failure (implies -f)\n"                  \
        "  -v          Verbose output\n"                                       \
        "  -s SUITE    only run suites containing substring SUITE\n"           \
        "  -t TEST     only run tests containing substring TEST\n"             \
        "  -e          only run exact name match for -s or -t\n"               \
        "  -x EXCLUDE  exclude tests containing substring EXCLUDE\n",          \
        name != NULL ? name : "test");                                         \
  }                                                                            \
                                                                               \
  void greatest_parse_options(int argc, char **argv) {                         \
    int i = 0;                                                                 \
    if (argv == NULL) {                                                        \
      return;                                                                  \
    }                                                                          \
    for (i = 1; i < argc; i++) {                                               \
      if (argv[i] != NULL && argv[i][0] == '-') {                              \
        char f = argv[i][1];                                                   \
        if ((f == 's' || f == 't' || f == 'x') && argc <= i + 1) {             \
          greatest_usage(argv[0]);                                             \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
        switch (f) {                                                           \
        case 's':                                                              \
          greatest_set_suite_filter(argv[i + 1]);                              \
          i++;                                                                 \
          break;                                                               \
        case 't':                                                              \
          greatest_set_test_filter(argv[i + 1]);                               \
          i++;                                                                 \
          break;                                                               \
        case 'x':                                                              \
          greatest_set_test_exclude(argv[i + 1]);                              \
          i++;                                                                 \
          break;                                                               \
        case 'e':                                                              \
          greatest_set_exact_name_match();                                     \
          break;                                                               \
        case 'f':                                                              \
          greatest_stop_at_first_fail();                                       \
          break;                                                               \
        case 'a':                                                              \
          greatest_abort_on_fail();                                            \
          break;                                                               \
        case 'l':                                                              \
          greatest_list_only();                                                \
          break;                                                               \
        case 'v':                                                              \
          greatest_info.verbosity++;                                           \
          break;                                                               \
        case 'h':                                                              \
          greatest_usage(argv[0]);                                             \
          GREATEST_EXIT(EXIT_SUCCESS);                                         \
          break;                                                               \
        default:                                                               \
        case '-':                                                              \
          if (0 == strncmp("--help", argv[i], 6)) {                            \
            greatest_usage(argv[0]);                                           \
            GREATEST_EXIT(EXIT_SUCCESS);                                       \
          } else if (0 == strcmp("--", argv[i])) {                             \
            return;                                                            \
          }                                                                    \
          GREATEST_FPRINTF(GREATEST_STDOUT, "Unknown argument '%s'\n",         \
                           argv[i]);                                           \
          greatest_usage(argv[0]);                                             \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_all_passed(int *out_passed) {                        \
    if (out_passed == NULL) {                                                  \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_passed = (greatest_info.failed == 0);                                 \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_set_test_filter(const char *filter) {                          \
    greatest_info.test_filter = filter;                                        \
  }                                                                            \
                                                                               \
  void greatest_set_test_exclude(const char *filter) {                         \
    greatest_info.test_exclude = filter;                                       \
  }                                                                            \
                                                                               \
  void greatest_set_suite_filter(const char *filter) {                         \
    greatest_info.suite_filter = filter;                                       \
  }                                                                            \
                                                                               \
  void greatest_set_exact_name_match(void) {                                   \
    greatest_info.exact_name_match = 1;                                        \
  }                                                                            \
                                                                               \
  void greatest_stop_at_first_fail(void) {                                     \
    greatest_set_flag(GREATEST_FLAG_FIRST_FAIL);                               \
  }                                                                            \
                                                                               \
  void greatest_abort_on_fail(void) {                                          \
    greatest_set_flag(GREATEST_FLAG_ABORT_ON_FAIL);                            \
  }                                                                            \
                                                                               \
  void greatest_list_only(void) {                                              \
    greatest_set_flag(GREATEST_FLAG_LIST_ONLY);                                \
  }                                                                            \
                                                                               \
  void greatest_get_report(struct greatest_report_t *report) {                 \
    if (report != NULL) {                                                      \
      report->passed = greatest_info.passed;                                   \
      report->failed = greatest_info.failed;                                   \
      report->skipped = greatest_info.skipped;                                 \
      report->assertions = greatest_info.assertions;                           \
    }                                                                          \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_get_verbosity(unsigned int *out_verbosity) {         \
    if (out_verbosity == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_verbosity = (unsigned int)greatest_info.verbosity;                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_set_verbosity(unsigned int verbosity) {                        \
    greatest_info.verbosity = (unsigned char)verbosity;                        \
  }                                                                            \
                                                                               \
  void greatest_set_flag(greatest_flag_t flag) {                               \
    greatest_info.flags = (unsigned char)(greatest_info.flags | flag);         \
  }                                                                            \
                                                                               \
  void greatest_set_test_suffix(const char *suffix) {                          \
    greatest_info.name_suffix = suffix;                                        \
  }                                                                            \
                                                                               \
  void GREATEST_SET_SETUP_CB(greatest_setup_cb *cb, void *udata) {             \
    greatest_info.setup = cb;                                                  \
    greatest_info.setup_udata = udata;                                         \
  }                                                                            \
                                                                               \
  void GREATEST_SET_TEARDOWN_CB(greatest_teardown_cb *cb, void *udata) {       \
    greatest_info.teardown = cb;                                               \
    greatest_info.teardown_udata = udata;                                      \
  }                                                                            \
                                                                               \
  void greatest_prng_init_first_pass(int id) {                                 \
    if (id < 0 || id > 1) {                                                    \
      return;                                                                  \
    }                                                                          \
    greatest_info.prng[id].random_order = 1;                                   \
    greatest_info.prng[id].count_run = 0;                                      \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_prng_init_second_pass(int id, unsigned long seed,    \
                                                int *out_success) {            \
    struct greatest_prng *p = NULL;                                            \
    if (out_success == NULL) {                                                 \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_success = 0;                                                          \
    if (id < 0 || id > 1) {                                                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    p = &greatest_info.prng[id];                                               \
    if (p->count == 0) {                                                       \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    p->count_ceil = p->count;                                                  \
    for (p->m = 1; p->m < p->count; p->m <<= 1) {                              \
    }                                                                          \
    p->state = seed & 0x1fffffffUL;                                            \
    p->a = 4UL * p->state;                                                     \
    p->a = (p->a ? p->a : 4UL) | 1UL;                                          \
    p->c = 2147483647UL;                                                       \
    p->initialized = 1;                                                        \
    GREATEST_FPRINTF(GREATEST_STDERR,                                          \
                     "init_second_pass: a " GREATEST_ULONG_FMT                 \
                     ", c " GREATEST_ULONG_FMT ", state " GREATEST_ULONG_FMT   \
                     "\n",                                                     \
                     p->a, p->c, p->state);                                    \
    *out_success = 1;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_prng_step(int id) {                                            \
    struct greatest_prng *p = NULL;                                            \
    if (id < 0 || id > 1) {                                                    \
      return;                                                                  \
    }                                                                          \
    p = &greatest_info.prng[id];                                               \
    do {                                                                       \
      p->state = ((p->a * p->state) + p->c) & (p->m - 1);                      \
    } while (p->state >= p->count_ceil);                                       \
  }                                                                            \
                                                                               \
  void GREATEST_INIT(void) {                                                   \
    memset(&greatest_info, 0, sizeof(greatest_info));                          \
    greatest_info.width = GREATEST_DEFAULT_WIDTH;                              \
    GREATEST_SET_TIME(greatest_info.begin);                                    \
  }                                                                            \
                                                                               \
  void GREATEST_PRINT_REPORT(void) {                                           \
    if (!GREATEST_LIST_ONLY()) {                                               \
      greatest_update_counts_and_reset_suite();                                \
      GREATEST_SET_TIME(greatest_info.end);                                    \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT, "\nTotal: " GREATEST_UINT_FMT " test%s",            \
          greatest_info.tests_run, greatest_info.tests_run == 1 ? "" : "s");   \
      GREATEST_CLOCK_DIFF(greatest_info.begin, greatest_info.end);             \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT, ", " GREATEST_UINT_FMT " assertion%s\n",            \
          greatest_info.assertions, greatest_info.assertions == 1 ? "" : "s"); \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "Pass: " GREATEST_UINT_FMT ", fail: " GREATEST_UINT_FMT \
                       ", skip: " GREATEST_UINT_FMT ".\n",                     \
                       greatest_info.passed, greatest_info.failed,             \
                       greatest_info.skipped);                                 \
    }                                                                          \
  }                                                                            \
                                                                               \
  greatest_err_t greatest_alloc_run_info(greatest_run_info **out_info) {       \
    greatest_run_info *info = NULL;                                            \
    if (out_info == NULL) {                                                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_info = NULL;                                                          \
    info = (greatest_run_info *)GREATEST_MALLOC(sizeof(*info));                \
    if (info == NULL) {                                                        \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    memset(info, 0, sizeof(*info));                                            \
    info->width = GREATEST_DEFAULT_WIDTH;                                      \
    *out_info = info;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
                                                                               \
  void greatest_free_run_info(greatest_run_info *info) {                       \
    if (info != NULL) {                                                        \
      GREATEST_FREE(info);                                                     \
    }                                                                          \
  }                                                                            \
                                                                               \
  greatest_type_info greatest_type_info_string = {                             \
      greatest_string_equal_cb,                                                \
      greatest_string_printf_cb,                                               \
  };                                                                           \
                                                                               \
  greatest_type_info greatest_type_info_memory = {                             \
      greatest_memory_equal_cb,                                                \
      greatest_memory_printf_cb,                                               \
  };                                                                           \
                                                                               \
  greatest_run_info greatest_info

#endif /* GREATEST_IMPLEMENTATION / GREATEST_LINKED */

#if defined(_MSC_VER) && _MSC_VER >= 1400 && defined(_DEBUG) && !defined(_DLL)
/** @brief Disable modal CRT assertion/error dialogs in debug static CRT builds.
 */
#define GREATEST_DISABLE_CRT_DIALOGS()                                         \
  do {                                                                         \
    _CrtSetReportMode(_CRT_ASSERT, 0);                                         \
    _CrtSetReportMode(_CRT_ERROR, 0);                                          \
    _CrtSetReportMode(_CRT_WARN, 0);                                           \
  } while (GREATEST_WHILE_0)
#else
/** @brief No-op CRT dialog macro when not using debug static MSVC CRT. */
#define GREATEST_DISABLE_CRT_DIALOGS()                                         \
  do {                                                                         \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Handle command-line arguments, etc. */
#define GREATEST_MAIN_BEGIN()                                                  \
  do {                                                                         \
    GREATEST_DISABLE_CRT_DIALOGS();                                            \
    GREATEST_INIT();                                                           \
    greatest_parse_options(argc, argv);                                        \
  } while (GREATEST_WHILE_0)

/** @brief Report results, exit with exit status based on results. */
#define GREATEST_MAIN_END()                                                    \
  return (GREATEST_PRINT_REPORT(),                                             \
          ((greatest_all_passed(&greatest_info.all_passed) ==                  \
                GREATEST_ERR_SUCCESS &&                                        \
            greatest_info.all_passed)                                          \
               ? EXIT_SUCCESS                                                  \
               : EXIT_FAILURE))

/* Make abbreviations without the GREATEST_ prefix for the
 * most commonly used symbols. */
#if GREATEST_USE_ABBREVS
/** @brief Shorthand alias for GREATEST_TEST. */
#define TEST GREATEST_TEST
/** @brief Shorthand alias for GREATEST_SUITE. */
#define SUITE GREATEST_SUITE
/** @brief Shorthand alias for GREATEST_SUITE_EXTERN. */
#define SUITE_EXTERN GREATEST_SUITE_EXTERN
/** @brief Shorthand alias for GREATEST_RUN_TEST. */
#define RUN_TEST GREATEST_RUN_TEST
/** @brief Shorthand alias for GREATEST_RUN_TEST1. */
#define RUN_TEST1 GREATEST_RUN_TEST1
/** @brief Shorthand alias for GREATEST_RUN_SUITE. */
#define RUN_SUITE GREATEST_RUN_SUITE
/** @brief Shorthand alias for GREATEST_IGNORE_TEST. */
#define IGNORE_TEST GREATEST_IGNORE_TEST
/** @brief Shorthand alias for GREATEST_ASSERT. */
#define ASSERT GREATEST_ASSERT
/** @brief Shorthand alias for GREATEST_ASSERTm. */
#define ASSERTm GREATEST_ASSERTm
/** @brief Shorthand alias for GREATEST_ASSERT_FALSE. */
#define ASSERT_FALSE GREATEST_ASSERT_FALSE
/** @brief Shorthand alias for GREATEST_ASSERT_EQ. */
#define ASSERT_EQ GREATEST_ASSERT_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_NEQ. */
#define ASSERT_NEQ GREATEST_ASSERT_NEQ
/** @brief Shorthand alias for GREATEST_ASSERT_GT. */
#define ASSERT_GT GREATEST_ASSERT_GT
/** @brief Shorthand alias for GREATEST_ASSERT_GTE. */
#define ASSERT_GTE GREATEST_ASSERT_GTE
/** @brief Shorthand alias for GREATEST_ASSERT_LT. */
#define ASSERT_LT GREATEST_ASSERT_LT
/** @brief Shorthand alias for GREATEST_ASSERT_LTE. */
#define ASSERT_LTE GREATEST_ASSERT_LTE
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_FMT. */
#define ASSERT_EQ_FMT GREATEST_ASSERT_EQ_FMT
/** @brief Shorthand alias for GREATEST_ASSERT_IN_RANGE. */
#define ASSERT_IN_RANGE GREATEST_ASSERT_IN_RANGE
/** @brief Shorthand alias for GREATEST_ASSERT_EQUAL_T. */
#define ASSERT_EQUAL_T GREATEST_ASSERT_EQUAL_T
/** @brief Shorthand alias for GREATEST_ASSERT_STR_EQ. */
#define ASSERT_STR_EQ GREATEST_ASSERT_STR_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_STRN_EQ. */
#define ASSERT_STRN_EQ GREATEST_ASSERT_STRN_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_MEM_EQ. */
#define ASSERT_MEM_EQ GREATEST_ASSERT_MEM_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_ENUM_EQ. */
#define ASSERT_ENUM_EQ GREATEST_ASSERT_ENUM_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_FALSEm. */
#define ASSERT_FALSEm GREATEST_ASSERT_FALSEm
/** @brief Shorthand alias for GREATEST_ASSERT_EQm. */
#define ASSERT_EQm GREATEST_ASSERT_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_NEQm. */
#define ASSERT_NEQm GREATEST_ASSERT_NEQm
/** @brief Shorthand alias for GREATEST_ASSERT_GTm. */
#define ASSERT_GTm GREATEST_ASSERT_GTm
/** @brief Shorthand alias for GREATEST_ASSERT_GTEm. */
#define ASSERT_GTEm GREATEST_ASSERT_GTEm
/** @brief Shorthand alias for GREATEST_ASSERT_LTm. */
#define ASSERT_LTm GREATEST_ASSERT_LTm
/** @brief Shorthand alias for GREATEST_ASSERT_LTEm. */
#define ASSERT_LTEm GREATEST_ASSERT_LTEm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_FMTm. */
#define ASSERT_EQ_FMTm GREATEST_ASSERT_EQ_FMTm
/** @brief Shorthand alias for GREATEST_ASSERT_IN_RANGEm. */
#define ASSERT_IN_RANGEm GREATEST_ASSERT_IN_RANGEm
/** @brief Shorthand alias for GREATEST_ASSERT_EQUAL_Tm. */
#define ASSERT_EQUAL_Tm GREATEST_ASSERT_EQUAL_Tm
/** @brief Shorthand alias for GREATEST_ASSERT_STR_EQm. */
#define ASSERT_STR_EQm GREATEST_ASSERT_STR_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_STRN_EQm. */
#define ASSERT_STRN_EQm GREATEST_ASSERT_STRN_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_MEM_EQm. */
#define ASSERT_MEM_EQm GREATEST_ASSERT_MEM_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_ENUM_EQm. */
#define ASSERT_ENUM_EQm GREATEST_ASSERT_ENUM_EQm
/** @brief Shorthand alias for GREATEST_PASS. */
#define PASS GREATEST_PASS
/** @brief Shorthand alias for GREATEST_FAIL. */
#define FAIL GREATEST_FAIL
/** @brief Shorthand alias for GREATEST_SKIP. */
#define SKIP GREATEST_SKIP
/** @brief Shorthand alias for GREATEST_PASSm. */
#define PASSm GREATEST_PASSm
/** @brief Shorthand alias for GREATEST_FAILm. */
#define FAILm GREATEST_FAILm
/** @brief Shorthand alias for GREATEST_SKIPm. */
#define SKIPm GREATEST_SKIPm
/** @brief Shorthand alias for GREATEST_SET_SETUP_CB. */
#define SET_SETUP GREATEST_SET_SETUP_CB
/** @brief Shorthand alias for GREATEST_SET_TEARDOWN_CB. */
#define SET_TEARDOWN GREATEST_SET_TEARDOWN_CB
/** @brief Shorthand alias for GREATEST_CHECK_CALL. */
#define CHECK_CALL GREATEST_CHECK_CALL
/** @brief Shorthand alias for GREATEST_SHUFFLE_TESTS. */
#define SHUFFLE_TESTS GREATEST_SHUFFLE_TESTS
/** @brief Shorthand alias for GREATEST_SHUFFLE_SUITES. */
#define SHUFFLE_SUITES GREATEST_SHUFFLE_SUITES

#ifdef GREATEST_VA_ARGS
/** @brief Shorthand alias for GREATEST_RUN_TESTp. */
#define RUN_TESTp GREATEST_RUN_TESTp
#endif

#if GREATEST_USE_LONGJMP
/** @brief Shorthand alias for GREATEST_ASSERT_OR_LONGJMP. */
#define ASSERT_OR_LONGJMP GREATEST_ASSERT_OR_LONGJMP
/** @brief Shorthand alias for GREATEST_ASSERT_OR_LONGJMPm. */
#define ASSERT_OR_LONGJMPm GREATEST_ASSERT_OR_LONGJMPm
/** @brief Shorthand alias for GREATEST_FAIL_WITH_LONGJMP. */
#define FAIL_WITH_LONGJMP GREATEST_FAIL_WITH_LONGJMP
/** @brief Shorthand alias for GREATEST_FAIL_WITH_LONGJMPm. */
#define FAIL_WITH_LONGJMPm GREATEST_FAIL_WITH_LONGJMPm
#endif

#endif /* GREATEST_USE_ABBREVS */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_H */
