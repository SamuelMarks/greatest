/**
 * @file test_cov_common.h
 * @brief Shared mock hooks, fault-injection counters, and suite declarations
 * for the multi-unit greatest.h coverage test binary.
 */

#ifndef GREATEST_TEST_COV_COMMON_H
/** @brief Header include guard for test_cov_common.h. */
#define GREATEST_TEST_COV_COMMON_H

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

/** @brief Enable deterministic mock_clock() instrumentation on all platforms. */
#define GREATEST_USE_TIME 1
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
/** @brief Redirect greatest binary write opens through mock_fopen_write. */
#define GREATEST_FOPEN_WRITE(OUT_FP, PATH) mock_fopen_write((OUT_FP), (PATH))
/** @brief Redirect greatest binary reads through mock_fread. */
#define GREATEST_FREAD(BUF, SZ, N, FP) mock_fread((BUF), (SZ), (N), (FP))
/** @brief Redirect greatest binary writes through mock_fwrite. */
#define GREATEST_FWRITE(BUF, SZ, N, FP) mock_fwrite((BUF), (SZ), (N), (FP))
/** @brief Redirect greatest stream error queries through mock_ferror. */
#define GREATEST_FERROR(FP) mock_ferror(FP)
/** @brief Redirect greatest stream closes through mock_fclose. */
#define GREATEST_FCLOSE(FP) mock_fclose(FP)
/** @brief Redirect greatest env lookups through mock_getenv_buf. */
#define GREATEST_GETENV_BUF(NAME, BUF, BUF_SZ)                                 \
  mock_getenv_buf((NAME), (BUF), (BUF_SZ))

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief Mockable stream formatting hook capturing output during sub-runner
 * tests.
 * @param stream Destination FILE stream.
 * @param fmt Printf format string.
 * @return Characters formatted, or -1 when failure is injected.
 */
int mock_fprintf(FILE *stream, const char *fmt, ...) MOCK_PRINTF_ATTR;

/**
 * @brief Mockable stream flush hook supporting deterministic failure injection.
 * @param stream Destination FILE stream.
 * @return 0 on success, or EOF (-1) when failure is injected.
 */
int mock_fflush(FILE *stream);

/**
 * @brief Mockable exit() hook jumping back to g_mock_exit_jmp when armed.
 * @param code Exit code passed to GREATEST_EXIT.
 */
MOCK_NORETURN void mock_exit(int code);

/**
 * @brief Mockable abort() hook jumping back to g_mock_abort_jmp when armed.
 */
MOCK_NORETURN void mock_abort(void);

/**
 * @brief Mockable clock() hook supporting deterministic failure injection.
 * @return Simulated clock_t tick count, or (clock_t)-1 on injected failure.
 */
clock_t mock_clock(void);

/**
 * @brief Mockable malloc() hook supporting deterministic OOM injection.
 * @param sz Number of bytes requested.
 * @return Allocated pointer, or NULL when OOM is injected.
 */
void *mock_malloc(size_t sz);

/**
 * @brief Mockable free() hook counting deallocations.
 * @param ptr Pointer to free.
 */
void mock_free(void *ptr);

/**
 * @brief Mockable binary write file-open hook supporting open-failure fault
 * injection across all platforms (including MS-DOS 1.25 FCB environments).
 * @param out_fp Destination FILE * pointer.
 * @param path Null-terminated path to open for binary writing.
 */
void mock_fopen_write(FILE **out_fp, const char *path);

/**
 * @brief Mockable fread() hook delegating to fread().
 * @param buf Destination buffer.
 * @param sz Element size.
 * @param n Element count.
 * @param fp Input stream.
 * @return Elements read, or 0 when read fault is injected.
 */
size_t mock_fread(void *buf, size_t sz, size_t n, FILE *fp);

/**
 * @brief Mockable fwrite() hook supporting short-write fault injection.
 * @param buf Source buffer.
 * @param sz Element size.
 * @param n Element count.
 * @param fp Output stream.
 * @return Elements written, or 0 when write fault is injected.
 */
size_t mock_fwrite(const void *buf, size_t sz, size_t n, FILE *fp);

/**
 * @brief Mockable ferror() hook supporting stream error fault injection.
 * @param fp Stream to inspect.
 * @return Non-zero when fault is injected, else ferror(fp).
 */
int mock_ferror(FILE *fp);

/**
 * @brief Mockable fclose() hook supporting close failure fault injection.
 * @param fp Stream to close.
 * @return EOF when close fault is injected (after closing fp), else fclose(fp).
 */
int mock_fclose(FILE *fp);

/**
 * @brief Mockable zero-allocation environment variable lookup hook.
 * @param name Environment variable name.
 * @param buf Destination stack buffer.
 * @param buf_sz Capacity of buf in bytes.
 */
void mock_getenv_buf(const char *name, char *buf, size_t buf_sz);

#include "greatest.h"
/* clang-format on */

/** @brief Non-zero while capturing simulated runner output off-console. */
extern int g_capture_output;
/** @brief Countdown until mock_fprintf returns -1 (0 = disabled). */
extern int g_mock_fprintf_fail_countdown;
/** @brief Countdown until mock_fflush returns -1 (0 = disabled). */
extern int g_mock_fflush_fail_countdown;
/** @brief Capture buffer storing recent mock_fprintf output. */
extern char g_capture_buf[2048];
/** @brief Current write offset in g_capture_buf. */
extern size_t g_capture_len;

/** @brief Non-zero when g_mock_exit_jmp is armed to intercept exit(). */
extern int g_intercept_exit;
/** @brief Last exit status code captured by mock_exit(). */
extern int g_last_exit_code;
/** @brief Jump buffer restored by mock_exit(). */
extern jmp_buf g_mock_exit_jmp;

/** @brief Non-zero when g_mock_abort_jmp is armed to intercept abort(). */
extern int g_intercept_abort;
/** @brief Count of intercepted abort() invocations. */
extern int g_abort_count;
/** @brief Jump buffer restored by mock_abort(). */
extern jmp_buf g_mock_abort_jmp;

/** @brief Countdown until mock_clock() returns (clock_t)-1 (0 = disabled). */
extern int g_mock_clock_fail_countdown;
/** @brief Monotonic simulated tick counter for mock_clock(). */
extern clock_t g_mock_clock_ticks;

/** @brief Countdown until mock_malloc() returns NULL (0 = disabled). */
extern int g_mock_oom_countdown;
/** @brief Total mock_malloc() calls observed. */
extern unsigned int g_malloc_calls;
/** @brief Total mock_free() calls observed. */
extern unsigned int g_free_calls;

/** @brief Counter tracking setup callback invocations. */
extern unsigned int g_setup_hits;
/** @brief Counter tracking teardown callback invocations. */
extern unsigned int g_teardown_hits;
/** @brief Counter tracking dummy suite callback invocations. */
extern unsigned int g_suite_hits;
/** @brief Countdown controlling custom print_cb failure injection. */
extern int g_custom_print_fail_on;
/** @brief Countdown until mock_fopen_write() sets *out_fp = NULL (0 = off). */
extern int g_mock_fopen_fail_countdown;
/** @brief Non-zero to force mock_fread() to return 0 and arm ferror. */
extern int g_mock_fread_fail;
/** @brief Countdown until mock_fwrite() returns 0 (0 = disabled). */
extern int g_mock_fwrite_fail_countdown;
/** @brief Non-zero to force mock_ferror() to return 1. */
extern int g_mock_ferror_flag;
/** @brief Countdown until mock_fclose() returns EOF (0 = disabled). */
extern int g_mock_fclose_fail_countdown;

/**
 * @brief Clear all mocked environment variable entries.
 */
void mock_env_clear(void);

/**
 * @brief Set a mocked environment variable entry (NULL value removes it).
 * @param name Environment variable key pointer (stored by reference).
 * @param value Environment variable value pointer (stored by reference).
 */
void mock_env_set(const char *name, const char *value);

/**
 * @brief Reset capture buffer and enable off-console output capture.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t begin_capture(void);

/**
 * @brief Disable off-console output capture and clear fault counters.
 * @return GREATEST_ERR_SUCCESS.
 */
NO_DISCARD greatest_err_t end_capture(void);

/** @brief Sample suite callback incrementing g_suite_hits. */
void sample_suite_cb(void);

/** @brief External core runner coverage suite. */
SUITE_EXTERN(coverage_suite);

/** @brief External OOM, lifecycle, and rich-diff coverage suite. */
SUITE_EXTERN(coverage_oom_diffs_suite);

/** @brief External tables, mocks, reporters, and locking coverage suite. */
SUITE_EXTERN(coverage_mocks_reporters_suite);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_TEST_COV_COMMON_H */
