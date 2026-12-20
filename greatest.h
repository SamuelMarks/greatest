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
 * @brief A C89 testing, mocking, and OOM fault-injection system in 1 header.
 */

#ifndef GREATEST_H
/** @brief Header include guard for greatest.h. */
#define GREATEST_H

/* clang-format off */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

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

#if defined(_MSC_VER) && _MSC_VER >= 1400 && defined(_DEBUG)
#include <crtdbg.h>
#endif
/* clang-format on */

#ifndef NO_DISCARD
#if (defined(__cplusplus) && __cplusplus >= 201703L) ||                        \
    (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L) ||                          \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD [[nodiscard]]
#elif defined(__clang__) || defined(__GNUC__)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD __attribute__((warn_unused_result))
#elif defined(_MSC_VER)
#if defined(_Check_return_)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD _Check_return_
#elif defined(__checkReturn)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD __checkReturn
#else
/** @brief Fallback no-op attribute on pre-SAL MSVC toolchains. */
#define NO_DISCARD
#endif
#else
/** @brief Fallback no-op attribute when nodiscard is unsupported. */
#define NO_DISCARD
#endif
#endif /* NO_DISCARD */

/** @brief Major version number of greatest. */
#define GREATEST_VERSION_MAJOR 1
/** @brief Minor version number of greatest. */
#define GREATEST_VERSION_MINOR 5
/** @brief Patch version number of greatest. */
#define GREATEST_VERSION_PATCH 0

/** @brief Detect 16-bit/32-bit MS-DOS targets. */
#ifndef GREATEST_IS_MSDOS
#if defined(__DOS__) || defined(MSDOS) || defined(_MSDOS) ||                   \
    (defined(__WATCOMC__) && (defined(__I86__) || defined(_M_I86)))
/** @brief Active target is MS-DOS. */
#define GREATEST_IS_MSDOS 1
#else
/** @brief Active target is not MS-DOS. */
#define GREATEST_IS_MSDOS 0
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifdef _MSC_VER
/** @brief Loop condition for single-pass do-while macros without C4127. */
#define GREATEST_WHILE_0 (greatest_info.while_zero != 0U)
#else
/** @brief Loop condition for single-pass do-while macros. */
#define GREATEST_WHILE_0 0
#endif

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

/** @brief Enable display/framebuffer RGBA pixel assertions (0 on MS-DOS). */
#ifndef GREATEST_USE_DISPLAY
#if GREATEST_IS_MSDOS
/** @brief Disable display/RGBA pixel diffing on headless MS-DOS targets. */
#define GREATEST_USE_DISPLAY 0
#else
/** @brief Enable display/RGBA pixel diffing on standard targets. */
#define GREATEST_USE_DISPLAY 1
#endif
#endif

/** @brief Enable file-backed golden snapshot assertions. */
#ifndef GREATEST_USE_SNAPSHOTS
/** @brief Enable streaming snapshot assertions by default on all targets. */
#define GREATEST_USE_SNAPSHOTS 1
#endif

/**
 * @brief Make it possible to replace fprintf with another
 * function with the same interface.
 */
#ifndef GREATEST_FPRINTF
#if defined(_MSC_VER) && _MSC_VER >= 1400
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
#if defined(_MSC_VER) && _MSC_VER >= 1400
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

#ifndef GREATEST_REALLOC
/**
 * @brief Heap reallocation wrapper (overridable for OOM testing).
 * @param PTR Existing pointer or NULL.
 * @param SZ New byte size.
 */
#define GREATEST_REALLOC(PTR, SZ) realloc((PTR), (SZ))
#endif

#ifndef GREATEST_FREE
/**
 * @brief Heap deallocation wrapper (overridable for OOM testing).
 * @param PTR Pointer previously returned by GREATEST_MALLOC.
 */
#define GREATEST_FREE(PTR) free(PTR)
#endif

#ifndef GREATEST_FOPEN_READ
#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Open binary read stream via Safe CRT fopen_s on MSVC.
 * @param OUT_FP Pointer to FILE * destination variable.
 * @param PATH Null-terminated file path.
 */
#define GREATEST_FOPEN_READ(OUT_FP, PATH)                                      \
  do {                                                                         \
    if (fopen_s((OUT_FP), (PATH), "rb") != 0) {                                \
      *(OUT_FP) = NULL;                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Open binary read stream on standard C89.
 * @param OUT_FP Pointer to FILE * destination variable.
 * @param PATH Null-terminated file path.
 */
#define GREATEST_FOPEN_READ(OUT_FP, PATH) (*(OUT_FP) = fopen((PATH), "rb"))
#endif
#endif

#ifndef GREATEST_FOPEN_WRITE
#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Open binary write stream via Safe CRT fopen_s on MSVC.
 * @param OUT_FP Pointer to FILE * destination variable.
 * @param PATH Null-terminated file path.
 */
#define GREATEST_FOPEN_WRITE(OUT_FP, PATH)                                     \
  do {                                                                         \
    if (fopen_s((OUT_FP), (PATH), "wb") != 0) {                                \
      *(OUT_FP) = NULL;                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#elif defined(__WATCOMC__) && GREATEST_IS_MSDOS
/**
 * @brief Open binary write stream on OpenWatcom MS-DOS (unlinking first so
 * MS-DOS 1.25 FCB truncation never reuses a freed cluster chain).
 * @param OUT_FP Pointer to FILE * destination variable.
 * @param PATH Null-terminated file path.
 */
#define GREATEST_FOPEN_WRITE(OUT_FP, PATH)                                     \
  do {                                                                         \
    remove(PATH);                                                              \
    *(OUT_FP) = fopen((PATH), "wb");                                           \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Open binary write stream on standard C89.
 * @param OUT_FP Pointer to FILE * destination variable.
 * @param PATH Null-terminated file path.
 */
#define GREATEST_FOPEN_WRITE(OUT_FP, PATH) (*(OUT_FP) = fopen((PATH), "wb"))
#endif
#endif

#ifndef GREATEST_FREAD
/**
 * @brief Stream binary read wrapper (overridable for I/O fault testing).
 * @param BUF Destination buffer.
 * @param SZ Element size.
 * @param N Element count.
 * @param FP Input FILE stream.
 */
#define GREATEST_FREAD(BUF, SZ, N, FP) fread((BUF), (SZ), (N), (FP))
#endif

#ifndef GREATEST_FWRITE
/**
 * @brief Stream binary write wrapper (overridable for I/O fault testing).
 * @param BUF Source buffer.
 * @param SZ Element size.
 * @param N Element count.
 * @param FP Output FILE stream.
 */
#define GREATEST_FWRITE(BUF, SZ, N, FP) fwrite((BUF), (SZ), (N), (FP))
#endif

#ifndef GREATEST_FERROR
/**
 * @brief Stream error flag query wrapper (overridable for I/O fault testing).
 * @param FP FILE stream to inspect.
 */
#define GREATEST_FERROR(FP) ferror(FP)
#endif

#ifndef GREATEST_FCLOSE
/**
 * @brief Stream close wrapper (overridable for I/O fault testing).
 * @param FP FILE stream to close.
 */
#define GREATEST_FCLOSE(FP) fclose(FP)
#endif

#ifndef GREATEST_GETENV_BUF
#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Copy environment variable NAME into stack buffer BUF via Safe CRT
 * getenv_s without heap allocation (sets BUF[0] = '\0' when unset or too long).
 * @param NAME Null-terminated environment variable name.
 * @param BUF Destination char buffer.
 * @param BUF_SZ Capacity of BUF in bytes.
 */
#define GREATEST_GETENV_BUF(NAME, BUF, BUF_SZ)                                 \
  do {                                                                         \
    size_t greatest_env_len_ = 0U;                                             \
    (BUF)[0] = '\0';                                                           \
    if (getenv_s(&greatest_env_len_, NULL, 0U, (NAME)) == 0 &&                 \
        greatest_env_len_ > 1U && greatest_env_len_ <= (BUF_SZ)) {             \
      if (getenv_s(&greatest_env_len_, (BUF), (BUF_SZ), (NAME)) != 0) {        \
        (BUF)[0] = '\0';                                                       \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Copy environment variable NAME into stack buffer BUF via standard C89
 * getenv without heap allocation (sets BUF[0] = '\0' when unset or too long).
 * @param NAME Null-terminated environment variable name.
 * @param BUF Destination char buffer.
 * @param BUF_SZ Capacity of BUF in bytes.
 */
#define GREATEST_GETENV_BUF(NAME, BUF, BUF_SZ)                                 \
  do {                                                                         \
    const char *greatest_ev_ = getenv((NAME));                                 \
    (BUF)[0] = '\0';                                                           \
    if (greatest_ev_ != NULL) {                                                \
      size_t greatest_el_ = strlen(greatest_ev_);                              \
      if (greatest_el_ > 0U && greatest_el_ < (BUF_SZ)) {                      \
        memcpy((BUF), greatest_ev_, greatest_el_ + 1U);                        \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#endif
#endif

#ifndef GREATEST_FILE_LINE_FMT
#if defined(_MSC_VER)
/** @brief Clickable Visual Studio Output/Error List file(line) format. */
#define GREATEST_FILE_LINE_FMT "%s(" GREATEST_UINT_FMT ")"
#else
/** @brief Clickable GCC/Clang/VS Code/CLion file:line format. */
#define GREATEST_FILE_LINE_FMT "%s:" GREATEST_UINT_FMT
#endif
#endif

#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Internal Safe CRT memory copy step used by greatest_memcpy().
 * @param DEST Validated destination buffer pointer.
 * @param DEST_SZ Validated destination buffer capacity in bytes.
 * @param SRC Validated source buffer pointer.
 * @param COUNT Validated non-zero byte count (<= DEST_SZ).
 */
#define GREATEST_RAW_MEMCPY(DEST, DEST_SZ, SRC, COUNT)                         \
  do {                                                                         \
    if (memcpy_s((DEST), (DEST_SZ), (SRC), (COUNT)) != 0) {                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Internal C89 memory copy step used by greatest_memcpy().
 * @param DEST Validated destination buffer pointer.
 * @param DEST_SZ Validated destination buffer capacity in bytes.
 * @param SRC Validated source buffer pointer.
 * @param COUNT Validated non-zero byte count (<= DEST_SZ).
 */
#define GREATEST_RAW_MEMCPY(DEST, DEST_SZ, SRC, COUNT)                         \
  memcpy((DEST), (SRC), (COUNT))
#endif

/**
 * @brief Bounds-checked memory copy returning greatest_err_t.
 * @param DEST Destination buffer pointer.
 * @param DEST_SZ Destination buffer capacity in bytes.
 * @param SRC Source buffer pointer.
 * @param COUNT Number of bytes to copy.
 */
#define GREATEST_MEMCPY(DEST, DEST_SZ, SRC, COUNT)                             \
  greatest_memcpy((DEST), (DEST_SZ), (SRC), (COUNT))

/** @brief Floating point type, for ASSERT_IN_RANGE. */
#ifndef GREATEST_FLOAT
/** @brief Default floating-point type for range assertions. */
#define GREATEST_FLOAT double
/** @brief Printf format string for GREATEST_FLOAT. */
#define GREATEST_FLOAT_FMT "%g"
#endif

#if defined(__GNUC__) || defined(__clang__)
/** @brief Extension qualifier suppressing C90 pedantic 64-bit diagnostics. */
#define GREATEST_GNUC_EXT __extension__
#else
/** @brief Empty extension qualifier on non-GNU compilers. */
#define GREATEST_GNUC_EXT
#endif

/**
 * @brief Internal formatted stream output wrapper permitting 64-bit format
 * specifiers under strict ISO C90 pedantic checking.
 */
#define GREATEST_FPRINTF_EXT GREATEST_GNUC_EXT GREATEST_FPRINTF

#if defined(_MSC_VER)
/** @brief Widest portable signed 64-bit integer type on MSVC. */
typedef __int64 greatest_i64_t;
/** @brief Widest portable unsigned 64-bit integer type on MSVC. */
typedef unsigned __int64 greatest_u64_t;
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
/** @brief Format specifier for void pointers. */
#define GREATEST_PTR_FMT "%p"
/** @brief Printf argument cast type matching GREATEST_SIZE_FMT on MSVC. */
typedef size_t greatest_size_fmt_t;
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
/** @brief Widest portable signed 64-bit integer type on LP64 targets. */
typedef long greatest_i64_t;
/** @brief Widest portable unsigned 64-bit integer type on LP64 targets. */
typedef unsigned long greatest_u64_t;
/** @brief Format specifier for signed 64-bit integer on LP64 targets. */
#define GREATEST_INT64_FMT "%ld"
/** @brief Format specifier for unsigned 64-bit integer on LP64 targets. */
#define GREATEST_UINT64_FMT "%lu"
#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) ||            \
    defined(__WATCOMC__) || defined(__MINGW32__)
/** @brief Widest portable signed 64-bit integer type. */
GREATEST_GNUC_EXT typedef long long greatest_i64_t;
/** @brief Widest portable unsigned 64-bit integer type. */
GREATEST_GNUC_EXT typedef unsigned long long greatest_u64_t;
#if defined(__MINGW32__) && !defined(_UCRT) &&                                 \
    (!defined(__USE_MINGW_ANSI_STDIO) || (__USE_MINGW_ANSI_STDIO + 0) == 0)
/** @brief Format specifier for signed 64-bit integer on MSVCRT MinGW. */
#define GREATEST_INT64_FMT "%I64d"
/** @brief Format specifier for unsigned 64-bit integer on MSVCRT MinGW. */
#define GREATEST_UINT64_FMT "%I64u"
#else
/** @brief Format specifier for signed 64-bit integer. */
#define GREATEST_INT64_FMT "%lld"
/** @brief Format specifier for unsigned 64-bit integer. */
#define GREATEST_UINT64_FMT "%llu"
#endif
#else
/** @brief Widest ISO C89 signed integer type. */
typedef long greatest_i64_t;
/** @brief Widest ISO C89 unsigned integer type. */
typedef unsigned long greatest_u64_t;
/** @brief Format specifier for widest ISO C89 signed integer. */
#define GREATEST_INT64_FMT "%ld"
/** @brief Format specifier for widest ISO C89 unsigned integer. */
#define GREATEST_UINT64_FMT "%lu"
#endif
#if defined(_WIN64)
/** @brief Format specifier for 64-bit size_t on LLP64 targets. */
#define GREATEST_SIZE_FMT GREATEST_UINT64_FMT
/** @brief Printf argument cast type matching GREATEST_SIZE_FMT on LLP64. */
typedef greatest_u64_t greatest_size_fmt_t;
#else
/** @brief Format specifier for size_t. */
#define GREATEST_SIZE_FMT "%lu"
/** @brief Printf argument cast type matching GREATEST_SIZE_FMT on C89. */
typedef unsigned long greatest_size_fmt_t;
#endif
/** @brief Format specifier for void pointers. */
#define GREATEST_PTR_FMT "%p"
#endif

#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Format an unsigned int into a stack buffer using Safe CRT on MSVC.
 * @param BUF Destination char array.
 * @param BUF_SZ Capacity of BUF in bytes.
 * @param VAL Unsigned int value to format.
 */
#define GREATEST_FMT_UINT_BUF(BUF, BUF_SZ, VAL)                                \
  do {                                                                         \
    if (sprintf_s((BUF), (BUF_SZ), GREATEST_UINT_FMT, (unsigned int)(VAL)) <   \
        0) {                                                                   \
      (BUF)[0] = '\0';                                                         \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Format an unsigned int into a stack buffer in pure C89 without
 * deprecated sprintf.
 * @param BUF Destination char array (>= 16 bytes).
 * @param BUF_SZ Capacity of BUF in bytes.
 * @param VAL Unsigned int value to format.
 */
#define GREATEST_FMT_UINT_BUF(BUF, BUF_SZ, VAL)                                \
  do {                                                                         \
    char greatest_rev_[16];                                                    \
    unsigned int greatest_v_ = (unsigned int)(VAL);                            \
    unsigned int greatest_n_ = 0U;                                             \
    unsigned int greatest_i_ = 0U;                                             \
    (BUF)[(BUF_SZ) - 1U] = '\0';                                               \
    do {                                                                       \
      greatest_rev_[greatest_n_] = (char)('0' + (int)(greatest_v_ % 10U));     \
      greatest_n_++;                                                           \
      greatest_v_ /= 10U;                                                      \
    } while (greatest_v_ > 0U);                                                \
    for (greatest_i_ = 0U; greatest_i_ < greatest_n_; greatest_i_++) {         \
      (BUF)[greatest_i_] = greatest_rev_[greatest_n_ - 1U - greatest_i_];      \
    }                                                                          \
    (BUF)[greatest_n_] = '\0';                                                 \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Size of buffer for test name + optional '_' separator and suffix. */
#ifndef GREATEST_TESTNAME_BUF_SIZE
/** @brief Capacity in bytes of greatest_info.name_buf. */
#define GREATEST_TESTNAME_BUF_SIZE 128
#endif

/** @brief Size of buffer storing parsed --gtest_filter / GREATEST_FILTER. */
#ifndef GREATEST_FILTER_BUF_SIZE
/** @brief Capacity in bytes of greatest_info.filter_buf. */
#define GREATEST_FILTER_BUF_SIZE 128
#endif

/** @brief Number of active heap allocations tracked simultaneously by OOM
 * tracker. */
#ifndef GREATEST_OOM_TRACK_SLOTS
#if GREATEST_IS_MSDOS
/** @brief Compact OOM tracking slot table capacity for 16-bit MS-DOS DGROUP. */
#define GREATEST_OOM_TRACK_SLOTS 32
#else
/** @brief Default OOM tracking slot table capacity on 32/64-bit targets. */
#define GREATEST_OOM_TRACK_SLOTS 128
#endif
#endif

/** @brief Upper bound on fault-injection iterations during an OOM sweep. */
#ifndef GREATEST_OOM_MAX_SWEEP_STEPS
#if GREATEST_IS_MSDOS
/** @brief Maximum OOM sweep iterations on MS-DOS targets. */
#define GREATEST_OOM_MAX_SWEEP_STEPS 512UL
#else
/** @brief Maximum OOM sweep iterations on 32/64-bit targets. */
#define GREATEST_OOM_MAX_SWEEP_STEPS 4096UL
#endif
#endif

/** @brief Maximum per-test LIFO deferred cleanup callbacks. */
#ifndef GREATEST_MAX_DEFERS
#if GREATEST_IS_MSDOS
/** @brief Compact LIFO defer capacity for 16-bit MS-DOS DGROUP. */
#define GREATEST_MAX_DEFERS 16
#else
/** @brief Default LIFO defer capacity on 32/64-bit targets. */
#define GREATEST_MAX_DEFERS 32
#endif
#endif

/** @brief Maximum call-stack breadcrumb depth recorded on CHECK_CALL failure.
 */
#ifndef GREATEST_MAX_TRACE_DEPTH
/** @brief Fixed call-stack breadcrumb capacity. */
#define GREATEST_MAX_TRACE_DEPTH 8
#endif

/** @brief Fixed event ring capacity for zero-allocation greatest_spy_t. */
#ifndef GREATEST_SPY_MAX_EVENTS
#if GREATEST_IS_MSDOS
/** @brief Compact spy event capacity for 16-bit MS-DOS DGROUP. */
#define GREATEST_SPY_MAX_EVENTS 32
#else
/** @brief Default spy event capacity on 32/64-bit targets. */
#define GREATEST_SPY_MAX_EVENTS 64
#endif
#endif

/** @brief Maximum spin iterations before greatest_lock_acquire reports
 * deadlock. */
#ifndef GREATEST_LOCK_MAX_SPINS
/** @brief Default bounded spin count for runner spinlock acquisition. */
#define GREATEST_LOCK_MAX_SPINS 4096UL
#endif

#ifndef GREATEST_RAW_LOCK_XCHG
#if GREATEST_IS_MSDOS ||                                                       \
    (defined(GREATEST_SINGLE_THREADED) && GREATEST_SINGLE_THREADED)
/**
 * @brief Single-threaded non-atomic lock exchange fallback.
 * @param LOCK_PTR Pointer to volatile long lock variable.
 * @param VAL New lock state value (0L or 1L).
 * @param OUT_PREV Destination long variable receiving previous state.
 */
#define GREATEST_RAW_LOCK_XCHG(LOCK_PTR, VAL, OUT_PREV)                        \
  do {                                                                         \
    (OUT_PREV) = *(LOCK_PTR);                                                  \
    *(LOCK_PTR) = (VAL);                                                       \
  } while (GREATEST_WHILE_0)
#elif defined(_MSC_VER) && _MSC_VER >= 1400
#if defined(_M_X64)
/**
 * @brief Forward-declared MSVC _InterlockedExchange intrinsic on x64 without
 * windows.h or intrin.h.
 * @param target Pointer to volatile long lock word.
 * @param value New lock value.
 * @return Previous lock value.
 */
long _InterlockedExchange(long volatile *target, long value);
#else
/**
 * @brief Forward-declared MSVC _InterlockedExchange intrinsic without windows.h
 * or intrin.h.
 * @param target Pointer to volatile long lock word.
 * @param value New lock value.
 * @return Previous lock value.
 */
long __cdecl _InterlockedExchange(long volatile *target, long value);
#endif
#if !defined(_M_CEE_PURE) && !defined(_M_CEE)
#pragma intrinsic(_InterlockedExchange)
#endif
/**
 * @brief Atomic lock exchange via MSVC _InterlockedExchange (zero windows.h).
 * @param LOCK_PTR Pointer to volatile long lock variable.
 * @param VAL New lock state value (0L or 1L).
 * @param OUT_PREV Destination long variable receiving previous state.
 */
#define GREATEST_RAW_LOCK_XCHG(LOCK_PTR, VAL, OUT_PREV)                        \
  ((OUT_PREV) = _InterlockedExchange((LOCK_PTR), (VAL)))
#elif defined(__GNUC__) || defined(__clang__)
/**
 * @brief Atomic lock exchange via GCC/Clang __sync builtins.
 * @param LOCK_PTR Pointer to volatile long lock variable.
 * @param VAL New lock state value (0L or 1L).
 * @param OUT_PREV Destination long variable receiving previous state.
 */
#define GREATEST_RAW_LOCK_XCHG(LOCK_PTR, VAL, OUT_PREV)                        \
  do {                                                                         \
    __sync_synchronize();                                                      \
    (OUT_PREV) = __sync_lock_test_and_set((LOCK_PTR), (VAL));                  \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Portable C89 lock exchange fallback when intrinsics are unavailable.
 * @param LOCK_PTR Pointer to volatile long lock variable.
 * @param VAL New lock state value (0L or 1L).
 * @param OUT_PREV Destination long variable receiving previous state.
 */
#define GREATEST_RAW_LOCK_XCHG(LOCK_PTR, VAL, OUT_PREV)                        \
  do {                                                                         \
    (OUT_PREV) = *(LOCK_PTR);                                                  \
    *(LOCK_PTR) = (VAL);                                                       \
  } while (GREATEST_WHILE_0)
#endif
#endif /* GREATEST_RAW_LOCK_XCHG */

#ifndef GREATEST_RAW_WALL_MS
#if defined(_WIN32) && !GREATEST_IS_MSDOS
#if defined(_WINDOWS_) || defined(_WINBASE_) || defined(_PROFILEAPI_H_)
/**
 * @brief Win32 QueryPerformanceCounter wall-clock query when Win32 headers are
 * already present.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_RAW_WALL_MS(OUT_MS)                                           \
  do {                                                                         \
    LARGE_INTEGER greatest_qpc_c;                                              \
    LARGE_INTEGER greatest_qpc_f;                                              \
    if (!QueryPerformanceFrequency(&greatest_qpc_f) ||                         \
        greatest_qpc_f.QuadPart <= 0 ||                                        \
        !QueryPerformanceCounter(&greatest_qpc_c)) {                           \
      return GREATEST_ERR_IO;                                                  \
    }                                                                          \
    *(OUT_MS) =                                                                \
        (unsigned long)(((greatest_qpc_c.QuadPart / greatest_qpc_f.QuadPart) * \
                         1000) +                                               \
                        (((greatest_qpc_c.QuadPart %                           \
                           greatest_qpc_f.QuadPart) *                          \
                          1000) /                                              \
                         greatest_qpc_f.QuadPart));                            \
  } while (GREATEST_WHILE_0)
#else
/** @brief Forward-declared Win32 LARGE_INTEGER union tag without windows.h. */
union _LARGE_INTEGER;
/** @brief Win32 DLL import calling convention prefix without windows.h. */
#define GREATEST_WIN32_DLLIMPORT __declspec(dllimport) int __stdcall
/**
 * @brief Forward-declared Win32 QueryPerformanceCounter without windows.h
 * (signature-compatible if winsock2.h or windows.h is included later).
 * @param p Output 64-bit tick counter union pointer.
 * @return Non-zero on success.
 */
GREATEST_WIN32_DLLIMPORT QueryPerformanceCounter(union _LARGE_INTEGER *p);
/**
 * @brief Forward-declared Win32 QueryPerformanceFrequency without windows.h
 * (signature-compatible if winsock2.h or windows.h is included later).
 * @param p Output 64-bit ticks-per-second union pointer.
 * @return Non-zero on success.
 */
GREATEST_WIN32_DLLIMPORT QueryPerformanceFrequency(union _LARGE_INTEGER *p);
/**
 * @brief Win32 QueryPerformanceCounter wall-clock query without windows.h.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_RAW_WALL_MS(OUT_MS)                                           \
  do {                                                                         \
    greatest_i64_t greatest_qpc_c = (greatest_i64_t)0;                         \
    greatest_i64_t greatest_qpc_f = (greatest_i64_t)0;                         \
    if (!QueryPerformanceFrequency(                                            \
            (union _LARGE_INTEGER *)(void *)&greatest_qpc_f) ||                \
        greatest_qpc_f <= (greatest_i64_t)0 ||                                 \
        !QueryPerformanceCounter(                                              \
            (union _LARGE_INTEGER *)(void *)&greatest_qpc_c)) {                \
      return GREATEST_ERR_IO;                                                  \
    }                                                                          \
    *(OUT_MS) = (unsigned long)(((greatest_qpc_c / greatest_qpc_f) *           \
                                 (greatest_i64_t)1000) +                       \
                                (((greatest_qpc_c % greatest_qpc_f) *          \
                                  (greatest_i64_t)1000) /                      \
                                 greatest_qpc_f));                             \
  } while (GREATEST_WHILE_0)
#endif
#elif GREATEST_USE_TIME
/**
 * @brief Standard C89 clock()-backed millisecond timer query.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_RAW_WALL_MS(OUT_MS)                                           \
  do {                                                                         \
    clock_t greatest_wc_t = GREATEST_CLOCK();                                  \
    if (greatest_wc_t == ((clock_t)(-1))) {                                    \
      return GREATEST_ERR_IO;                                                  \
    }                                                                          \
    *(OUT_MS) = (unsigned long)(((double)greatest_wc_t * 1000.0) /             \
                                (double)CLOCKS_PER_SEC);                       \
  } while (GREATEST_WHILE_0)
#else
/**
 * @brief Zero-time fallback when GREATEST_USE_TIME is 0.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_RAW_WALL_MS(OUT_MS) (*(OUT_MS) = 0UL)
#endif
#endif /* GREATEST_RAW_WALL_MS */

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
 * @brief Define a suite function with upstream-compatible void signature.
 * Internal greatest_err_t errors percolate automatically via
 * greatest_info.suite_err into greatest_run_suite(). (The prototype duplication
 * is intentional -- it eliminates a warning from -Wmissing-declarations.)
 * @param NAME Identifier of the suite function.
 */
#define GREATEST_SUITE(NAME)                                                   \
  void NAME(void);                                                             \
  void NAME(void)

/**
 * @brief Declare a suite provided by another compilation unit.
 * @param NAME Identifier of the external suite function.
 */
#define GREATEST_SUITE_EXTERN(NAME) void NAME(void)

/**
 * @brief Start defining a test function.
 * The arguments are not included, to allow parametric testing.
 */
#define GREATEST_TEST NO_DISCARD static greatest_test_res

/**
 * @brief Execute an enum-returning runner expression, percolating failures into
 * greatest_info.suite_err when inside a SUITE body or exiting at top level.
 * @param FUNC_STR String literal naming the underlying greatest_* function.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_RUNNER_CALL(FUNC_STR, EXPR)                                   \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      greatest_err_t greatest_rc_call = (EXPR);                                \
      if (greatest_rc_call != GREATEST_ERR_SUCCESS) {                          \
        if (greatest_info.in_suite != 0U &&                                    \
            greatest_info.running_test == 0U) {                                \
          greatest_info.suite_err = greatest_rc_call;                          \
        } else {                                                               \
          GREATEST_FPRINTF(GREATEST_STDERR,                                    \
                           FUNC_STR " failed: " GREATEST_INT_FMT "\n",         \
                           (int)greatest_rc_call);                             \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Percolate a greatest_err_t expression out of a void SUITE body early.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_SUITE_TRY(EXPR)                                               \
  do {                                                                         \
    volatile greatest_err_t greatest_stry_rc = (EXPR);                         \
    if (greatest_stry_rc != GREATEST_ERR_SUCCESS) {                            \
      greatest_info.suite_err = greatest_stry_rc;                              \
      return;                                                                  \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Abort a void SUITE body immediately with an explicit greatest_err_t.
 * @param ERR Error code of type greatest_err_t.
 */
#define GREATEST_SUITE_FAIL(ERR)                                               \
  GREATEST_SUITE_TRY((ERR) != GREATEST_ERR_SUCCESS ? (ERR)                     \
                                                   : GREATEST_ERR_FAILURE)

/**
 * @brief Percolate a greatest_err_t expression inside a macro-defined callback.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_CB_TRY(EXPR)                                                  \
  do {                                                                         \
    volatile greatest_err_t greatest_cbtry_rc = (EXPR);                        \
    if (greatest_cbtry_rc != GREATEST_ERR_SUCCESS) {                           \
      greatest_info.cb_err = greatest_cbtry_rc;                                \
      return;                                                                  \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Define a zero-return per-test setup callback without udata parameter.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SETUP_CB(NAME)                                                \
  static void greatest_setup_body_##NAME(void);                                \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_setup_body_##NAME();                                              \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_setup_body_##NAME(void)

/**
 * @brief Define a zero-return per-test setup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SETUP_CB_ARG(NAME, ARG)                                       \
  static void greatest_setup_body_##NAME(void *ARG);                           \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_setup_body_##NAME(greatest_cb_u);                                 \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_setup_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return per-test teardown callback without udata
 * parameter.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_TEARDOWN_CB(NAME)                                             \
  static void greatest_teardown_body_##NAME(void);                             \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_teardown_body_##NAME();                                           \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_teardown_body_##NAME(void)

/**
 * @brief Define a zero-return per-test teardown callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_TEARDOWN_CB_ARG(NAME, ARG)                                    \
  static void greatest_teardown_body_##NAME(void *ARG);                        \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_teardown_body_##NAME(greatest_cb_u);                              \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_teardown_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return suite-level setup callback without udata.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SUITE_SETUP_CB(NAME)                                          \
  static void greatest_ssetup_body_##NAME(void);                               \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_ssetup_body_##NAME();                                             \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_ssetup_body_##NAME(void)

/**
 * @brief Define a zero-return suite-level setup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SUITE_SETUP_CB_ARG(NAME, ARG)                                 \
  static void greatest_ssetup_body_##NAME(void *ARG);                          \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_ssetup_body_##NAME(greatest_cb_u);                                \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_ssetup_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return suite-level teardown callback without udata.
 * @param NAME Static callback function identifier.
 */
#define GREATEST_SUITE_TEARDOWN_CB(NAME)                                       \
  static void greatest_steardown_body_##NAME(void);                            \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_udata_last = greatest_cb_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_steardown_body_##NAME();                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_steardown_body_##NAME(void)

/**
 * @brief Define a zero-return suite-level teardown callback receiving void
 * *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * user data.
 */
#define GREATEST_SUITE_TEARDOWN_CB_ARG(NAME, ARG)                              \
  static void greatest_steardown_body_##NAME(void *ARG);                       \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_steardown_body_##NAME(greatest_cb_u);                             \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_steardown_body_##NAME(void *ARG)

/**
 * @brief Define a zero-return LIFO DEFER cleanup callback receiving void *ARG.
 * @param NAME Static callback function identifier.
 * @param ARG Parameter identifier for void * resource pointer.
 */
#define GREATEST_DEFER_CB(NAME, ARG)                                           \
  static void greatest_defer_body_##NAME(void *ARG);                           \
  NO_DISCARD static greatest_err_t NAME(void *greatest_cb_u) {                 \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    greatest_defer_body_##NAME(greatest_cb_u);                                 \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static void greatest_defer_body_##NAME(void *ARG)

/**
 * @brief Define an upstream-style enum-to-string callback returning const char
 * * while validating out_str and percolating greatest_err_t under the hood.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for int enum value.
 */
#define GREATEST_ENUM_STR_CB(NAME, VAL_ARG)                                    \
  static const char *greatest_enum_body_##NAME(int VAL_ARG);                   \
  NO_DISCARD static greatest_err_t NAME(int greatest_ev,                       \
                                        const char **greatest_out_str) {       \
    if (greatest_out_str == NULL) {                                            \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *greatest_out_str = greatest_enum_body_##NAME(greatest_ev);                \
    return *greatest_out_str != NULL ? GREATEST_ERR_SUCCESS                    \
                                     : GREATEST_ERR_FAILURE;                   \
  }                                                                            \
  static const char *greatest_enum_body_##NAME(int VAL_ARG)

/**
 * @brief Define an upstream-style custom equality callback returning non-zero
 * when equal (without udata parameter), wrapping greatest_equal_cb under the
 * hood.
 * @param NAME Static callback function identifier.
 * @param EXP_ARG Parameter identifier for expected const void * pointer.
 * @param GOT_ARG Parameter identifier for actual const void * pointer.
 */
#define GREATEST_EQUAL_CB(NAME, EXP_ARG, GOT_ARG)                              \
  static int greatest_eq_body_##NAME(const void *EXP_ARG,                      \
                                     const void *GOT_ARG);                     \
  NO_DISCARD static greatest_err_t NAME(                                       \
      const void *greatest_eq_e, const void *greatest_eq_g,                    \
      void *greatest_eq_u, int *greatest_out_eq) {                             \
    if (greatest_out_eq == NULL || greatest_eq_e == NULL ||                    \
        greatest_eq_g == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_udata_last = greatest_eq_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    *greatest_out_eq = greatest_eq_body_##NAME(greatest_eq_e, greatest_eq_g);  \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG)

/**
 * @brief Define an upstream-style custom equality callback with void
 * *UDATA_ARG.
 * @param NAME Static callback function identifier.
 * @param EXP_ARG Parameter identifier for expected const void * pointer.
 * @param GOT_ARG Parameter identifier for actual const void * pointer.
 * @param UDATA_ARG Parameter identifier for void * closure pointer.
 */
#define GREATEST_EQUAL_CB_UDATA(NAME, EXP_ARG, GOT_ARG, UDATA_ARG)             \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG, \
                                     void *UDATA_ARG);                         \
  NO_DISCARD static greatest_err_t NAME(                                       \
      const void *greatest_eq_e, const void *greatest_eq_g,                    \
      void *greatest_eq_u, int *greatest_out_eq) {                             \
    if (greatest_out_eq == NULL || greatest_eq_e == NULL ||                    \
        greatest_eq_g == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    *greatest_out_eq =                                                         \
        greatest_eq_body_##NAME(greatest_eq_e, greatest_eq_g, greatest_eq_u);  \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_eq_body_##NAME(const void *EXP_ARG, const void *GOT_ARG, \
                                     void *UDATA_ARG)

/**
 * @brief Define an upstream-style custom value printer returning printf int
 * status (without udata parameter), wrapping greatest_printf_cb under the hood.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for const void * value pointer.
 */
#define GREATEST_PRINTF_CB(NAME, VAL_ARG)                                      \
  static int greatest_pr_body_##NAME(const void *VAL_ARG);                     \
  NO_DISCARD static greatest_err_t NAME(const void *greatest_pr_v,             \
                                        void *greatest_pr_u) {                 \
    if (greatest_pr_v == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_udata_last = greatest_pr_u;                               \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    if (greatest_pr_body_##NAME(greatest_pr_v) < 0) {                          \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_pr_body_##NAME(const void *VAL_ARG)

/**
 * @brief Define an upstream-style custom value printer with void *UDATA_ARG.
 * @param NAME Static callback function identifier.
 * @param VAL_ARG Parameter identifier for const void * value pointer.
 * @param UDATA_ARG Parameter identifier for void * closure pointer.
 */
#define GREATEST_PRINTF_CB_UDATA(NAME, VAL_ARG, UDATA_ARG)                     \
  static int greatest_pr_body_##NAME(const void *VAL_ARG, void *UDATA_ARG);    \
  NO_DISCARD static greatest_err_t NAME(const void *greatest_pr_v,             \
                                        void *greatest_pr_u) {                 \
    if (greatest_pr_v == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    greatest_info.cb_err = GREATEST_ERR_SUCCESS;                               \
    if (greatest_pr_body_##NAME(greatest_pr_v, greatest_pr_u) < 0) {           \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return greatest_info.cb_err;                                               \
  }                                                                            \
  static int greatest_pr_body_##NAME(const void *VAL_ARG, void *UDATA_ARG)

/**
 * @brief Initialize greatest global runner state and exit on failure.
 */
#define GREATEST_INIT() GREATEST_RUNNER_CALL("greatest_init", greatest_init())

/**
 * @brief Print summary report and exit on failure.
 */
#define GREATEST_PRINT_REPORT()                                                \
  GREATEST_RUNNER_CALL("greatest_print_report", greatest_print_report())

/**
 * @brief Populate a struct greatest_report_t summary and handle errors.
 * @param REPORT_PTR Pointer to struct greatest_report_t destination.
 */
#define GREATEST_GET_REPORT(REPORT_PTR)                                        \
  do {                                                                         \
    greatest_err_t greatest_grep_rc = greatest_get_report(REPORT_PTR);         \
    if (greatest_grep_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_HANDLE_RC("greatest_get_report", greatest_grep_rc);             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Evaluate to non-zero when all executed tests passed (0 failures).
 */
#define GREATEST_ALL_PASSED()                                                  \
  ((greatest_all_passed(&greatest_info.all_passed) == GREATEST_ERR_SUCCESS &&  \
    greatest_info.all_passed != 0)                                             \
       ? 1                                                                     \
       : 0)

/**
 * @brief Query active verbosity level as an unsigned int expression.
 */
#define GREATEST_GET_VERBOSITY() ((unsigned int)greatest_info.verbosity)

/**
 * @brief Register a setup callback and percolate/exit on failure.
 * @param CB Setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SETUP_CB(CB, UDATA)                                       \
  GREATEST_RUNNER_CALL("greatest_set_setup_cb",                                \
                       greatest_set_setup_cb((CB), (UDATA)))

/**
 * @brief Register a teardown callback and percolate/exit on failure.
 * @param CB Teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_TEARDOWN_CB(CB, UDATA)                                    \
  GREATEST_RUNNER_CALL("greatest_set_teardown_cb",                             \
                       greatest_set_teardown_cb((CB), (UDATA)))

/**
 * @brief Register a suite-level setup callback and percolate/exit on failure.
 * @param CB Suite setup callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_SETUP_CB(CB, UDATA)                                 \
  GREATEST_RUNNER_CALL("greatest_set_suite_setup_cb",                          \
                       greatest_set_suite_setup_cb((CB), (UDATA)))

/**
 * @brief Register a suite-level teardown callback and percolate/exit on
 * failure.
 * @param CB Suite teardown callback function pointer.
 * @param UDATA User data pointer passed to callback.
 */
#define GREATEST_SET_SUITE_TEARDOWN_CB(CB, UDATA)                              \
  GREATEST_RUNNER_CALL("greatest_set_suite_teardown_cb",                       \
                       greatest_set_suite_teardown_cb((CB), (UDATA)))

/**
 * @brief Set suite substring filter in one line.
 * @param FILTER Suite filter string (or NULL to clear).
 */
#define GREATEST_SET_SUITE_FILTER(FILTER)                                      \
  GREATEST_RUNNER_CALL("greatest_set_suite_filter",                            \
                       greatest_set_suite_filter(FILTER))

/**
 * @brief Set test substring filter in one line.
 * @param FILTER Test filter string (or NULL to clear).
 */
#define GREATEST_SET_TEST_FILTER(FILTER)                                       \
  GREATEST_RUNNER_CALL("greatest_set_test_filter",                             \
                       greatest_set_test_filter(FILTER))

/**
 * @brief Set test exclusion substring filter in one line.
 * @param FILTER Exclusion filter string (or NULL to clear).
 */
#define GREATEST_SET_TEST_EXCLUDE(FILTER)                                      \
  GREATEST_RUNNER_CALL("greatest_set_test_exclude",                            \
                       greatest_set_test_exclude(FILTER))

/**
 * @brief Apply a GoogleTest Suite.Test:-Exclude filter pattern in one line.
 * @param PATTERN Null-terminated GTest filter pattern.
 */
#define GREATEST_SET_GTEST_FILTER(PATTERN)                                     \
  GREATEST_RUNNER_CALL("greatest_set_gtest_filter",                            \
                       greatest_set_gtest_filter(PATTERN))

/**
 * @brief Enable exact name matching for suite and test filters in one line.
 */
#define GREATEST_SET_EXACT_NAME_MATCH()                                        \
  GREATEST_RUNNER_CALL("greatest_set_exact_name_match",                        \
                       greatest_set_exact_name_match())

/**
 * @brief Enable stop-at-first-failure mode in one line.
 */
#define GREATEST_STOP_AT_FIRST_FAIL()                                          \
  GREATEST_RUNNER_CALL("greatest_stop_at_first_fail",                          \
                       greatest_stop_at_first_fail())

/**
 * @brief Enable abort-on-failure mode in one line.
 */
#define GREATEST_ENABLE_ABORT_ON_FAIL()                                        \
  GREATEST_RUNNER_CALL("greatest_abort_on_fail", greatest_abort_on_fail())

/**
 * @brief Enable dry-run test listing mode in one line.
 */
#define GREATEST_SET_LIST_ONLY()                                               \
  GREATEST_RUNNER_CALL("greatest_list_only", greatest_list_only())

/**
 * @brief Set runner verbosity level in one line.
 * @param LEVEL Verbosity level (0..255).
 */
#define GREATEST_SET_VERBOSITY(LEVEL)                                          \
  GREATEST_RUNNER_CALL("greatest_set_verbosity", greatest_set_verbosity(LEVEL))

/**
 * @brief Enable a greatest_flag_t runner flag bit in one line.
 * @param FLAG Flag bitmask value.
 */
#define GREATEST_SET_FLAG(FLAG)                                                \
  GREATEST_RUNNER_CALL("greatest_set_flag", greatest_set_flag(FLAG))

/**
 * @brief Set the dynamic suffix for the next executed test in one line.
 * @param SUFFIX Null-terminated suffix string (or NULL to clear).
 */
#define GREATEST_SET_TEST_SUFFIX(SUFFIX)                                       \
  GREATEST_RUNNER_CALL("greatest_set_test_suffix",                             \
                       greatest_set_test_suffix(SUFFIX))

/**
 * @brief Enable or disable golden snapshot file update mode in one line.
 * @param ENABLE Non-zero to update snapshots, 0 to verify snapshots.
 */
#define GREATEST_SET_UPDATE_SNAPSHOTS(ENABLE)                                  \
  GREATEST_RUNNER_CALL("greatest_set_update_snapshots",                        \
                       greatest_set_update_snapshots(ENABLE))

/**
 * @brief Select active structured output report format in one line.
 * @param FMT Output format enum of type greatest_output_fmt_t.
 */
#define GREATEST_SET_OUTPUT_FORMAT(FMT)                                        \
  GREATEST_RUNNER_CALL("greatest_set_output_format",                           \
                       greatest_set_output_format(FMT))

/**
 * @brief Open a structured report output file in one line.
 * @param PATH Destination file path (use FAT16 8.3 names when targeting DOS).
 * @param FMT Output format enum of type greatest_output_fmt_t.
 */
#define GREATEST_OPEN_REPORT_FILE(PATH, FMT)                                   \
  GREATEST_RUNNER_CALL("greatest_open_report_file",                            \
                       greatest_open_report_file((PATH), (FMT)))

/**
 * @brief Close any owned structured report output file in one line.
 */
#define GREATEST_CLOSE_REPORT_FILE()                                           \
  GREATEST_RUNNER_CALL("greatest_close_report_file",                           \
                       greatest_close_report_file())

/**
 * @brief Apply GREATEST_* / GTEST_* / TEAMCITY_* environment variables in one
 * line.
 */
#define GREATEST_APPLY_ENV()                                                   \
  GREATEST_RUNNER_CALL("greatest_apply_env", greatest_apply_env())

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
 * @brief Register a heap pointer to be released via GREATEST_FREE at test end.
 * @param PTR Heap pointer to free in LIFO order.
 */
#define GREATEST_DEFER_FREE(PTR) GREATEST_DEFER(greatest_defer_free_cb, (PTR))

/**
 * @brief Execute a greatest_err_t helper inside a TEST, failing the test on
 * non-zero return without incrementing the assertion counter.
 * @param EXPR Expression evaluating to greatest_err_t.
 */
#define GREATEST_TRY(EXPR)                                                     \
  do {                                                                         \
    greatest_err_t greatest_try_rc = (EXPR);                                   \
    if (greatest_try_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("GREATEST_TRY failed");                                   \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/** @brief Reset OOM rules and tracked heap counters inside a TEST. */
#define GREATEST_OOM_RESET() GREATEST_TRY(greatest_oom_reset())
/**
 * @brief Arm OOM fault at 1-based allocation K inside a TEST.
 * @param K 1-based allocation index (0 disables).
 * @param STICKY 1 for sticky mode, 0 for single-shot mode.
 */
#define GREATEST_OOM_FAIL_AFTER(K, STICKY)                                     \
  GREATEST_TRY(greatest_oom_fail_after((K), (STICKY)))
/**
 * @brief Arm periodic OOM fault every PERIOD allocations inside a TEST.
 * @param PERIOD Allocation cadence (0 disables).
 */
#define GREATEST_OOM_FAIL_EVERY(PERIOD)                                        \
  GREATEST_TRY(greatest_oom_fail_every(PERIOD))
/**
 * @brief Cap maximum single tracked allocation size inside a TEST.
 * @param BYTES Max bytes per single allocation (0 = unlimited).
 */
#define GREATEST_OOM_SET_MAX_SINGLE(BYTES)                                     \
  GREATEST_TRY(greatest_oom_set_max_single(BYTES))
/**
 * @brief Cap total live tracked heap budget inside a TEST.
 * @param BYTES Max live heap bytes (0 = unlimited).
 */
#define GREATEST_OOM_SET_BUDGET(BYTES)                                         \
  GREATEST_TRY(greatest_oom_set_budget(BYTES))
/**
 * @brief Populate a greatest_allocator_t vtable bound to the OOM tracker.
 * @param OUT_AL Pointer to greatest_allocator_t destination.
 */
#define GREATEST_OOM_GET_ALLOCATOR(OUT_AL)                                     \
  GREATEST_TRY(greatest_oom_get_allocator(OUT_AL))
/**
 * @brief Allocate tracked memory inside a TEST, failing the test on OOM.
 * @param SZ Number of bytes to allocate.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_ALLOC(SZ, OUT_PTR)                                        \
  GREATEST_TRY(GREATEST_TRACK_ALLOC((SZ), (OUT_PTR)))
/**
 * @brief Zero-allocate tracked array memory inside a TEST, failing on OOM.
 * @param N Element count.
 * @param SZ Element size in bytes.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_CALLOC(N, SZ, OUT_PTR)                                    \
  GREATEST_TRY(GREATEST_TRACK_CALLOC((N), (SZ), (OUT_PTR)))
/**
 * @brief Reallocate tracked memory inside a TEST, failing on OOM.
 * @param PTR Existing tracked pointer (or NULL).
 * @param SZ New size in bytes.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_OOM_REALLOC(PTR, SZ, OUT_PTR)                                 \
  GREATEST_TRY(GREATEST_TRACK_REALLOC((PTR), (SZ), (OUT_PTR)))
/**
 * @brief Free tracked memory inside a TEST, failing on double/invalid free.
 * @param PTR Tracked pointer to release.
 */
#define GREATEST_OOM_FREE(PTR) GREATEST_TRY(GREATEST_TRACK_FREE(PTR))

/**
 * @brief Initialize a greatest_spy_t call-sequence ring inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 */
#define GREATEST_SPY_INIT(SPY) GREATEST_TRY(greatest_spy_init(SPY))
/**
 * @brief Clear a greatest_spy_t call-sequence ring inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 */
#define GREATEST_SPY_CLEAR(SPY) GREATEST_TRY(greatest_spy_clear(SPY))
/**
 * @brief Record an event name into a greatest_spy_t inside a TEST.
 * @param SPY Pointer to greatest_spy_t.
 * @param EVENT Static/persistent event label string.
 */
#define GREATEST_SPY_RECORD(SPY, EVENT)                                        \
  GREATEST_TRY(greatest_spy_record((SPY), (EVENT)))

/**
 * @brief Initialize a deterministic greatest_vclock_t inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param SEC Initial whole seconds.
 * @param NSEC Initial sub-second nanoseconds.
 */
#define GREATEST_VCLOCK_INIT(CLK, SEC, NSEC)                                   \
  GREATEST_TRY(greatest_vclock_init((CLK), (SEC), (NSEC)))
/**
 * @brief Advance a greatest_vclock_t by milliseconds inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param MS Milliseconds to add.
 */
#define GREATEST_VCLOCK_ADVANCE_MS(CLK, MS)                                    \
  GREATEST_TRY(greatest_vclock_advance_ms((CLK), (MS)))
/**
 * @brief Advance a greatest_vclock_t by microseconds inside a TEST.
 * @param CLK Pointer to greatest_vclock_t.
 * @param US Microseconds to add.
 */
#define GREATEST_VCLOCK_ADVANCE_US(CLK, US)                                    \
  GREATEST_TRY(greatest_vclock_advance_us((CLK), (US)))
/**
 * @brief Query elapsed milliseconds from a greatest_vclock_t inside a TEST.
 * @param CLK Pointer to const greatest_vclock_t.
 * @param OUT_MS Pointer to unsigned long output milliseconds.
 */
#define GREATEST_VCLOCK_NOW_MS(CLK, OUT_MS)                                    \
  GREATEST_TRY(greatest_vclock_now_ms((CLK), (OUT_MS)))

/**
 * @brief Initialize a greatest_mock_stream_t duplex stream inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param RX Readable byte buffer (or NULL when RX_LEN == 0).
 * @param RX_LEN Readable byte length.
 * @param TX Writable byte buffer (or NULL when TX_CAP == 0).
 * @param TX_CAP Writable buffer capacity.
 */
#define GREATEST_MOCK_STREAM_INIT(S, RX, RX_LEN, TX, TX_CAP)                   \
  GREATEST_TRY(greatest_mock_stream_init((S), (RX), (RX_LEN), (TX), (TX_CAP)))
/**
 * @brief Configure per-call read/write chunk caps on a mock stream in a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param MAX_RD Maximum bytes per read (0 = unlimited).
 * @param MAX_WR Maximum bytes per write (0 = unlimited).
 */
#define GREATEST_MOCK_STREAM_SET_CHUNKING(S, MAX_RD, MAX_WR)                   \
  GREATEST_TRY(greatest_mock_stream_set_chunking((S), (MAX_RD), (MAX_WR)))
/**
 * @brief Arm deterministic I/O fault injection on a mock stream in a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param AT_OP 1-based operation index at which to fail (0 = disabled).
 * @param ERR Error enum returned when AT_OP is reached.
 */
#define GREATEST_MOCK_STREAM_INJECT_FAULT(S, AT_OP, ERR)                       \
  GREATEST_TRY(greatest_mock_stream_inject_fault((S), (AT_OP), (ERR)))
/**
 * @brief Read bytes from a greatest_mock_stream_t inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param DST Destination buffer.
 * @param MAX_LEN Maximum bytes to read.
 * @param OUT_GOT Pointer to size_t receiving bytes transferred.
 */
#define GREATEST_MOCK_STREAM_READ(S, DST, MAX_LEN, OUT_GOT)                    \
  GREATEST_TRY(greatest_mock_stream_read((S), (DST), (MAX_LEN), (OUT_GOT)))
/**
 * @brief Write bytes into a greatest_mock_stream_t inside a TEST.
 * @param S Pointer to greatest_mock_stream_t.
 * @param SRC Source byte buffer.
 * @param LEN Number of bytes requested to write.
 * @param OUT_WROTE Pointer to size_t receiving bytes transferred.
 */
#define GREATEST_MOCK_STREAM_WRITE(S, SRC, LEN, OUT_WROTE)                     \
  GREATEST_TRY(greatest_mock_stream_write((S), (SRC), (LEN), (OUT_WROTE)))

/**
 * @brief Emit a CTest/CDash integer `<DartMeasurement>` tag inside a TEST.
 * @param NAME Measurement tag name.
 * @param VAL Signed long integer measurement value.
 */
#define GREATEST_EMIT_DART_INT(NAME, VAL)                                      \
  GREATEST_TRY(greatest_emit_dart_int((NAME), (VAL)))
/**
 * @brief Emit a CTest/CDash floating-point `<DartMeasurement>` tag inside a
 * TEST.
 * @param NAME Measurement tag name.
 * @param VAL Floating-point measurement value.
 */
#define GREATEST_EMIT_DART_FLOAT(NAME, VAL)                                    \
  GREATEST_TRY(greatest_emit_dart_float((NAME), (VAL)))
/**
 * @brief Emit a CTest/CDash text `<DartMeasurement>` tag inside a TEST.
 * @param NAME Measurement tag name.
 * @param VAL Null-terminated measurement text value.
 */
#define GREATEST_EMIT_DART_TEXT(NAME, VAL)                                     \
  GREATEST_TRY(greatest_emit_dart_text((NAME), (VAL)))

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
 * @brief Route a non-zero greatest_err_t into greatest_info.suite_err inside
 * an active SUITE body or exit at top level.
 * @param FUNC_STR String literal naming the failed greatest_* API.
 * @param RC Non-zero greatest_err_t error code.
 */
#define GREATEST_HANDLE_RC(FUNC_STR, RC)                                       \
  do {                                                                         \
    if (greatest_info.in_suite != 0U && greatest_info.running_test == 0U) {    \
      greatest_info.suite_err = (RC);                                          \
    } else {                                                                   \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       FUNC_STR " failed: " GREATEST_INT_FMT "\n", (int)(RC)); \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Run a test in the current suite.
 * @param TEST Identifier of the zero-argument test function.
 */
#define GREATEST_RUN_TEST(TEST)                                                \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST();                                                        \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Ignore a test, don't warn about it being unused.
 * @param TEST Identifier of the test function to reference without running.
 */
#define GREATEST_IGNORE_TEST(TEST)                                             \
  GREATEST_RUNNER_CALL("greatest_ignore_test_fn",                              \
                       greatest_ignore_test_fn(0, &(TEST)))

/**
 * @brief Run a test in the current suite with one void * argument,
 * which can be a pointer to a struct with multiple arguments.
 * @param TEST Identifier of the single-argument test function.
 * @param ENV Closure argument passed to TEST.
 */
#define GREATEST_RUN_TEST1(TEST, ENV)                                          \
  do {                                                                         \
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST(ENV);                                                     \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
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
    GREATEST_SET_TEST_SUFFIX(SUFFIX);                                          \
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
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#CB, &greatest_should_run);                        \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        unsigned long greatest_oom_steps = 0UL;                                \
        greatest_err_t greatest_sweep_rc = greatest_run_oom_sweep(             \
            (CB), (UDATA), (STICKY), &greatest_oom_steps);                     \
        greatest_test_res res =                                                \
            (greatest_sweep_rc == GREATEST_ERR_SUCCESS)                        \
                ? GREATEST_TEST_RES_PASS                                       \
                : greatest_record_fail(__FILE__, (unsigned int)__LINE__,       \
                                       "exhaustive OOM sweep failed");         \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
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
    if (greatest_info.in_suite == 0U || greatest_info.running_test != 0U ||    \
        greatest_info.suite_err == GREATEST_ERR_SUCCESS) {                     \
      int greatest_should_run = 0;                                             \
      greatest_err_t greatest_rc =                                             \
          greatest_test_pre(#TEST, &greatest_should_run);                      \
      if (greatest_rc != GREATEST_ERR_SUCCESS) {                               \
        GREATEST_HANDLE_RC("greatest_test_pre", greatest_rc);                  \
      } else if (greatest_should_run == 1) {                                   \
        greatest_test_res res = GREATEST_SAVE_CONTEXT();                       \
        if (res == GREATEST_TEST_RES_PASS) {                                   \
          res = TEST(__VA_ARGS__);                                             \
        }                                                                      \
        greatest_rc = greatest_test_post(res);                                 \
        if (greatest_rc != GREATEST_ERR_SUCCESS) {                             \
          GREATEST_HANDLE_RC("greatest_test_post", greatest_rc);               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Check if the test runner is in verbose mode. */
#define GREATEST_IS_VERBOSE() ((greatest_info.verbosity) > 0)
/** @brief Check if the test runner is in list-only mode. */
#define GREATEST_LIST_ONLY() (greatest_info.flags & GREATEST_FLAG_LIST_ONLY)
/** @brief Check if the test runner is in GoogleTest list-tests mode. */
#define GREATEST_GTEST_LIST() (greatest_info.flags & GREATEST_FLAG_GTEST_LIST)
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
/** @brief Assert signed int equality (compact form). */
#define GREATEST_ASSERT_EQ_INT(EXP, GOT) GREATEST_ASSERT_EQ_INTm(NULL, EXP, GOT)
/** @brief Assert unsigned int equality (compact form). */
#define GREATEST_ASSERT_EQ_UINT(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_UINTm(NULL, EXP, GOT)
/** @brief Assert signed long equality (compact form). */
#define GREATEST_ASSERT_EQ_LONG(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_LONGm(NULL, EXP, GOT)
/** @brief Assert unsigned long equality (compact form). */
#define GREATEST_ASSERT_EQ_ULONG(EXP, GOT)                                     \
  GREATEST_ASSERT_EQ_ULONGm(NULL, EXP, GOT)
/** @brief Assert signed 64-bit integer equality (compact form). */
#define GREATEST_ASSERT_EQ_I64(EXP, GOT) GREATEST_ASSERT_EQ_I64m(NULL, EXP, GOT)
/** @brief Assert unsigned 64-bit integer equality (compact form). */
#define GREATEST_ASSERT_EQ_U64(EXP, GOT) GREATEST_ASSERT_EQ_U64m(NULL, EXP, GOT)
/** @brief Assert size_t equality (compact form). */
#define GREATEST_ASSERT_EQ_SIZE(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_SIZEm(NULL, EXP, GOT)
/** @brief Assert pointer equality (compact form). */
#define GREATEST_ASSERT_EQ_PTR(EXP, GOT) GREATEST_ASSERT_EQ_PTRm(NULL, EXP, GOT)
/** @brief Assert pointer is NULL (compact form). */
#define GREATEST_ASSERT_NULL(PTR) GREATEST_ASSERT_NULLm(NULL, PTR)
/** @brief Assert pointer is non-NULL (compact form). */
#define GREATEST_ASSERT_NOT_NULL(PTR) GREATEST_ASSERT_NOT_NULLm(NULL, PTR)
/** @brief Assert status code equals 0 (compact form). */
#define GREATEST_ASSERT_OK(RC) GREATEST_ASSERT_OKm(NULL, RC)
/** @brief Assert floating-point value is finite (compact form). */
#define GREATEST_ASSERT_FINITE(VAL) GREATEST_ASSERT_FINITEm(NULL, VAL)
/** @brief Assert floating-point value is NaN (compact form). */
#define GREATEST_ASSERT_NAN(VAL) GREATEST_ASSERT_NANm(NULL, VAL)
/** @brief Assert 2D rects match within tolerance (compact form). */
#define GREATEST_ASSERT_RECT_IN_RANGE(EXP, GOT, TOL)                           \
  GREATEST_ASSERT_RECT_IN_RANGEm(NULL, EXP, GOT, TOL)
/** @brief Assert non-NUL byte spans are equal (compact form). */
#define GREATEST_ASSERT_SPAN_EQ(EXP_P, EXP_L, GOT_P, GOT_L)                    \
  GREATEST_ASSERT_SPAN_EQm(NULL, EXP_P, EXP_L, GOT_P, GOT_L)
/** @brief Assert non-NUL byte spans match case-insensitively (compact form). */
#define GREATEST_ASSERT_SPAN_CASE_EQ(EXP_P, EXP_L, GOT_P, GOT_L)               \
  GREATEST_ASSERT_SPAN_CASE_EQm(NULL, EXP_P, EXP_L, GOT_P, GOT_L)
/** @brief Assert C string equals non-NUL span (compact form). */
#define GREATEST_ASSERT_STR_SPAN_EQ(EXP_S, GOT_P, GOT_L)                       \
  GREATEST_ASSERT_STR_SPAN_EQm(NULL, EXP_S, GOT_P, GOT_L)
/** @brief Assert ASCII case-insensitive C string equality (compact form). */
#define GREATEST_ASSERT_STRCASE_EQ(EXP, GOT)                                   \
  GREATEST_ASSERT_STRCASE_EQm(NULL, EXP, GOT)
/** @brief Assert haystack contains needle substring (compact form). */
#define GREATEST_ASSERT_STR_CONTAINS(HAYSTACK, NEEDLE)                         \
  GREATEST_ASSERT_STR_CONTAINSm(NULL, HAYSTACK, NEEDLE)
/** @brief Assert haystack starts with needle prefix (compact form). */
#define GREATEST_ASSERT_STR_PREFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_ASSERT_STR_PREFIXm(NULL, HAYSTACK, NEEDLE)
/** @brief Assert haystack ends with needle suffix (compact form). */
#define GREATEST_ASSERT_STR_SUFFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_ASSERT_STR_SUFFIXm(NULL, HAYSTACK, NEEDLE)
/** @brief Assert multi-line text equality with line:col diff (compact form). */
#define GREATEST_ASSERT_TEXT_EQ(EXP, GOT)                                      \
  GREATEST_ASSERT_TEXT_EQm(NULL, EXP, GOT)
/** @brief Assert spy sequence matches string array (compact form). */
#define GREATEST_ASSERT_SPY_SEQ(SPY, EXP_ARR, EXP_N)                           \
  GREATEST_ASSERT_SPY_SEQm(NULL, SPY, EXP_ARR, EXP_N)
/** @brief Assert spy sequence matches CSV string (compact form). */
#define GREATEST_ASSERT_SPY_CSV(SPY, EXP_CSV)                                  \
  GREATEST_ASSERT_SPY_CSVm(NULL, SPY, EXP_CSV)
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
/**
 * @brief Assert single-evaluated signed int equality.
 * @param EXP Expected int expression.
 * @param GOT Actual int expression.
 */
#define GREATEST_ASSERT_EQ_INT(EXP, GOT)                                       \
  GREATEST_ASSERT_EQ_INTm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated unsigned int equality.
 * @param EXP Expected unsigned int expression.
 * @param GOT Actual unsigned int expression.
 */
#define GREATEST_ASSERT_EQ_UINT(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_UINTm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated signed long equality.
 * @param EXP Expected long expression.
 * @param GOT Actual long expression.
 */
#define GREATEST_ASSERT_EQ_LONG(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_LONGm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated unsigned long equality.
 * @param EXP Expected unsigned long expression.
 * @param GOT Actual unsigned long expression.
 */
#define GREATEST_ASSERT_EQ_ULONG(EXP, GOT)                                     \
  GREATEST_ASSERT_EQ_ULONGm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated signed 64-bit integer equality.
 * @param EXP Expected greatest_i64_t expression.
 * @param GOT Actual greatest_i64_t expression.
 */
#define GREATEST_ASSERT_EQ_I64(EXP, GOT)                                       \
  GREATEST_ASSERT_EQ_I64m(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated unsigned 64-bit integer equality.
 * @param EXP Expected greatest_u64_t expression.
 * @param GOT Actual greatest_u64_t expression.
 */
#define GREATEST_ASSERT_EQ_U64(EXP, GOT)                                       \
  GREATEST_ASSERT_EQ_U64m(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated size_t equality.
 * @param EXP Expected size_t expression.
 * @param GOT Actual size_t expression.
 */
#define GREATEST_ASSERT_EQ_SIZE(EXP, GOT)                                      \
  GREATEST_ASSERT_EQ_SIZEm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated pointer equality.
 * @param EXP Expected pointer expression.
 * @param GOT Actual pointer expression.
 */
#define GREATEST_ASSERT_EQ_PTR(EXP, GOT)                                       \
  GREATEST_ASSERT_EQ_PTRm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert single-evaluated pointer is NULL.
 * @param PTR Pointer expression expected to be NULL.
 */
#define GREATEST_ASSERT_NULL(PTR) GREATEST_ASSERT_NULLm(#PTR " != NULL", PTR)
/**
 * @brief Assert single-evaluated pointer is non-NULL.
 * @param PTR Pointer expression expected to be non-NULL.
 */
#define GREATEST_ASSERT_NOT_NULL(PTR)                                          \
  GREATEST_ASSERT_NOT_NULLm(#PTR " == NULL", PTR)
/**
 * @brief Assert single-evaluated error/status code equals 0.
 * @param RC Status expression expected to evaluate to 0.
 */
#define GREATEST_ASSERT_OK(RC) GREATEST_ASSERT_OKm(#RC " != 0", RC)
/**
 * @brief Assert IEEE-754 floating-point value is finite (neither NaN nor Inf).
 * @param VAL Floating-point expression.
 */
#define GREATEST_ASSERT_FINITE(VAL)                                            \
  GREATEST_ASSERT_FINITEm(#VAL " is not finite", VAL)
/**
 * @brief Assert IEEE-754 floating-point value is NaN.
 * @param VAL Floating-point expression.
 */
#define GREATEST_ASSERT_NAN(VAL) GREATEST_ASSERT_NANm(#VAL " is not NaN", VAL)
/**
 * @brief Assert two greatest_rect_t boxes match within +/- TOL per component.
 * @param EXP Expected greatest_rect_t value.
 * @param GOT Actual greatest_rect_t value.
 * @param TOL Non-negative component tolerance.
 */
#define GREATEST_ASSERT_RECT_IN_RANGE(EXP, GOT, TOL)                           \
  GREATEST_ASSERT_RECT_IN_RANGEm(#EXP " != " #GOT " +/- " #TOL, EXP, GOT, TOL)
/**
 * @brief Assert two non-NUL-terminated byte spans are equal.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_SPAN_EQ(EXP_P, EXP_L, GOT_P, GOT_L)                    \
  GREATEST_ASSERT_SPAN_EQm(#EXP_P " != " #GOT_P, EXP_P, EXP_L, GOT_P, GOT_L)
/**
 * @brief Assert two non-NUL-terminated spans match case-insensitively (ASCII).
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_SPAN_CASE_EQ(EXP_P, EXP_L, GOT_P, GOT_L)               \
  GREATEST_ASSERT_SPAN_CASE_EQm(#EXP_P " != " #GOT_P, EXP_P, EXP_L, GOT_P,     \
                                GOT_L)
/**
 * @brief Assert null-terminated C string equals a non-NUL-terminated span.
 * @param EXP_S Expected null-terminated C string.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_STR_SPAN_EQ(EXP_S, GOT_P, GOT_L)                       \
  GREATEST_ASSERT_STR_SPAN_EQm(#EXP_S " != " #GOT_P, EXP_S, GOT_P, GOT_L)
/**
 * @brief Assert two null-terminated C strings match case-insensitively (ASCII).
 * @param EXP Expected C string.
 * @param GOT Actual C string.
 */
#define GREATEST_ASSERT_STRCASE_EQ(EXP, GOT)                                   \
  GREATEST_ASSERT_STRCASE_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert HAYSTACK contains NEEDLE substring.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected substring.
 */
#define GREATEST_ASSERT_STR_CONTAINS(HAYSTACK, NEEDLE)                         \
  GREATEST_ASSERT_STR_CONTAINSm(#HAYSTACK " missing " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Assert HAYSTACK starts with NEEDLE prefix.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected prefix.
 */
#define GREATEST_ASSERT_STR_PREFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_ASSERT_STR_PREFIXm(#HAYSTACK " prefix != " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Assert HAYSTACK ends with NEEDLE suffix.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected suffix.
 */
#define GREATEST_ASSERT_STR_SUFFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_ASSERT_STR_SUFFIXm(#HAYSTACK " suffix != " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Assert multi-line C strings match, printing line:col caret diff on
 * failure.
 * @param EXP Expected multi-line C string.
 * @param GOT Actual multi-line C string.
 */
#define GREATEST_ASSERT_TEXT_EQ(EXP, GOT)                                      \
  GREATEST_ASSERT_TEXT_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Assert recorded spy event sequence matches expected C string array.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_ARR Array of expected const char * event names.
 * @param EXP_N Number of items in EXP_ARR.
 */
#define GREATEST_ASSERT_SPY_SEQ(SPY, EXP_ARR, EXP_N)                           \
  GREATEST_ASSERT_SPY_SEQm(#SPY " != " #EXP_ARR, SPY, EXP_ARR, EXP_N)
/**
 * @brief Assert recorded spy event sequence matches comma-separated CSV string.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_CSV Comma-separated expected event names ("" for empty).
 */
#define GREATEST_ASSERT_SPY_CSV(SPY, EXP_CSV)                                  \
  GREATEST_ASSERT_SPY_CSVm(#SPY " != " #EXP_CSV, SPY, EXP_CSV)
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
    volatile int greatest_assert_fail = !(COND);                               \
    greatest_info.assertions++;                                                \
    if (greatest_assert_fail) {                                                \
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
    volatile int greatest_false_fail = !!(COND);                               \
    greatest_info.assertions++;                                                \
    if (greatest_false_fail) {                                                 \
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
    volatile int greatest_rel_fail = !((EXP)REL(GOT));                         \
    greatest_info.assertions++;                                                \
    if (greatest_rel_fail) {                                                   \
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
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT, FMT, EXP);                         \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");                       \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT, FMT, GOT);                         \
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
      const char *greatest_exp_s = NULL;                                       \
      const char *greatest_got_s = NULL;                                       \
      if (greatest_ENUM_STR == NULL ||                                         \
          greatest_ENUM_STR(greatest_EXP, &greatest_exp_s) !=                  \
              GREATEST_ERR_SUCCESS ||                                          \
          greatest_ENUM_STR(greatest_GOT, &greatest_got_s) !=                  \
              GREATEST_ERR_SUCCESS) {                                          \
        GREATEST_FAILm("ENUM_STR callback failed!");                           \
      }                                                                        \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s",                      \
                       greatest_exp_s != NULL ? greatest_exp_s : "(null)");    \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: %s\n",                    \
                       greatest_got_s != NULL ? greatest_got_s : "(null)");    \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Fail if GOT not in range of EXP +|- TOL (rejecting IEEE-754 NaN).
 * @param MSG Custom failure message string.
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Allowed non-negative tolerance.
 */
#define GREATEST_ASSERT_IN_RANGEm(MSG, EXP, GOT, TOL)                          \
  do {                                                                         \
    GREATEST_FLOAT greatest_EXP = (EXP);                                       \
    GREATEST_FLOAT greatest_GOT = (GOT);                                       \
    GREATEST_FLOAT greatest_TOL = (TOL);                                       \
    volatile int greatest_out_of_range =                                       \
        !greatest_math_float_near(greatest_EXP, greatest_GOT, greatest_TOL);   \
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
    greatest_memory_cmp_env env = {NULL, NULL, 0U};                            \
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
 * @brief Allocate tracked memory capturing current __FILE__ and __LINE__.
 * @param SZ Number of bytes to allocate.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_TRACK_ALLOC(SZ, OUT_PTR)                                      \
  greatest_oom_alloc((SZ), __FILE__, (unsigned int)__LINE__, (OUT_PTR))

/**
 * @brief Allocate zeroed tracked array memory capturing __FILE__ and __LINE__.
 * @param N Element count.
 * @param SZ Element size in bytes.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_TRACK_CALLOC(N, SZ, OUT_PTR)                                  \
  greatest_oom_calloc((N), (SZ), __FILE__, (unsigned int)__LINE__, (OUT_PTR))

/**
 * @brief Reallocate tracked memory capturing current __FILE__ and __LINE__.
 * @param PTR Existing tracked pointer (or NULL).
 * @param SZ New byte capacity.
 * @param OUT_PTR Pointer to void * output variable.
 */
#define GREATEST_TRACK_REALLOC(PTR, SZ, OUT_PTR)                               \
  greatest_oom_realloc((PTR), (SZ), __FILE__, (unsigned int)__LINE__, (OUT_PTR))

/**
 * @brief Free tracked memory capturing current __FILE__ and __LINE__.
 * @param PTR Tracked pointer to release.
 */
#define GREATEST_TRACK_FREE(PTR)                                               \
  greatest_oom_free((PTR), __FILE__, (unsigned int)__LINE__)

/**
 * @brief Assert zero leaked blocks and zero invalid/double frees, with message.
 * @param MSG Custom failure message string.
 */
#define GREATEST_ASSERT_NO_LEAKSm(MSG)                                         \
  do {                                                                         \
    greatest_err_t greatest_leak_rc = greatest_oom_check_leaks();              \
    greatest_info.assertions++;                                                \
    if (greatest_leak_rc != GREATEST_ERR_SUCCESS) {                            \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/** @brief Assert zero leaked blocks and zero invalid/double frees. */
#define GREATEST_ASSERT_NO_LEAKS()                                             \
  GREATEST_ASSERT_NO_LEAKSm("OOM tracker detected memory leak or invalid "     \
                            "free")

/**
 * @brief Assert that executing STMT performs at most MAX_N tracked allocations.
 * @param MSG Custom failure message string.
 * @param MAX_N Maximum permitted tracked allocations during STMT.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_MAX_ALLOCSm(MSG, MAX_N, STMT)                          \
  do {                                                                         \
    unsigned long greatest_alloc_before = greatest_info.oom.total_allocs;      \
    unsigned long greatest_alloc_delta = 0UL;                                  \
    STMT;                                                                      \
    greatest_alloc_delta =                                                     \
        greatest_info.oom.total_allocs - greatest_alloc_before;                \
    greatest_info.assertions++;                                                \
    if (greatest_alloc_delta > (unsigned long)(MAX_N)) {                       \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected <= " GREATEST_ULONG_FMT                     \
                       " allocs\n     Got: " GREATEST_ULONG_FMT " allocs\n",   \
                       (unsigned long)(MAX_N), greatest_alloc_delta);          \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert that executing STMT performs at most MAX_N tracked allocations.
 * @param MAX_N Maximum permitted tracked allocations.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_MAX_ALLOCS(MAX_N, STMT)                                \
  GREATEST_ASSERT_MAX_ALLOCSm("allocation budget exceeded", (MAX_N), STMT)

/**
 * @brief Assert that executing STMT performs zero tracked heap allocations.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_ZERO_ALLOCS(STMT)                                      \
  GREATEST_ASSERT_MAX_ALLOCSm("expected zero allocations", 0UL, STMT)

/**
 * @brief Assert peak tracked live bytes do not exceed MAX_BYTES after STMT.
 * @param MSG Custom failure message string.
 * @param MAX_BYTES Maximum allowed peak live bytes.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_MAX_PEAK_BYTESm(MSG, MAX_BYTES, STMT)                  \
  do {                                                                         \
    STMT;                                                                      \
    greatest_info.assertions++;                                                \
    if (greatest_info.oom.peak_bytes > (size_t)(MAX_BYTES)) {                  \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT,                                    \
                           "\nExpected peak <= " GREATEST_SIZE_FMT             \
                           " bytes\n     Got: " GREATEST_SIZE_FMT " bytes\n",  \
                           (greatest_size_fmt_t)(size_t)(MAX_BYTES),           \
                           (greatest_size_fmt_t)greatest_info.oom.peak_bytes); \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert peak tracked live bytes do not exceed MAX_BYTES after STMT.
 * @param MAX_BYTES Maximum allowed peak live bytes.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_MAX_PEAK_BYTES(MAX_BYTES, STMT)                        \
  GREATEST_ASSERT_MAX_PEAK_BYTESm("peak heap budget exceeded", (MAX_BYTES),    \
                                  STMT)

/**
 * @brief Assert target callback CB(UDATA) is OOM-resilient across all 1..N
 * allocation fault points with zero memory leaks.
 * @param CB Callback of type greatest_oom_target_cb.
 * @param UDATA User context pointer passed to CB.
 * @param STICKY 1 for sticky OOM fault mode, 0 for transient single-shot mode.
 */
#define GREATEST_ASSERT_OOM_SWEEP(CB, UDATA, STICKY)                           \
  do {                                                                         \
    unsigned long greatest_oom_steps = 0UL;                                    \
    greatest_err_t greatest_oom_rc =                                           \
        greatest_run_oom_sweep((CB), (UDATA), (STICKY), &greatest_oom_steps);  \
    greatest_info.assertions++;                                                \
    if (greatest_oom_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nOOM sweep failed at step " GREATEST_ULONG_FMT        \
                       " with err " GREATEST_INT_FMT "\n",                     \
                       greatest_oom_steps, (int)greatest_oom_rc);              \
      GREATEST_FAILm("exhaustive OOM sweep failed");                           \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Internal single-evaluation typed equality assertion helper.
 * @param TYPE C89 storage type for EXP and GOT.
 * @param FMT Printf format string literal.
 * @param CAST_T Printf argument cast type matching FMT.
 * @param MSG Custom failure message string.
 * @param EXP Expected expression (evaluated once).
 * @param GOT Actual expression (evaluated once).
 */
#define GREATEST__TYPED_EQm(TYPE, FMT, CAST_T, MSG, EXP, GOT)                  \
  do {                                                                         \
    TYPE greatest_t_exp = (TYPE)(EXP);                                         \
    TYPE greatest_t_got = (TYPE)(GOT);                                         \
    volatile int greatest_t_neq = (greatest_t_exp != greatest_t_got);          \
    greatest_info.assertions++;                                                \
    if (greatest_t_neq) {                                                      \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT,                                    \
                           "\nExpected: " FMT "\n     Got: " FMT "\n",         \
                           (CAST_T)greatest_t_exp, (CAST_T)greatest_t_got);    \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert single-evaluated signed int equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected int expression.
 * @param GOT Actual int expression.
 */
#define GREATEST_ASSERT_EQ_INTm(MSG, EXP, GOT)                                 \
  GREATEST__TYPED_EQm(int, GREATEST_INT_FMT, int, MSG, EXP, GOT)

/**
 * @brief Assert single-evaluated unsigned int equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected unsigned int expression.
 * @param GOT Actual unsigned int expression.
 */
#define GREATEST_ASSERT_EQ_UINTm(MSG, EXP, GOT)                                \
  GREATEST__TYPED_EQm(unsigned int, GREATEST_UINT_FMT, unsigned int, MSG, EXP, \
                      GOT)

/**
 * @brief Assert single-evaluated signed long equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected long expression.
 * @param GOT Actual long expression.
 */
#define GREATEST_ASSERT_EQ_LONGm(MSG, EXP, GOT)                                \
  GREATEST__TYPED_EQm(long, GREATEST_LONG_FMT, long, MSG, EXP, GOT)

/**
 * @brief Assert single-evaluated unsigned long equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected unsigned long expression.
 * @param GOT Actual unsigned long expression.
 */
#define GREATEST_ASSERT_EQ_ULONGm(MSG, EXP, GOT)                               \
  GREATEST__TYPED_EQm(unsigned long, GREATEST_ULONG_FMT, unsigned long, MSG,   \
                      EXP, GOT)

/**
 * @brief Assert single-evaluated signed 64-bit equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_i64_t expression.
 * @param GOT Actual greatest_i64_t expression.
 */
#define GREATEST_ASSERT_EQ_I64m(MSG, EXP, GOT)                                 \
  GREATEST__TYPED_EQm(greatest_i64_t, GREATEST_INT64_FMT, greatest_i64_t, MSG, \
                      EXP, GOT)

/**
 * @brief Assert single-evaluated unsigned 64-bit equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_u64_t expression.
 * @param GOT Actual greatest_u64_t expression.
 */
#define GREATEST_ASSERT_EQ_U64m(MSG, EXP, GOT)                                 \
  GREATEST__TYPED_EQm(greatest_u64_t, GREATEST_UINT64_FMT, greatest_u64_t,     \
                      MSG, EXP, GOT)

/**
 * @brief Assert single-evaluated size_t equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected size_t expression.
 * @param GOT Actual size_t expression.
 */
#define GREATEST_ASSERT_EQ_SIZEm(MSG, EXP, GOT)                                \
  GREATEST__TYPED_EQm(size_t, GREATEST_SIZE_FMT, greatest_size_fmt_t, MSG,     \
                      EXP, GOT)

/**
 * @brief Assert single-evaluated pointer equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected pointer expression.
 * @param GOT Actual pointer expression.
 */
#define GREATEST_ASSERT_EQ_PTRm(MSG, EXP, GOT)                                 \
  GREATEST__TYPED_EQm(const void *, GREATEST_PTR_FMT, const void *, MSG, EXP,  \
                      GOT)

/**
 * @brief Assert single-evaluated pointer is NULL, with message.
 * @param MSG Custom failure message.
 * @param PTR Pointer expression expected to be NULL.
 */
#define GREATEST_ASSERT_NULLm(MSG, PTR)                                        \
  do {                                                                         \
    const void *greatest_p_got = (const void *)(PTR);                          \
    volatile int greatest_p_nonnull = (greatest_p_got != NULL);                \
    greatest_info.assertions++;                                                \
    if (greatest_p_nonnull) {                                                  \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: NULL\n     Got: " GREATEST_PTR_FMT "\n",   \
                       greatest_p_got);                                        \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert single-evaluated pointer is non-NULL, with message.
 * @param MSG Custom failure message.
 * @param PTR Pointer expression expected to be non-NULL.
 */
#define GREATEST_ASSERT_NOT_NULLm(MSG, PTR)                                    \
  do {                                                                         \
    const void *greatest_p_got = (const void *)(PTR);                          \
    volatile int greatest_p_isnull = (greatest_p_got == NULL);                 \
    greatest_info.assertions++;                                                \
    if (greatest_p_isnull) {                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: non-NULL\n     Got: NULL\n");              \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert single-evaluated error/status code equals 0, with message.
 * @param MSG Custom failure message.
 * @param RC Status expression expected to evaluate to 0.
 */
#define GREATEST_ASSERT_OKm(MSG, RC)                                           \
  GREATEST__TYPED_EQm(int, GREATEST_INT_FMT, int, MSG, 0, RC)

/**
 * @brief Assert IEEE-754 floating-point value is finite, with message.
 * @param MSG Custom failure message.
 * @param VAL Floating-point expression.
 */
#define GREATEST_ASSERT_FINITEm(MSG, VAL)                                      \
  do {                                                                         \
    GREATEST_FLOAT greatest_fin_v = (GREATEST_FLOAT)(VAL);                     \
    volatile int greatest_not_fin = !greatest_math_is_finite(greatest_fin_v);  \
    greatest_info.assertions++;                                                \
    if (greatest_not_fin) {                                                    \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT,                                                     \
          "\nExpected: finite float\n     Got: " GREATEST_FLOAT_FMT "\n",      \
          greatest_fin_v);                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert IEEE-754 floating-point value is NaN, with message.
 * @param MSG Custom failure message.
 * @param VAL Floating-point expression.
 */
#define GREATEST_ASSERT_NANm(MSG, VAL)                                         \
  do {                                                                         \
    GREATEST_FLOAT greatest_nan_v = (GREATEST_FLOAT)(VAL);                     \
    volatile int greatest_not_nan = !greatest_math_is_nan(greatest_nan_v);     \
    greatest_info.assertions++;                                                \
    if (greatest_not_nan) {                                                    \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: NaN\n     Got: " GREATEST_FLOAT_FMT "\n",  \
                       greatest_nan_v);                                        \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert two greatest_rect_t boxes match within +/- TOL, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_rect_t value.
 * @param GOT Actual greatest_rect_t value.
 * @param TOL Non-negative component tolerance.
 */
#define GREATEST_ASSERT_RECT_IN_RANGEm(MSG, EXP, GOT, TOL)                     \
  do {                                                                         \
    greatest_rect_t greatest_r_exp = (EXP);                                    \
    greatest_rect_t greatest_r_got = (GOT);                                    \
    int greatest_r_eq = 0;                                                     \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_rect_in_range(                                      \
            &greatest_r_exp, &greatest_r_got, (GREATEST_FLOAT)(TOL),           \
            &greatest_r_eq) != GREATEST_ERR_SUCCESS ||                         \
        !greatest_r_eq) {                                                      \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert two non-NUL-terminated byte spans match, with message.
 * @param MSG Custom failure message.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_SPAN_EQm(MSG, EXP_P, EXP_L, GOT_P, GOT_L)              \
  do {                                                                         \
    int greatest_sp_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq((EXP_P), (size_t)(EXP_L), (GOT_P),          \
                                   (size_t)(GOT_L), 0,                         \
                                   &greatest_sp_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_sp_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert two non-NUL-terminated spans match case-insensitively (ASCII),
 * with message.
 * @param MSG Custom failure message.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_SPAN_CASE_EQm(MSG, EXP_P, EXP_L, GOT_P, GOT_L)         \
  do {                                                                         \
    int greatest_sp_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq((EXP_P), (size_t)(EXP_L), (GOT_P),          \
                                   (size_t)(GOT_L), 1,                         \
                                   &greatest_sp_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_sp_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert null-terminated C string equals non-NUL span, with message.
 * @param MSG Custom failure message.
 * @param EXP_S Expected null-terminated C string.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_ASSERT_STR_SPAN_EQm(MSG, EXP_S, GOT_P, GOT_L)                 \
  do {                                                                         \
    const char *greatest_ss_exp = (EXP_S);                                     \
    size_t greatest_ss_len =                                                   \
        greatest_ss_exp != NULL ? strlen(greatest_ss_exp) : 1U;                \
    int greatest_ss_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq(greatest_ss_exp, greatest_ss_len, (GOT_P),  \
                                   (size_t)(GOT_L), 0,                         \
                                   &greatest_ss_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_ss_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert ASCII case-insensitive C string equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected C string.
 * @param GOT Actual C string.
 */
#define GREATEST_ASSERT_STRCASE_EQm(MSG, EXP, GOT)                             \
  do {                                                                         \
    int greatest_sc_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_strcase_eq((EXP), (GOT), &greatest_sc_eq) !=        \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_sc_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert HAYSTACK contains NEEDLE substring, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected substring.
 */
#define GREATEST_ASSERT_STR_CONTAINSm(MSG, HAYSTACK, NEEDLE)                   \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_contains(                                       \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert HAYSTACK starts with NEEDLE prefix, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected prefix.
 */
#define GREATEST_ASSERT_STR_PREFIXm(MSG, HAYSTACK, NEEDLE)                     \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_prefix(                                         \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert HAYSTACK ends with NEEDLE suffix, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected suffix.
 */
#define GREATEST_ASSERT_STR_SUFFIXm(MSG, HAYSTACK, NEEDLE)                     \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_suffix(                                         \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert multi-line C strings match with line:col caret diff, with
 * message.
 * @param MSG Custom failure message.
 * @param EXP Expected multi-line C string.
 * @param GOT Actual multi-line C string.
 */
#define GREATEST_ASSERT_TEXT_EQm(MSG, EXP, GOT)                                \
  do {                                                                         \
    int greatest_tx_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_text_eq((EXP), (GOT), &greatest_tx_eq) !=           \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_tx_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

#if GREATEST_USE_SNAPSHOTS
/**
 * @brief Assert C string STR matches or updates golden file PATH, with message.
 * @param MSG Custom failure message.
 * @param PATH Golden snapshot file path (FAT16 8.3 safe when needed).
 * @param STR Null-terminated text content.
 */
#define GREATEST_ASSERT_SNAPSHOT_TEXTm(MSG, PATH, STR)                         \
  do {                                                                         \
    const char *greatest_sn_s = (STR);                                         \
    size_t greatest_sn_l = greatest_sn_s != NULL ? strlen(greatest_sn_s) : 0U; \
    int greatest_sn_ok = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_sn_s == NULL ||                                               \
        greatest_do_snapshot((PATH), greatest_sn_s, greatest_sn_l, 1,          \
                             &greatest_sn_ok) != GREATEST_ERR_SUCCESS ||       \
        !greatest_sn_ok) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert C string STR matches or updates golden snapshot file PATH.
 * @param PATH Golden snapshot file path.
 * @param STR Null-terminated text content.
 */
#define GREATEST_ASSERT_SNAPSHOT_TEXT(PATH, STR)                               \
  GREATEST_ASSERT_SNAPSHOT_TEXTm("text snapshot mismatch", PATH, STR)

/**
 * @brief Assert binary buffer DATA (LEN bytes) matches or updates golden file
 * PATH, with message.
 * @param MSG Custom failure message.
 * @param PATH Golden snapshot file path.
 * @param DATA Pointer to binary byte buffer.
 * @param LEN Byte length of DATA.
 */
#define GREATEST_ASSERT_SNAPSHOT_BINm(MSG, PATH, DATA, LEN)                    \
  do {                                                                         \
    int greatest_sn_ok = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_snapshot((PATH), (DATA), (size_t)(LEN), 0,                 \
                             &greatest_sn_ok) != GREATEST_ERR_SUCCESS ||       \
        !greatest_sn_ok) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert binary buffer DATA (LEN bytes) matches or updates golden file
 * PATH.
 * @param PATH Golden snapshot file path.
 * @param DATA Pointer to binary byte buffer.
 * @param LEN Byte length of DATA.
 */
#define GREATEST_ASSERT_SNAPSHOT_BIN(PATH, DATA, LEN)                          \
  GREATEST_ASSERT_SNAPSHOT_BINm("binary snapshot mismatch", PATH, DATA, LEN)
#endif /* GREATEST_USE_SNAPSHOTS */

#if GREATEST_USE_DISPLAY
/**
 * @brief Assert two greatest_image_view_t RGBA buffers match within tolerance,
 * printing a 16x8 ASCII heatmap on failure, with custom message.
 * @param MSG Custom failure message.
 * @param EXP_IMG Pointer to expected greatest_image_view_t.
 * @param GOT_IMG Pointer to actual greatest_image_view_t.
 * @param MAX_DELTA Maximum allowed per-channel absolute difference (0..255).
 * @param MAX_BAD Maximum allowed pixels exceeding MAX_DELTA.
 */
#define GREATEST_ASSERT_PIXELS_NEARm(MSG, EXP_IMG, GOT_IMG, MAX_DELTA,         \
                                     MAX_BAD)                                  \
  do {                                                                         \
    int greatest_px_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_pixels_near(                                        \
            (EXP_IMG), (GOT_IMG), (unsigned char)(MAX_DELTA),                  \
            (unsigned long)(MAX_BAD),                                          \
            &greatest_px_eq) != GREATEST_ERR_SUCCESS ||                        \
        !greatest_px_eq) {                                                     \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert two greatest_image_view_t RGBA buffers match within tolerance.
 * @param EXP_IMG Pointer to expected greatest_image_view_t.
 * @param GOT_IMG Pointer to actual greatest_image_view_t.
 * @param MAX_DELTA Maximum allowed per-channel absolute difference (0..255).
 * @param MAX_BAD Maximum allowed pixels exceeding MAX_DELTA.
 */
#define GREATEST_ASSERT_PIXELS_NEAR(EXP_IMG, GOT_IMG, MAX_DELTA, MAX_BAD)      \
  GREATEST_ASSERT_PIXELS_NEARm("RGBA framebuffer mismatch", EXP_IMG, GOT_IMG,  \
                               MAX_DELTA, MAX_BAD)
#endif /* GREATEST_USE_DISPLAY */

/**
 * @brief Assert recorded spy event sequence matches expected array, with
 * message.
 * @param MSG Custom failure message.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_ARR Array of expected const char * event names.
 * @param EXP_N Number of items in EXP_ARR.
 */
#define GREATEST_ASSERT_SPY_SEQm(MSG, SPY, EXP_ARR, EXP_N)                     \
  do {                                                                         \
    int greatest_spy_eq = 0;                                                   \
    greatest_info.assertions++;                                                \
    if (greatest_spy_check_seq((SPY), (EXP_ARR), (size_t)(EXP_N),              \
                               &greatest_spy_eq) != GREATEST_ERR_SUCCESS ||    \
        !greatest_spy_eq) {                                                    \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert recorded spy event sequence matches CSV string, with message.
 * @param MSG Custom failure message.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_CSV Comma-separated expected event names ("" for empty).
 */
#define GREATEST_ASSERT_SPY_CSVm(MSG, SPY, EXP_CSV)                            \
  do {                                                                         \
    int greatest_spy_eq = 0;                                                   \
    greatest_info.assertions++;                                                \
    if (greatest_spy_check_csv((SPY), (EXP_CSV), &greatest_spy_eq) !=          \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_spy_eq) {                                                    \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert STMT finishes within MAX_MS milliseconds, with custom message.
 * @param MSG Custom failure message.
 * @param MAX_MS Maximum allowed elapsed milliseconds.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_COMPLETED_WITHIN_MSm(MSG, MAX_MS, STMT)                \
  do {                                                                         \
    unsigned long greatest_t0_ms = 0UL;                                        \
    unsigned long greatest_t1_ms = 0UL;                                        \
    unsigned long greatest_dt_ms = 0UL;                                        \
    greatest_err_t greatest_wt_rc = greatest_wall_time_ms(&greatest_t0_ms);    \
    if (greatest_wt_rc != GREATEST_ERR_SUCCESS) {                              \
      GREATEST_FAILm("greatest_wall_time_ms start failed");                    \
    }                                                                          \
    STMT;                                                                      \
    greatest_wt_rc = greatest_wall_time_ms(&greatest_t1_ms);                   \
    greatest_info.assertions++;                                                \
    if (greatest_wt_rc != GREATEST_ERR_SUCCESS) {                              \
      GREATEST_FAILm("greatest_wall_time_ms end failed");                      \
    }                                                                          \
    greatest_dt_ms = greatest_t1_ms >= greatest_t0_ms                          \
                         ? (greatest_t1_ms - greatest_t0_ms)                   \
                         : 0UL;                                                \
    if (greatest_dt_ms > (unsigned long)(MAX_MS)) {                            \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected <= " GREATEST_ULONG_FMT                     \
                       " ms\n     Got: " GREATEST_ULONG_FMT " ms\n",           \
                       (unsigned long)(MAX_MS), greatest_dt_ms);               \
      GREATEST_FAILm(MSG);                                                     \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Assert STMT finishes within MAX_MS milliseconds.
 * @param MAX_MS Maximum allowed elapsed milliseconds.
 * @param STMT Statement or block under test.
 */
#define GREATEST_ASSERT_COMPLETED_WITHIN_MS(MAX_MS, STMT)                      \
  GREATEST_ASSERT_COMPLETED_WITHIN_MSm("execution time budget exceeded",       \
                                       MAX_MS, STMT)

/**
 * @brief Record a non-fatal failure in the current test without returning.
 * @param MSG Optional failure message string (or NULL).
 */
#define GREATEST_EXPECT_FAILm(MSG)                                             \
  do {                                                                         \
    greatest_err_t greatest_exp_rc =                                           \
        greatest_record_expect_fail(__FILE__, (unsigned int)__LINE__, (MSG));  \
    if (greatest_exp_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FAILm("greatest_record_expect_fail output error");              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

#if GREATEST_COMPACT_ASSERT_STRINGS
/**
 * @brief Non-fatally expect COND is true (compact 16-bit form).
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_EXPECT(COND) GREATEST_EXPECTm(NULL, COND)
/**
 * @brief Non-fatally expect COND is false (compact 16-bit form).
 * @param COND Boolean expression expected to evaluate to zero.
 */
#define GREATEST_EXPECT_FALSE(COND) GREATEST_EXPECT_FALSEm(NULL, COND)
/**
 * @brief Non-fatally expect EXP == GOT (compact 16-bit form).
 * @param EXP Expected value.
 * @param GOT Actual value.
 */
#define GREATEST_EXPECT_EQ(EXP, GOT) GREATEST_EXPECT_EQm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP != GOT (compact 16-bit form).
 * @param EXP Unexpected value.
 * @param GOT Actual value.
 */
#define GREATEST_EXPECT_NEQ(EXP, GOT) GREATEST_EXPECT_NEQm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP > GOT (compact 16-bit form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_GT(EXP, GOT) GREATEST_EXPECT_GTm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP >= GOT (compact 16-bit form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_GTE(EXP, GOT) GREATEST_EXPECT_GTEm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP < GOT (compact 16-bit form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_LT(EXP, GOT) GREATEST_EXPECT_LTm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP <= GOT (compact 16-bit form).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_LTE(EXP, GOT) GREATEST_EXPECT_LTEm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect EXP == GOT formatted with FMT (compact form).
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string.
 */
#define GREATEST_EXPECT_EQ_FMT(EXP, GOT, FMT)                                  \
  GREATEST_EXPECT_EQ_FMTm(NULL, EXP, GOT, FMT)
/**
 * @brief Non-fatally expect GOT within EXP +/- TOL (compact form).
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Non-negative tolerance.
 */
#define GREATEST_EXPECT_IN_RANGE(EXP, GOT, TOL)                                \
  GREATEST_EXPECT_IN_RANGEm(NULL, EXP, GOT, TOL)
/**
 * @brief Non-fatally expect C string equality (compact form).
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_EXPECT_STR_EQ(EXP, GOT) GREATEST_EXPECT_STR_EQm(NULL, EXP, GOT)
/**
 * @brief Non-fatally expect bounded string equality (compact form).
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum bytes to compare.
 */
#define GREATEST_EXPECT_STRN_EQ(EXP, GOT, SIZE)                                \
  GREATEST_EXPECT_STRN_EQm(NULL, EXP, GOT, SIZE)
/**
 * @brief Non-fatally expect raw memory equality (compact form).
 * @param EXP Expected byte buffer.
 * @param GOT Actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_EXPECT_MEM_EQ(EXP, GOT, SIZE)                                 \
  GREATEST_EXPECT_MEM_EQm(NULL, EXP, GOT, SIZE)
/**
 * @brief Non-fatally expect enum equality (compact form).
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Enum-to-string formatter function.
 */
#define GREATEST_EXPECT_ENUM_EQ(EXP, GOT, ENUM_STR)                            \
  GREATEST_EXPECT_ENUM_EQm(NULL, EXP, GOT, ENUM_STR)
/**
 * @brief Non-fatally expect custom type equality (compact form).
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_EXPECT_EQUAL_T(EXP, GOT, TYPE_INFO, UDATA)                    \
  GREATEST_EXPECT_EQUAL_Tm(NULL, EXP, GOT, TYPE_INFO, UDATA)
/** @brief Non-fatally expect signed int equality (compact form). */
#define GREATEST_EXPECT_EQ_INT(EXP, GOT) GREATEST_EXPECT_EQ_INTm(NULL, EXP, GOT)
/** @brief Non-fatally expect unsigned int equality (compact form). */
#define GREATEST_EXPECT_EQ_UINT(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_UINTm(NULL, EXP, GOT)
/** @brief Non-fatally expect signed long equality (compact form). */
#define GREATEST_EXPECT_EQ_LONG(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_LONGm(NULL, EXP, GOT)
/** @brief Non-fatally expect unsigned long equality (compact form). */
#define GREATEST_EXPECT_EQ_ULONG(EXP, GOT)                                     \
  GREATEST_EXPECT_EQ_ULONGm(NULL, EXP, GOT)
/** @brief Non-fatally expect signed 64-bit equality (compact form). */
#define GREATEST_EXPECT_EQ_I64(EXP, GOT) GREATEST_EXPECT_EQ_I64m(NULL, EXP, GOT)
/** @brief Non-fatally expect unsigned 64-bit equality (compact form). */
#define GREATEST_EXPECT_EQ_U64(EXP, GOT) GREATEST_EXPECT_EQ_U64m(NULL, EXP, GOT)
/** @brief Non-fatally expect size_t equality (compact form). */
#define GREATEST_EXPECT_EQ_SIZE(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_SIZEm(NULL, EXP, GOT)
/** @brief Non-fatally expect pointer equality (compact form). */
#define GREATEST_EXPECT_EQ_PTR(EXP, GOT) GREATEST_EXPECT_EQ_PTRm(NULL, EXP, GOT)
/** @brief Non-fatally expect pointer is NULL (compact form). */
#define GREATEST_EXPECT_NULL(PTR) GREATEST_EXPECT_NULLm(NULL, PTR)
/** @brief Non-fatally expect pointer is non-NULL (compact form). */
#define GREATEST_EXPECT_NOT_NULL(PTR) GREATEST_EXPECT_NOT_NULLm(NULL, PTR)
/** @brief Non-fatally expect status code equals 0 (compact form). */
#define GREATEST_EXPECT_OK(RC) GREATEST_EXPECT_OKm(NULL, RC)
/** @brief Non-fatally expect float is finite (compact form). */
#define GREATEST_EXPECT_FINITE(VAL) GREATEST_EXPECT_FINITEm(NULL, VAL)
/** @brief Non-fatally expect float is NaN (compact form). */
#define GREATEST_EXPECT_NAN(VAL) GREATEST_EXPECT_NANm(NULL, VAL)
/** @brief Non-fatally expect 2D rects match within tolerance (compact form). */
#define GREATEST_EXPECT_RECT_IN_RANGE(EXP, GOT, TOL)                           \
  GREATEST_EXPECT_RECT_IN_RANGEm(NULL, EXP, GOT, TOL)
/** @brief Non-fatally expect non-NUL spans match (compact form). */
#define GREATEST_EXPECT_SPAN_EQ(EXP_P, EXP_L, GOT_P, GOT_L)                    \
  GREATEST_EXPECT_SPAN_EQm(NULL, EXP_P, EXP_L, GOT_P, GOT_L)
/** @brief Non-fatally expect spans match case-insensitively (compact form). */
#define GREATEST_EXPECT_SPAN_CASE_EQ(EXP_P, EXP_L, GOT_P, GOT_L)               \
  GREATEST_EXPECT_SPAN_CASE_EQm(NULL, EXP_P, EXP_L, GOT_P, GOT_L)
/** @brief Non-fatally expect C string equals non-NUL span (compact form). */
#define GREATEST_EXPECT_STR_SPAN_EQ(EXP_S, GOT_P, GOT_L)                       \
  GREATEST_EXPECT_STR_SPAN_EQm(NULL, EXP_S, GOT_P, GOT_L)
/** @brief Non-fatally expect case-insensitive C string match (compact form). */
#define GREATEST_EXPECT_STRCASE_EQ(EXP, GOT)                                   \
  GREATEST_EXPECT_STRCASE_EQm(NULL, EXP, GOT)
/** @brief Non-fatally expect substring match (compact form). */
#define GREATEST_EXPECT_STR_CONTAINS(HAYSTACK, NEEDLE)                         \
  GREATEST_EXPECT_STR_CONTAINSm(NULL, HAYSTACK, NEEDLE)
/** @brief Non-fatally expect prefix match (compact form). */
#define GREATEST_EXPECT_STR_PREFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_EXPECT_STR_PREFIXm(NULL, HAYSTACK, NEEDLE)
/** @brief Non-fatally expect suffix match (compact form). */
#define GREATEST_EXPECT_STR_SUFFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_EXPECT_STR_SUFFIXm(NULL, HAYSTACK, NEEDLE)
/** @brief Non-fatally expect multi-line text equality (compact form). */
#define GREATEST_EXPECT_TEXT_EQ(EXP, GOT)                                      \
  GREATEST_EXPECT_TEXT_EQm(NULL, EXP, GOT)
/** @brief Non-fatally expect spy sequence matches array (compact form). */
#define GREATEST_EXPECT_SPY_SEQ(SPY, EXP_ARR, EXP_N)                           \
  GREATEST_EXPECT_SPY_SEQm(NULL, SPY, EXP_ARR, EXP_N)
/** @brief Non-fatally expect spy sequence matches CSV (compact form). */
#define GREATEST_EXPECT_SPY_CSV(SPY, EXP_CSV)                                  \
  GREATEST_EXPECT_SPY_CSVm(NULL, SPY, EXP_CSV)
#else
/**
 * @brief Non-fatally expect COND is true.
 * @param COND Boolean expression expected to evaluate to non-zero.
 */
#define GREATEST_EXPECT(COND) GREATEST_EXPECTm(#COND, COND)
/**
 * @brief Non-fatally expect COND is false.
 * @param COND Boolean expression expected to evaluate to zero.
 */
#define GREATEST_EXPECT_FALSE(COND) GREATEST_EXPECT_FALSEm(#COND, COND)
/**
 * @brief Non-fatally expect EXP == GOT.
 * @param EXP Expected value.
 * @param GOT Actual value.
 */
#define GREATEST_EXPECT_EQ(EXP, GOT)                                           \
  GREATEST_EXPECT_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP != GOT.
 * @param EXP Unexpected value.
 * @param GOT Actual value.
 */
#define GREATEST_EXPECT_NEQ(EXP, GOT)                                          \
  GREATEST_EXPECT_NEQm(#EXP " == " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP > GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_GT(EXP, GOT)                                           \
  GREATEST_EXPECT_GTm(#EXP " <= " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP >= GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_GTE(EXP, GOT)                                          \
  GREATEST_EXPECT_GTEm(#EXP " < " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP < GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_LT(EXP, GOT)                                           \
  GREATEST_EXPECT_LTm(#EXP " >= " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP <= GOT.
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST_EXPECT_LTE(EXP, GOT)                                          \
  GREATEST_EXPECT_LTEm(#EXP " > " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect EXP == GOT formatted with FMT.
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string.
 */
#define GREATEST_EXPECT_EQ_FMT(EXP, GOT, FMT)                                  \
  GREATEST_EXPECT_EQ_FMTm(#EXP " != " #GOT, EXP, GOT, FMT)
/**
 * @brief Non-fatally expect GOT within EXP +/- TOL.
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Non-negative tolerance.
 */
#define GREATEST_EXPECT_IN_RANGE(EXP, GOT, TOL)                                \
  GREATEST_EXPECT_IN_RANGEm(#EXP " != " #GOT " +/- " #TOL, EXP, GOT, TOL)
/**
 * @brief Non-fatally expect C string equality.
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_EXPECT_STR_EQ(EXP, GOT)                                       \
  GREATEST_EXPECT_STR_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect bounded C string equality.
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum bytes to compare.
 */
#define GREATEST_EXPECT_STRN_EQ(EXP, GOT, SIZE)                                \
  GREATEST_EXPECT_STRN_EQm(#EXP " != " #GOT, EXP, GOT, SIZE)
/**
 * @brief Non-fatally expect raw memory equality.
 * @param EXP Expected byte buffer.
 * @param GOT Actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_EXPECT_MEM_EQ(EXP, GOT, SIZE)                                 \
  GREATEST_EXPECT_MEM_EQm(#EXP " != " #GOT, EXP, GOT, SIZE)
/**
 * @brief Non-fatally expect enum equality.
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Enum-to-string formatter function.
 */
#define GREATEST_EXPECT_ENUM_EQ(EXP, GOT, ENUM_STR)                            \
  GREATEST_EXPECT_ENUM_EQm(#EXP " != " #GOT, EXP, GOT, ENUM_STR)
/**
 * @brief Non-fatally expect custom type equality.
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_EXPECT_EQUAL_T(EXP, GOT, TYPE_INFO, UDATA)                    \
  GREATEST_EXPECT_EQUAL_Tm(#EXP " != " #GOT, EXP, GOT, TYPE_INFO, UDATA)
/**
 * @brief Non-fatally expect single-evaluated signed int equality.
 * @param EXP Expected int expression.
 * @param GOT Actual int expression.
 */
#define GREATEST_EXPECT_EQ_INT(EXP, GOT)                                       \
  GREATEST_EXPECT_EQ_INTm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated unsigned int equality.
 * @param EXP Expected unsigned int expression.
 * @param GOT Actual unsigned int expression.
 */
#define GREATEST_EXPECT_EQ_UINT(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_UINTm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated signed long equality.
 * @param EXP Expected long expression.
 * @param GOT Actual long expression.
 */
#define GREATEST_EXPECT_EQ_LONG(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_LONGm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated unsigned long equality.
 * @param EXP Expected unsigned long expression.
 * @param GOT Actual unsigned long expression.
 */
#define GREATEST_EXPECT_EQ_ULONG(EXP, GOT)                                     \
  GREATEST_EXPECT_EQ_ULONGm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated signed 64-bit equality.
 * @param EXP Expected greatest_i64_t expression.
 * @param GOT Actual greatest_i64_t expression.
 */
#define GREATEST_EXPECT_EQ_I64(EXP, GOT)                                       \
  GREATEST_EXPECT_EQ_I64m(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated unsigned 64-bit equality.
 * @param EXP Expected greatest_u64_t expression.
 * @param GOT Actual greatest_u64_t expression.
 */
#define GREATEST_EXPECT_EQ_U64(EXP, GOT)                                       \
  GREATEST_EXPECT_EQ_U64m(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated size_t equality.
 * @param EXP Expected size_t expression.
 * @param GOT Actual size_t expression.
 */
#define GREATEST_EXPECT_EQ_SIZE(EXP, GOT)                                      \
  GREATEST_EXPECT_EQ_SIZEm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated pointer equality.
 * @param EXP Expected pointer expression.
 * @param GOT Actual pointer expression.
 */
#define GREATEST_EXPECT_EQ_PTR(EXP, GOT)                                       \
  GREATEST_EXPECT_EQ_PTRm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect single-evaluated pointer is NULL.
 * @param PTR Pointer expression expected to be NULL.
 */
#define GREATEST_EXPECT_NULL(PTR) GREATEST_EXPECT_NULLm(#PTR " != NULL", PTR)
/**
 * @brief Non-fatally expect single-evaluated pointer is non-NULL.
 * @param PTR Pointer expression expected to be non-NULL.
 */
#define GREATEST_EXPECT_NOT_NULL(PTR)                                          \
  GREATEST_EXPECT_NOT_NULLm(#PTR " == NULL", PTR)
/**
 * @brief Non-fatally expect single-evaluated error/status code equals 0.
 * @param RC Status expression expected to evaluate to 0.
 */
#define GREATEST_EXPECT_OK(RC) GREATEST_EXPECT_OKm(#RC " != 0", RC)
/**
 * @brief Non-fatally expect IEEE-754 floating-point value is finite.
 * @param VAL Floating-point expression.
 */
#define GREATEST_EXPECT_FINITE(VAL)                                            \
  GREATEST_EXPECT_FINITEm(#VAL " is not finite", VAL)
/**
 * @brief Non-fatally expect IEEE-754 floating-point value is NaN.
 * @param VAL Floating-point expression.
 */
#define GREATEST_EXPECT_NAN(VAL) GREATEST_EXPECT_NANm(#VAL " is not NaN", VAL)
/**
 * @brief Non-fatally expect two greatest_rect_t boxes match within +/- TOL.
 * @param EXP Expected greatest_rect_t value.
 * @param GOT Actual greatest_rect_t value.
 * @param TOL Non-negative component tolerance.
 */
#define GREATEST_EXPECT_RECT_IN_RANGE(EXP, GOT, TOL)                           \
  GREATEST_EXPECT_RECT_IN_RANGEm(#EXP " != " #GOT " +/- " #TOL, EXP, GOT, TOL)
/**
 * @brief Non-fatally expect two non-NUL-terminated byte spans are equal.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_SPAN_EQ(EXP_P, EXP_L, GOT_P, GOT_L)                    \
  GREATEST_EXPECT_SPAN_EQm(#EXP_P " != " #GOT_P, EXP_P, EXP_L, GOT_P, GOT_L)
/**
 * @brief Non-fatally expect two non-NUL spans match case-insensitively (ASCII).
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_SPAN_CASE_EQ(EXP_P, EXP_L, GOT_P, GOT_L)               \
  GREATEST_EXPECT_SPAN_CASE_EQm(#EXP_P " != " #GOT_P, EXP_P, EXP_L, GOT_P,     \
                                GOT_L)
/**
 * @brief Non-fatally expect null-terminated C string equals non-NUL span.
 * @param EXP_S Expected null-terminated C string.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_STR_SPAN_EQ(EXP_S, GOT_P, GOT_L)                       \
  GREATEST_EXPECT_STR_SPAN_EQm(#EXP_S " != " #GOT_P, EXP_S, GOT_P, GOT_L)
/**
 * @brief Non-fatally expect ASCII case-insensitive C string equality.
 * @param EXP Expected C string.
 * @param GOT Actual C string.
 */
#define GREATEST_EXPECT_STRCASE_EQ(EXP, GOT)                                   \
  GREATEST_EXPECT_STRCASE_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect HAYSTACK contains NEEDLE substring.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected substring.
 */
#define GREATEST_EXPECT_STR_CONTAINS(HAYSTACK, NEEDLE)                         \
  GREATEST_EXPECT_STR_CONTAINSm(#HAYSTACK " missing " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Non-fatally expect HAYSTACK starts with NEEDLE prefix.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected prefix.
 */
#define GREATEST_EXPECT_STR_PREFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_EXPECT_STR_PREFIXm(#HAYSTACK " prefix != " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Non-fatally expect HAYSTACK ends with NEEDLE suffix.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected suffix.
 */
#define GREATEST_EXPECT_STR_SUFFIX(HAYSTACK, NEEDLE)                           \
  GREATEST_EXPECT_STR_SUFFIXm(#HAYSTACK " suffix != " #NEEDLE, HAYSTACK, NEEDLE)
/**
 * @brief Non-fatally expect multi-line C strings match with line:col diff.
 * @param EXP Expected multi-line C string.
 * @param GOT Actual multi-line C string.
 */
#define GREATEST_EXPECT_TEXT_EQ(EXP, GOT)                                      \
  GREATEST_EXPECT_TEXT_EQm(#EXP " != " #GOT, EXP, GOT)
/**
 * @brief Non-fatally expect spy sequence matches expected C string array.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_ARR Array of expected const char * event names.
 * @param EXP_N Number of items in EXP_ARR.
 */
#define GREATEST_EXPECT_SPY_SEQ(SPY, EXP_ARR, EXP_N)                           \
  GREATEST_EXPECT_SPY_SEQm(#SPY " != " #EXP_ARR, SPY, EXP_ARR, EXP_N)
/**
 * @brief Non-fatally expect spy sequence matches comma-separated CSV string.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_CSV Comma-separated expected event names ("" for empty).
 */
#define GREATEST_EXPECT_SPY_CSV(SPY, EXP_CSV)                                  \
  GREATEST_EXPECT_SPY_CSVm(#SPY " != " #EXP_CSV, SPY, EXP_CSV)
#endif

/**
 * @brief Non-fatally expect COND is true, with custom message.
 * @param MSG Custom failure message string (or NULL).
 * @param COND Boolean condition expected to be true.
 */
#define GREATEST_EXPECTm(MSG, COND)                                            \
  do {                                                                         \
    volatile int greatest_exp_fail = !(COND);                                  \
    greatest_info.assertions++;                                                \
    if (greatest_exp_fail) {                                                   \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect COND is false, with custom message.
 * @param MSG Custom failure message string (or NULL).
 * @param COND Boolean condition expected to be false.
 */
#define GREATEST_EXPECT_FALSEm(MSG, COND)                                      \
  do {                                                                         \
    volatile int greatest_exp_false_fail = !!(COND);                           \
    greatest_info.assertions++;                                                \
    if (greatest_exp_false_fail) {                                             \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Internal relational non-fatal expectation macro.
 * @param REL Relational binary operator token.
 * @param MSG Custom failure message string (or NULL).
 * @param EXP Left-hand operand.
 * @param GOT Right-hand operand.
 */
#define GREATEST__EXPECT_REL(REL, MSG, EXP, GOT)                               \
  do {                                                                         \
    volatile int greatest_exp_rel_fail = !((EXP)REL(GOT));                     \
    greatest_info.assertions++;                                                \
    if (greatest_exp_rel_fail) {                                               \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect E == G, with custom message.
 * @param MSG Custom failure message.
 * @param E Expected value.
 * @param G Actual value.
 */
#define GREATEST_EXPECT_EQm(MSG, E, G) GREATEST__EXPECT_REL(==, MSG, E, G)

/**
 * @brief Non-fatally expect E != G, with custom message.
 * @param MSG Custom failure message.
 * @param E Unexpected value.
 * @param G Actual value.
 */
#define GREATEST_EXPECT_NEQm(MSG, E, G) GREATEST__EXPECT_REL(!=, MSG, E, G)

/**
 * @brief Non-fatally expect E > G, with custom message.
 * @param MSG Custom failure message.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_EXPECT_GTm(MSG, E, G) GREATEST__EXPECT_REL(>, MSG, E, G)

/**
 * @brief Non-fatally expect E >= G, with custom message.
 * @param MSG Custom failure message.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_EXPECT_GTEm(MSG, E, G) GREATEST__EXPECT_REL(>=, MSG, E, G)

/**
 * @brief Non-fatally expect E < G, with custom message.
 * @param MSG Custom failure message.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_EXPECT_LTm(MSG, E, G) GREATEST__EXPECT_REL(<, MSG, E, G)

/**
 * @brief Non-fatally expect E <= G, with custom message.
 * @param MSG Custom failure message.
 * @param E Left-hand operand.
 * @param G Right-hand operand.
 */
#define GREATEST_EXPECT_LTEm(MSG, E, G) GREATEST__EXPECT_REL(<=, MSG, E, G)

/**
 * @brief Non-fatally expect EXP == GOT printing formatted values on mismatch.
 * @param MSG Custom failure message.
 * @param EXP Expected value.
 * @param GOT Actual value.
 * @param FMT Printf format string.
 */
#define GREATEST_EXPECT_EQ_FMTm(MSG, EXP, GOT, FMT)                            \
  do {                                                                         \
    volatile int greatest_exp_not_eq = ((EXP) != (GOT));                       \
    greatest_info.assertions++;                                                \
    if (greatest_exp_not_eq) {                                                 \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ");                       \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT, FMT, EXP);                         \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");                       \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT, FMT, GOT);                         \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n");                                 \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect enum equality printing names via ENUM_STR.
 * @param MSG Custom failure message.
 * @param EXP Expected enum constant.
 * @param GOT Actual enum constant.
 * @param ENUM_STR Enum-to-string formatter function.
 */
#define GREATEST_EXPECT_ENUM_EQm(MSG, EXP, GOT, ENUM_STR)                      \
  do {                                                                         \
    int greatest_EXP = (int)(EXP);                                             \
    int greatest_GOT = (int)(GOT);                                             \
    volatile int greatest_enum_neq = (greatest_EXP != greatest_GOT);           \
    greatest_enum_str_fun *greatest_ENUM_STR = ENUM_STR;                       \
    greatest_info.assertions++;                                                \
    if (greatest_enum_neq) {                                                   \
      const char *greatest_exp_s = NULL;                                       \
      const char *greatest_got_s = NULL;                                       \
      if (greatest_ENUM_STR == NULL ||                                         \
          greatest_ENUM_STR(greatest_EXP, &greatest_exp_s) !=                  \
              GREATEST_ERR_SUCCESS ||                                          \
          greatest_ENUM_STR(greatest_GOT, &greatest_got_s) !=                  \
              GREATEST_ERR_SUCCESS) {                                          \
        GREATEST_EXPECT_FAILm("ENUM_STR callback failed!");                    \
      } else {                                                                 \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s",                    \
                         greatest_exp_s != NULL ? greatest_exp_s : "(null)");  \
        GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: %s\n",                  \
                         greatest_got_s != NULL ? greatest_got_s : "(null)");  \
        GREATEST_EXPECT_FAILm(MSG);                                            \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect GOT within EXP +/- TOL (rejecting IEEE-754 NaN).
 * @param MSG Custom failure message.
 * @param EXP Expected center value.
 * @param GOT Actual floating-point value.
 * @param TOL Allowed non-negative tolerance.
 */
#define GREATEST_EXPECT_IN_RANGEm(MSG, EXP, GOT, TOL)                          \
  do {                                                                         \
    GREATEST_FLOAT greatest_EXP = (EXP);                                       \
    GREATEST_FLOAT greatest_GOT = (GOT);                                       \
    GREATEST_FLOAT greatest_TOL = (TOL);                                       \
    volatile int greatest_out_of_range =                                       \
        !greatest_math_float_near(greatest_EXP, greatest_GOT, greatest_TOL);   \
    greatest_info.assertions++;                                                \
    if (greatest_out_of_range) {                                               \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: " GREATEST_FLOAT_FMT                       \
                       " +/- " GREATEST_FLOAT_FMT                              \
                       "\n     Got: " GREATEST_FLOAT_FMT "\n",                 \
                       greatest_EXP, greatest_TOL, greatest_GOT);              \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect custom type equality using TYPE_INFO callbacks.
 * @param MSG Custom failure message.
 * @param EXP Pointer to expected value.
 * @param GOT Pointer to actual value.
 * @param TYPE_INFO Pointer to greatest_type_info callbacks.
 * @param UDATA Arbitrary user closure pointer.
 */
#define GREATEST_EXPECT_EQUAL_Tm(MSG, EXP, GOT, TYPE_INFO, UDATA)              \
  do {                                                                         \
    greatest_type_info *type_info = (TYPE_INFO);                               \
    int greatest_eq = 0;                                                       \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_equal_t(EXP, GOT, type_info, UDATA,                 \
                                   &greatest_eq) != GREATEST_ERR_SUCCESS ||    \
        !greatest_eq) {                                                        \
      if (type_info == NULL || type_info->equal == NULL) {                     \
        GREATEST_EXPECT_FAILm("type_info->equal callback missing!");           \
      } else {                                                                 \
        GREATEST_EXPECT_FAILm(MSG);                                            \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect C string equality, with custom message.
 * @param MSG Custom failure message.
 * @param EXP Expected null-terminated string.
 * @param GOT Actual null-terminated string.
 */
#define GREATEST_EXPECT_STR_EQm(MSG, EXP, GOT)                                 \
  GREATEST_EXPECT_EQUAL_Tm(MSG, EXP, GOT, &greatest_type_info_string, NULL)

/**
 * @brief Non-fatally expect bounded C string equality, with custom message.
 * @param MSG Custom failure message.
 * @param EXP Expected string prefix.
 * @param GOT Actual string prefix.
 * @param SIZE Maximum bytes to compare.
 */
#define GREATEST_EXPECT_STRN_EQm(MSG, EXP, GOT, SIZE)                          \
  do {                                                                         \
    size_t greatest_exp_sz = (SIZE);                                           \
    GREATEST_EXPECT_EQUAL_Tm(MSG, EXP, GOT, &greatest_type_info_string,        \
                             &greatest_exp_sz);                                \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect raw memory equality, with custom message.
 * @param MSG Custom failure message.
 * @param EXP Expected byte buffer.
 * @param GOT Actual byte buffer.
 * @param SIZE Number of bytes to compare.
 */
#define GREATEST_EXPECT_MEM_EQm(MSG, EXP, GOT, SIZE)                           \
  do {                                                                         \
    greatest_memory_cmp_env greatest_exp_env = {NULL, NULL, 0U};               \
    greatest_exp_env.exp = (const unsigned char *)(EXP);                       \
    greatest_exp_env.got = (const unsigned char *)(GOT);                       \
    greatest_exp_env.size = (SIZE);                                            \
    GREATEST_EXPECT_EQUAL_Tm(MSG, greatest_exp_env.exp, greatest_exp_env.got,  \
                             &greatest_type_info_memory, &greatest_exp_env);   \
  } while (GREATEST_WHILE_0)

/**
 * @brief Internal single-evaluation typed non-fatal equality helper.
 * @param TYPE C89 storage type for EXP and GOT.
 * @param FMT Printf format string literal.
 * @param CAST_T Printf argument cast type matching FMT.
 * @param MSG Custom failure message string.
 * @param EXP Expected expression (evaluated once).
 * @param GOT Actual expression (evaluated once).
 */
#define GREATEST__EXPECT_TYPED_EQm(TYPE, FMT, CAST_T, MSG, EXP, GOT)           \
  do {                                                                         \
    TYPE greatest_t_exp = (TYPE)(EXP);                                         \
    TYPE greatest_t_got = (TYPE)(GOT);                                         \
    volatile int greatest_t_neq = (greatest_t_exp != greatest_t_got);          \
    greatest_info.assertions++;                                                \
    if (greatest_t_neq) {                                                      \
      GREATEST_FPRINTF_EXT(GREATEST_STDOUT,                                    \
                           "\nExpected: " FMT "\n     Got: " FMT "\n",         \
                           (CAST_T)greatest_t_exp, (CAST_T)greatest_t_got);    \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect signed int equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected int expression.
 * @param GOT Actual int expression.
 */
#define GREATEST_EXPECT_EQ_INTm(MSG, EXP, GOT)                                 \
  GREATEST__EXPECT_TYPED_EQm(int, GREATEST_INT_FMT, int, MSG, EXP, GOT)

/**
 * @brief Non-fatally expect unsigned int equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected unsigned int expression.
 * @param GOT Actual unsigned int expression.
 */
#define GREATEST_EXPECT_EQ_UINTm(MSG, EXP, GOT)                                \
  GREATEST__EXPECT_TYPED_EQm(unsigned int, GREATEST_UINT_FMT, unsigned int,    \
                             MSG, EXP, GOT)

/**
 * @brief Non-fatally expect signed long equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected long expression.
 * @param GOT Actual long expression.
 */
#define GREATEST_EXPECT_EQ_LONGm(MSG, EXP, GOT)                                \
  GREATEST__EXPECT_TYPED_EQm(long, GREATEST_LONG_FMT, long, MSG, EXP, GOT)

/**
 * @brief Non-fatally expect unsigned long equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected unsigned long expression.
 * @param GOT Actual unsigned long expression.
 */
#define GREATEST_EXPECT_EQ_ULONGm(MSG, EXP, GOT)                               \
  GREATEST__EXPECT_TYPED_EQm(unsigned long, GREATEST_ULONG_FMT, unsigned long, \
                             MSG, EXP, GOT)

/**
 * @brief Non-fatally expect signed 64-bit equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_i64_t expression.
 * @param GOT Actual greatest_i64_t expression.
 */
#define GREATEST_EXPECT_EQ_I64m(MSG, EXP, GOT)                                 \
  GREATEST__EXPECT_TYPED_EQm(greatest_i64_t, GREATEST_INT64_FMT,               \
                             greatest_i64_t, MSG, EXP, GOT)

/**
 * @brief Non-fatally expect unsigned 64-bit equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_u64_t expression.
 * @param GOT Actual greatest_u64_t expression.
 */
#define GREATEST_EXPECT_EQ_U64m(MSG, EXP, GOT)                                 \
  GREATEST__EXPECT_TYPED_EQm(greatest_u64_t, GREATEST_UINT64_FMT,              \
                             greatest_u64_t, MSG, EXP, GOT)

/**
 * @brief Non-fatally expect size_t equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected size_t expression.
 * @param GOT Actual size_t expression.
 */
#define GREATEST_EXPECT_EQ_SIZEm(MSG, EXP, GOT)                                \
  GREATEST__EXPECT_TYPED_EQm(size_t, GREATEST_SIZE_FMT, greatest_size_fmt_t,   \
                             MSG, EXP, GOT)

/**
 * @brief Non-fatally expect pointer equality, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected pointer expression.
 * @param GOT Actual pointer expression.
 */
#define GREATEST_EXPECT_EQ_PTRm(MSG, EXP, GOT)                                 \
  GREATEST__EXPECT_TYPED_EQm(const void *, GREATEST_PTR_FMT, const void *,     \
                             MSG, EXP, GOT)

/**
 * @brief Non-fatally expect pointer is NULL, with message.
 * @param MSG Custom failure message.
 * @param PTR Pointer expression expected to be NULL.
 */
#define GREATEST_EXPECT_NULLm(MSG, PTR)                                        \
  do {                                                                         \
    const void *greatest_p_got = (const void *)(PTR);                          \
    volatile int greatest_p_nonnull = (greatest_p_got != NULL);                \
    greatest_info.assertions++;                                                \
    if (greatest_p_nonnull) {                                                  \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: NULL\n     Got: " GREATEST_PTR_FMT "\n",   \
                       greatest_p_got);                                        \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect pointer is non-NULL, with message.
 * @param MSG Custom failure message.
 * @param PTR Pointer expression expected to be non-NULL.
 */
#define GREATEST_EXPECT_NOT_NULLm(MSG, PTR)                                    \
  do {                                                                         \
    const void *greatest_p_got = (const void *)(PTR);                          \
    volatile int greatest_p_isnull = (greatest_p_got == NULL);                 \
    greatest_info.assertions++;                                                \
    if (greatest_p_isnull) {                                                   \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: non-NULL\n     Got: NULL\n");              \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect error/status code equals 0, with message.
 * @param MSG Custom failure message.
 * @param RC Status expression expected to evaluate to 0.
 */
#define GREATEST_EXPECT_OKm(MSG, RC)                                           \
  GREATEST__EXPECT_TYPED_EQm(int, GREATEST_INT_FMT, int, MSG, 0, RC)

/**
 * @brief Non-fatally expect IEEE-754 floating-point value is finite, with
 * message.
 * @param MSG Custom failure message.
 * @param VAL Floating-point expression.
 */
#define GREATEST_EXPECT_FINITEm(MSG, VAL)                                      \
  do {                                                                         \
    GREATEST_FLOAT greatest_fin_v = (GREATEST_FLOAT)(VAL);                     \
    volatile int greatest_not_fin = !greatest_math_is_finite(greatest_fin_v);  \
    greatest_info.assertions++;                                                \
    if (greatest_not_fin) {                                                    \
      GREATEST_FPRINTF(                                                        \
          GREATEST_STDOUT,                                                     \
          "\nExpected: finite float\n     Got: " GREATEST_FLOAT_FMT "\n",      \
          greatest_fin_v);                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect IEEE-754 floating-point value is NaN, with message.
 * @param MSG Custom failure message.
 * @param VAL Floating-point expression.
 */
#define GREATEST_EXPECT_NANm(MSG, VAL)                                         \
  do {                                                                         \
    GREATEST_FLOAT greatest_nan_v = (GREATEST_FLOAT)(VAL);                     \
    volatile int greatest_not_nan = !greatest_math_is_nan(greatest_nan_v);     \
    greatest_info.assertions++;                                                \
    if (greatest_not_nan) {                                                    \
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: NaN\n     Got: " GREATEST_FLOAT_FMT "\n",  \
                       greatest_nan_v);                                        \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect two greatest_rect_t boxes match within +/- TOL,
 * with message.
 * @param MSG Custom failure message.
 * @param EXP Expected greatest_rect_t value.
 * @param GOT Actual greatest_rect_t value.
 * @param TOL Non-negative component tolerance.
 */
#define GREATEST_EXPECT_RECT_IN_RANGEm(MSG, EXP, GOT, TOL)                     \
  do {                                                                         \
    greatest_rect_t greatest_r_exp = (EXP);                                    \
    greatest_rect_t greatest_r_got = (GOT);                                    \
    int greatest_r_eq = 0;                                                     \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_rect_in_range(                                      \
            &greatest_r_exp, &greatest_r_got, (GREATEST_FLOAT)(TOL),           \
            &greatest_r_eq) != GREATEST_ERR_SUCCESS ||                         \
        !greatest_r_eq) {                                                      \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect two non-NUL-terminated byte spans match, with
 * message.
 * @param MSG Custom failure message.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_SPAN_EQm(MSG, EXP_P, EXP_L, GOT_P, GOT_L)              \
  do {                                                                         \
    int greatest_sp_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq((EXP_P), (size_t)(EXP_L), (GOT_P),          \
                                   (size_t)(GOT_L), 0,                         \
                                   &greatest_sp_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_sp_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect two non-NUL spans match case-insensitively (ASCII),
 * with message.
 * @param MSG Custom failure message.
 * @param EXP_P Expected span pointer.
 * @param EXP_L Expected span length.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_SPAN_CASE_EQm(MSG, EXP_P, EXP_L, GOT_P, GOT_L)         \
  do {                                                                         \
    int greatest_sp_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq((EXP_P), (size_t)(EXP_L), (GOT_P),          \
                                   (size_t)(GOT_L), 1,                         \
                                   &greatest_sp_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_sp_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect C string equals non-NUL span, with message.
 * @param MSG Custom failure message.
 * @param EXP_S Expected null-terminated C string.
 * @param GOT_P Actual span pointer.
 * @param GOT_L Actual span length.
 */
#define GREATEST_EXPECT_STR_SPAN_EQm(MSG, EXP_S, GOT_P, GOT_L)                 \
  do {                                                                         \
    const char *greatest_ss_exp = (EXP_S);                                     \
    size_t greatest_ss_len =                                                   \
        greatest_ss_exp != NULL ? strlen(greatest_ss_exp) : 1U;                \
    int greatest_ss_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_span_eq(greatest_ss_exp, greatest_ss_len, (GOT_P),  \
                                   (size_t)(GOT_L), 0,                         \
                                   &greatest_ss_eq) != GREATEST_ERR_SUCCESS || \
        !greatest_ss_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect ASCII case-insensitive C string equality, with
 * message.
 * @param MSG Custom failure message.
 * @param EXP Expected C string.
 * @param GOT Actual C string.
 */
#define GREATEST_EXPECT_STRCASE_EQm(MSG, EXP, GOT)                             \
  do {                                                                         \
    int greatest_sc_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_strcase_eq((EXP), (GOT), &greatest_sc_eq) !=        \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_sc_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect HAYSTACK contains NEEDLE substring, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected substring.
 */
#define GREATEST_EXPECT_STR_CONTAINSm(MSG, HAYSTACK, NEEDLE)                   \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_contains(                                       \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect HAYSTACK starts with NEEDLE prefix, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected prefix.
 */
#define GREATEST_EXPECT_STR_PREFIXm(MSG, HAYSTACK, NEEDLE)                     \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_prefix(                                         \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect HAYSTACK ends with NEEDLE suffix, with message.
 * @param MSG Custom failure message.
 * @param HAYSTACK Target C string.
 * @param NEEDLE Expected suffix.
 */
#define GREATEST_EXPECT_STR_SUFFIXm(MSG, HAYSTACK, NEEDLE)                     \
  do {                                                                         \
    int greatest_sr_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_str_suffix(                                         \
            (HAYSTACK), (NEEDLE), &greatest_sr_eq) != GREATEST_ERR_SUCCESS ||  \
        !greatest_sr_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect multi-line C strings match with line:col caret
 * diff, with message.
 * @param MSG Custom failure message.
 * @param EXP Expected multi-line C string.
 * @param GOT Actual multi-line C string.
 */
#define GREATEST_EXPECT_TEXT_EQm(MSG, EXP, GOT)                                \
  do {                                                                         \
    int greatest_tx_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_text_eq((EXP), (GOT), &greatest_tx_eq) !=           \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_tx_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

#if GREATEST_USE_SNAPSHOTS
/**
 * @brief Non-fatally expect C string STR matches or updates golden file PATH,
 * with message.
 * @param MSG Custom failure message.
 * @param PATH Golden snapshot file path.
 * @param STR Null-terminated text content.
 */
#define GREATEST_EXPECT_SNAPSHOT_TEXTm(MSG, PATH, STR)                         \
  do {                                                                         \
    const char *greatest_sn_s = (STR);                                         \
    size_t greatest_sn_l = greatest_sn_s != NULL ? strlen(greatest_sn_s) : 0U; \
    int greatest_sn_ok = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_sn_s == NULL ||                                               \
        greatest_do_snapshot((PATH), greatest_sn_s, greatest_sn_l, 1,          \
                             &greatest_sn_ok) != GREATEST_ERR_SUCCESS ||       \
        !greatest_sn_ok) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect C string STR matches or updates golden file PATH.
 * @param PATH Golden snapshot file path.
 * @param STR Null-terminated text content.
 */
#define GREATEST_EXPECT_SNAPSHOT_TEXT(PATH, STR)                               \
  GREATEST_EXPECT_SNAPSHOT_TEXTm("text snapshot mismatch", PATH, STR)

/**
 * @brief Non-fatally expect binary buffer DATA matches or updates golden file
 * PATH, with message.
 * @param MSG Custom failure message.
 * @param PATH Golden snapshot file path.
 * @param DATA Pointer to binary byte buffer.
 * @param LEN Byte length of DATA.
 */
#define GREATEST_EXPECT_SNAPSHOT_BINm(MSG, PATH, DATA, LEN)                    \
  do {                                                                         \
    int greatest_sn_ok = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_snapshot((PATH), (DATA), (size_t)(LEN), 0,                 \
                             &greatest_sn_ok) != GREATEST_ERR_SUCCESS ||       \
        !greatest_sn_ok) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect binary buffer DATA matches or updates golden file
 * PATH.
 * @param PATH Golden snapshot file path.
 * @param DATA Pointer to binary byte buffer.
 * @param LEN Byte length of DATA.
 */
#define GREATEST_EXPECT_SNAPSHOT_BIN(PATH, DATA, LEN)                          \
  GREATEST_EXPECT_SNAPSHOT_BINm("binary snapshot mismatch", PATH, DATA, LEN)
#endif /* GREATEST_USE_SNAPSHOTS */

#if GREATEST_USE_DISPLAY
/**
 * @brief Non-fatally expect two greatest_image_view_t RGBA buffers match within
 * tolerance, with message.
 * @param MSG Custom failure message.
 * @param EXP_IMG Pointer to expected greatest_image_view_t.
 * @param GOT_IMG Pointer to actual greatest_image_view_t.
 * @param MAX_DELTA Maximum allowed per-channel absolute difference (0..255).
 * @param MAX_BAD Maximum allowed pixels exceeding MAX_DELTA.
 */
#define GREATEST_EXPECT_PIXELS_NEARm(MSG, EXP_IMG, GOT_IMG, MAX_DELTA,         \
                                     MAX_BAD)                                  \
  do {                                                                         \
    int greatest_px_eq = 0;                                                    \
    greatest_info.assertions++;                                                \
    if (greatest_do_assert_pixels_near(                                        \
            (EXP_IMG), (GOT_IMG), (unsigned char)(MAX_DELTA),                  \
            (unsigned long)(MAX_BAD),                                          \
            &greatest_px_eq) != GREATEST_ERR_SUCCESS ||                        \
        !greatest_px_eq) {                                                     \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect two greatest_image_view_t RGBA buffers match within
 * tolerance.
 * @param EXP_IMG Pointer to expected greatest_image_view_t.
 * @param GOT_IMG Pointer to actual greatest_image_view_t.
 * @param MAX_DELTA Maximum allowed per-channel absolute difference (0..255).
 * @param MAX_BAD Maximum allowed pixels exceeding MAX_DELTA.
 */
#define GREATEST_EXPECT_PIXELS_NEAR(EXP_IMG, GOT_IMG, MAX_DELTA, MAX_BAD)      \
  GREATEST_EXPECT_PIXELS_NEARm("RGBA framebuffer mismatch", EXP_IMG, GOT_IMG,  \
                               MAX_DELTA, MAX_BAD)
#endif /* GREATEST_USE_DISPLAY */

/**
 * @brief Non-fatally expect spy sequence matches expected array, with message.
 * @param MSG Custom failure message.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_ARR Array of expected const char * event names.
 * @param EXP_N Number of items in EXP_ARR.
 */
#define GREATEST_EXPECT_SPY_SEQm(MSG, SPY, EXP_ARR, EXP_N)                     \
  do {                                                                         \
    int greatest_spy_eq = 0;                                                   \
    greatest_info.assertions++;                                                \
    if (greatest_spy_check_seq((SPY), (EXP_ARR), (size_t)(EXP_N),              \
                               &greatest_spy_eq) != GREATEST_ERR_SUCCESS ||    \
        !greatest_spy_eq) {                                                    \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect spy sequence matches CSV string, with message.
 * @param MSG Custom failure message.
 * @param SPY Pointer to greatest_spy_t.
 * @param EXP_CSV Comma-separated expected event names ("" for empty).
 */
#define GREATEST_EXPECT_SPY_CSVm(MSG, SPY, EXP_CSV)                            \
  do {                                                                         \
    int greatest_spy_eq = 0;                                                   \
    greatest_info.assertions++;                                                \
    if (greatest_spy_check_csv((SPY), (EXP_CSV), &greatest_spy_eq) !=          \
            GREATEST_ERR_SUCCESS ||                                            \
        !greatest_spy_eq) {                                                    \
      GREATEST_EXPECT_FAILm(MSG);                                              \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect STMT finishes within MAX_MS milliseconds, with
 * message.
 * @param MSG Custom failure message.
 * @param MAX_MS Maximum allowed elapsed milliseconds.
 * @param STMT Statement or block under test.
 */
#define GREATEST_EXPECT_COMPLETED_WITHIN_MSm(MSG, MAX_MS, STMT)                \
  do {                                                                         \
    unsigned long greatest_t0_ms = 0UL;                                        \
    unsigned long greatest_t1_ms = 0UL;                                        \
    unsigned long greatest_dt_ms = 0UL;                                        \
    greatest_err_t greatest_wt_rc = greatest_wall_time_ms(&greatest_t0_ms);    \
    if (greatest_wt_rc != GREATEST_ERR_SUCCESS) {                              \
      GREATEST_EXPECT_FAILm("greatest_wall_time_ms start failed");             \
    } else {                                                                   \
      STMT;                                                                    \
      greatest_wt_rc = greatest_wall_time_ms(&greatest_t1_ms);                 \
      greatest_info.assertions++;                                              \
      if (greatest_wt_rc != GREATEST_ERR_SUCCESS) {                            \
        GREATEST_EXPECT_FAILm("greatest_wall_time_ms end failed");             \
      } else {                                                                 \
        greatest_dt_ms = greatest_t1_ms >= greatest_t0_ms                      \
                             ? (greatest_t1_ms - greatest_t0_ms)               \
                             : 0UL;                                            \
        if (greatest_dt_ms > (unsigned long)(MAX_MS)) {                        \
          GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\nExpected <= " GREATEST_ULONG_FMT                 \
                           " ms\n     Got: " GREATEST_ULONG_FMT " ms\n",       \
                           (unsigned long)(MAX_MS), greatest_dt_ms);           \
          GREATEST_EXPECT_FAILm(MSG);                                          \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/**
 * @brief Non-fatally expect STMT finishes within MAX_MS milliseconds.
 * @param MAX_MS Maximum allowed elapsed milliseconds.
 * @param STMT Statement or block under test.
 */
#define GREATEST_EXPECT_COMPLETED_WITHIN_MS(MAX_MS, STMT)                      \
  GREATEST_EXPECT_COMPLETED_WITHIN_MSm("execution time budget exceeded",       \
                                       MAX_MS, STMT)

#if defined(GREATEST_IMPLEMENTATION)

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

/**
 * @brief Evaluate active OOM fault-injection rules for an allocation attempt.
 * @param oom Pointer to active OOM state.
 * @param add_bytes Net increase in live heap bytes.
 * @param single_bytes Total size of the individual allocation request.
 * @return GREATEST_ERR_SUCCESS if allowed, or GREATEST_ERR_OUT_OF_MEMORY.
 */
NO_DISCARD static greatest_err_t
greatest_oom_check_fault(greatest_oom_info_t *oom, size_t add_bytes,
                         size_t single_bytes) {
  unsigned long call_num = 0UL;
  oom->total_allocs++;
  call_num = oom->total_allocs;
  if (oom->fail_after > 0UL) {
    if (oom->fail_sticky != 0U) {
      if (call_num >= oom->fail_after) {
        oom->injected_failures++;
        return GREATEST_ERR_OUT_OF_MEMORY;
      }
    } else if (call_num == oom->fail_after) {
      oom->fail_after = 0UL;
      oom->injected_failures++;
      return GREATEST_ERR_OUT_OF_MEMORY;
    }
  }
  if (oom->fail_every > 0UL && (call_num % oom->fail_every) == 0UL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  if (oom->max_single_alloc > 0U && single_bytes > oom->max_single_alloc) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  if (oom->max_live_bytes > 0U &&
      (oom->live_bytes + add_bytes) > oom->max_live_bytes) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked allocation helper.
 * @param oom Target OOM state instance.
 * @param size Bytes requested.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving allocated memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/invalid args.
 */
NO_DISCARD static greatest_err_t
greatest_oom_alloc_ctx(greatest_oom_info_t *oom, size_t size, const char *file,
                       unsigned int line, void **out_ptr) {
  size_t i = 0U;
  size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;
  size_t alloc_sz = 0U;
  void *raw = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == NULL) {
      slot_idx = i;
      break;
    }
  }
  if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {
    return GREATEST_ERR_BOUNDS;
  }
  rc = greatest_oom_check_fault(oom, size, size);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  alloc_sz = size > 0U ? size : 1U;
  raw = GREATEST_MALLOC(alloc_sz);
  if (raw == NULL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  oom->slots[slot_idx].ptr = raw;
  oom->slots[slot_idx].size = size;
  oom->slots[slot_idx].file = file;
  oom->slots[slot_idx].line = line;
  oom->live_blocks++;
  oom->live_bytes += size;
  if (oom->live_bytes > oom->peak_bytes) {
    oom->peak_bytes = oom->live_bytes;
  }
  *out_ptr = raw;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked zeroed array allocation helper.
 * @param oom Target OOM state instance.
 * @param nmemb Element count.
 * @param size Element byte size.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving zeroed memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/overflow.
 */
NO_DISCARD static greatest_err_t
greatest_oom_calloc_ctx(greatest_oom_info_t *oom, size_t nmemb, size_t size,
                        const char *file, unsigned int line, void **out_ptr) {
  size_t total = 0U;
  void *raw = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  if (nmemb != 0U && size > (~(size_t)0U) / nmemb) {
    return GREATEST_ERR_BOUNDS;
  }
  total = nmemb * size;
  rc = greatest_oom_alloc_ctx(oom, total, file, line, &raw);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (total > 0U) {
    memset(raw, 0, total);
  }
  *out_ptr = raw;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked reallocation helper preserving original block on
 * OOM.
 * @param oom Target OOM state instance.
 * @param ptr Existing tracked pointer (or NULL).
 * @param size New byte size requested.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving resized memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/untracked ptr.
 */
NO_DISCARD static greatest_err_t
greatest_oom_realloc_ctx(greatest_oom_info_t *oom, void *ptr, size_t size,
                         const char *file, unsigned int line, void **out_ptr) {
  size_t i = 0U;
  size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;
  size_t old_size = 0U;
  size_t add_bytes = 0U;
  size_t alloc_sz = 0U;
  size_t copy_sz = 0U;
  void *new_ptr = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  if (ptr == NULL) {
    return greatest_oom_alloc_ctx(oom, size, file, line, out_ptr);
  }
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == ptr) {
      slot_idx = i;
      break;
    }
  }
  if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {
    oom->invalid_frees++;
    oom->last_invalid_free_file = file;
    oom->last_invalid_free_line = line;
    return GREATEST_ERR_DOUBLE_FREE;
  }
  old_size = oom->slots[slot_idx].size;
  add_bytes = size > old_size ? (size - old_size) : 0U;
  rc = greatest_oom_check_fault(oom, add_bytes, size);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  alloc_sz = size > 0U ? size : 1U;
  new_ptr = GREATEST_MALLOC(alloc_sz);
  if (new_ptr == NULL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  copy_sz = old_size < size ? old_size : size;
  if (copy_sz > 0U) {
    GREATEST_RAW_MEMCPY(new_ptr, alloc_sz, ptr, copy_sz);
  }
  GREATEST_FREE(ptr);
  oom->live_bytes = (oom->live_bytes - old_size) + size;
  if (oom->live_bytes > oom->peak_bytes) {
    oom->peak_bytes = oom->live_bytes;
  }
  oom->slots[slot_idx].ptr = new_ptr;
  oom->slots[slot_idx].size = size;
  oom->slots[slot_idx].file = file;
  oom->slots[slot_idx].line = line;
  *out_ptr = new_ptr;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked deallocation helper detecting double/invalid
 * frees.
 * @param oom Target OOM state instance.
 * @param ptr Tracked pointer to free (NULL is a no-op).
 * @param file Source filename.
 * @param line Source line number.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE.
 */
NO_DISCARD static greatest_err_t greatest_oom_free_ctx(greatest_oom_info_t *oom,
                                                       void *ptr,
                                                       const char *file,
                                                       unsigned int line) {
  size_t i = 0U;
  if (ptr == NULL) {
    return GREATEST_ERR_SUCCESS;
  }
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == ptr) {
      oom->live_bytes -= oom->slots[i].size;
      oom->live_blocks--;
      oom->total_frees++;
      oom->slots[i].ptr = NULL;
      oom->slots[i].size = 0U;
      oom->slots[i].file = NULL;
      oom->slots[i].line = 0U;
      GREATEST_FREE(ptr);
      return GREATEST_ERR_SUCCESS;
    }
  }
  oom->invalid_frees++;
  oom->last_invalid_free_file = file;
  oom->last_invalid_free_line = line;
  return GREATEST_ERR_DOUBLE_FREE;
}

/**
 * @brief Vtable alloc callback routing to udata greatest_run_info or global
 * state.
 * @param size Bytes requested.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving allocated block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t
greatest_oom_vtable_alloc(size_t size, void *udata, void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_alloc_ctx(&info->oom, size, "vtable_alloc", 0U, out_ptr);
}

/**
 * @brief Vtable calloc callback routing to udata greatest_run_info or global
 * state.
 * @param nmemb Element count.
 * @param size Element byte size.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving zeroed block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_calloc(size_t nmemb,
                                                            size_t size,
                                                            void *udata,
                                                            void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_calloc_ctx(&info->oom, nmemb, size, "vtable_calloc", 0U,
                                 out_ptr);
}

/**
 * @brief Vtable realloc callback routing to udata greatest_run_info or global
 * state.
 * @param ptr Existing block pointer (or NULL).
 * @param size New byte size requested.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving resized block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_realloc(void *ptr,
                                                             size_t size,
                                                             void *udata,
                                                             void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_realloc_ctx(&info->oom, ptr, size, "vtable_realloc", 0U,
                                  out_ptr);
}

/**
 * @brief Vtable free callback routing to udata greatest_run_info or global
 * state.
 * @param ptr Block pointer to free.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_free(void *ptr,
                                                          void *udata) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_free_ctx(&info->oom, ptr, "vtable_free", 0U);
}

NO_DISCARD greatest_err_t greatest_oom_reset(void) {
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_fail_after(unsigned long call_index,
                                                  int sticky) {
  if (sticky < 0 || sticky > 1) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.oom.fail_after = call_index;
  greatest_info.oom.fail_sticky = (unsigned char)sticky;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_fail_every(unsigned long period) {
  greatest_info.oom.fail_every = period;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_set_max_single(size_t max_bytes) {
  greatest_info.oom.max_single_alloc = max_bytes;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_set_budget(size_t max_live_bytes) {
  greatest_info.oom.max_live_bytes = max_live_bytes;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_alloc(size_t size, const char *file,
                                             unsigned int line,
                                             void **out_ptr) {
  return greatest_oom_alloc_ctx(&greatest_info.oom, size, file, line, out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_calloc(size_t nmemb, size_t size,
                                              const char *file,
                                              unsigned int line,
                                              void **out_ptr) {
  return greatest_oom_calloc_ctx(&greatest_info.oom, nmemb, size, file, line,
                                 out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_realloc(void *ptr, size_t size,
                                               const char *file,
                                               unsigned int line,
                                               void **out_ptr) {
  return greatest_oom_realloc_ctx(&greatest_info.oom, ptr, size, file, line,
                                  out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_free(void *ptr, const char *file,
                                            unsigned int line) {
  return greatest_oom_free_ctx(&greatest_info.oom, ptr, file, line);
}

NO_DISCARD greatest_err_t
greatest_oom_get_allocator(greatest_allocator_t *out_alloc) {
  if (out_alloc == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  out_alloc->alloc_fn = greatest_oom_vtable_alloc;
  out_alloc->calloc_fn = greatest_oom_vtable_calloc;
  out_alloc->realloc_fn = greatest_oom_vtable_realloc;
  out_alloc->free_fn = greatest_oom_vtable_free;
  out_alloc->udata = NULL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_get_stats(unsigned long *out_allocs,
                                                 unsigned long *out_frees,
                                                 size_t *out_live_bytes,
                                                 size_t *out_peak_bytes) {
  if (out_allocs != NULL) {
    *out_allocs = greatest_info.oom.total_allocs;
  }
  if (out_frees != NULL) {
    *out_frees = greatest_info.oom.total_frees;
  }
  if (out_live_bytes != NULL) {
    *out_live_bytes = greatest_info.oom.live_bytes;
  }
  if (out_peak_bytes != NULL) {
    *out_peak_bytes = greatest_info.oom.peak_bytes;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_check_leaks(void) {
  greatest_oom_info_t *oom = &greatest_info.oom;
  size_t i = 0U;
  if (oom->invalid_frees > 0UL) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nOOM ERROR: " GREATEST_ULONG_FMT
            " invalid/double free(s) (last at " GREATEST_FILE_LINE_FMT ")\n",
            oom->invalid_frees,
            oom->last_invalid_free_file != NULL ? oom->last_invalid_free_file
                                                : "?",
            oom->last_invalid_free_line) < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_DOUBLE_FREE;
  }
  if (oom->live_blocks > 0U) {
    for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
      if (oom->slots[i].ptr != NULL) {
        if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,
                                 "\nOOM LEAK: " GREATEST_SIZE_FMT
                                 " bytes at " GREATEST_FILE_LINE_FMT "\n",
                                 (greatest_size_fmt_t)oom->slots[i].size,
                                 oom->slots[i].file != NULL ? oom->slots[i].file
                                                            : "?",
                                 oom->slots[i].line) < 0) {
          return GREATEST_ERR_IO;
        }
      }
    }
    return GREATEST_ERR_LEAK_DETECTED;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_run_oom_sweep(greatest_oom_target_cb *cb,
                                                 void *udata, int sticky,
                                                 unsigned long *out_steps_run) {
  unsigned long limit = 0UL;
  unsigned long step = 0UL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  greatest_err_t leak_rc = GREATEST_ERR_SUCCESS;
  if (cb == NULL || out_steps_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_steps_run = 0UL;
  if (sticky < 0 || sticky > 1) {
    return GREATEST_ERR_BOUNDS;
  }
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  rc = cb(udata);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  leak_rc = greatest_oom_check_leaks();
  if (leak_rc != GREATEST_ERR_SUCCESS) {
    return leak_rc;
  }
  limit = greatest_info.oom.total_allocs;
  for (step = 1UL; step <= limit; step++) {
    if (step > (unsigned long)GREATEST_OOM_MAX_SWEEP_STEPS) {
      return GREATEST_ERR_BOUNDS;
    }
    memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
    greatest_info.oom.fail_after = step;
    greatest_info.oom.fail_sticky = (unsigned char)sticky;
    rc = cb(udata);
    if (rc != GREATEST_ERR_OUT_OF_MEMORY && rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    leak_rc = greatest_oom_check_leaks();
    if (leak_rc != GREATEST_ERR_SUCCESS) {
      return leak_rc;
    }
    *out_steps_run = step;
    if (greatest_info.oom.injected_failures > 0UL &&
        greatest_info.oom.total_allocs > limit) {
      limit = greatest_info.oom.total_allocs;
    }
  }
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Unpack IEEE-754 binary32/binary64 max-exponent and non-zero-mantissa
 * flags directly from memory representation without `<math.h>` or x87 FCOM.
 * @param val Floating-point value to inspect.
 * @param out_is_max_exp Set to 1 when all exponent bits are 1, else 0.
 * @param out_has_mant Set to 1 when any mantissa bit is 1, else 0.
 */
static void greatest_math_ieee_unpack(GREATEST_FLOAT val, int *out_is_max_exp,
                                      int *out_has_mant) {
  const GREATEST_FLOAT one = (GREATEST_FLOAT)1.0;
  const unsigned char *one_b = (const unsigned char *)&one;
  const unsigned char *b = (const unsigned char *)&val;
  unsigned int n = (unsigned int)sizeof(val);
  unsigned int be = (unsigned int)one_b[0] >> 5U;
  unsigned int is_f64 = n >> 3U;
  unsigned int i0 = (1U - be) * (n - 1U);
  unsigned int i1 = (1U - be) * (n - 2U) + be;
  unsigned int b0 = (unsigned int)b[i0];
  unsigned int b1 = (unsigned int)b[i1];
  unsigned int sh1 = 1U + 3U * is_f64;
  unsigned int sh2 = 7U - 3U * is_f64;
  unsigned int exp_max = 0xFFU + 0x700U * is_f64;
  unsigned int b1_mask = 0x7FU - 0x70U * is_f64;
  unsigned int exp_bits = ((b0 & 0x7FU) << sh1) | (b1 >> sh2);
  unsigned int mant_or = b1 & b1_mask;
  unsigned int k = 0U;
  for (k = 2U; k < n; k++) {
    unsigned int ik = (1U - be) * (n - 1U - k) + be * k;
    mant_or |= (unsigned int)b[ik];
  }
  *out_is_max_exp = (exp_bits == exp_max) ? 1 : 0;
  *out_has_mant = (mant_or != 0U) ? 1 : 0;
}

NO_DISCARD int greatest_math_is_nan(GREATEST_FLOAT val) {
  int is_max_exp = 0;
  int has_mant = 0;
  greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);
  return (is_max_exp != 0 && has_mant != 0) ? 1 : 0;
}

NO_DISCARD int greatest_math_is_finite(GREATEST_FLOAT val) {
  int is_max_exp = 0;
  int has_mant = 0;
  greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);
  return is_max_exp == 0 ? 1 : 0;
}

NO_DISCARD int greatest_math_float_near(GREATEST_FLOAT exp_v,
                                        GREATEST_FLOAT got_v,
                                        GREATEST_FLOAT tol) {
  if (greatest_math_is_nan(exp_v) || greatest_math_is_nan(got_v) ||
      greatest_math_is_nan(tol) || tol < (GREATEST_FLOAT)0.0) {
    return 0;
  }
  if ((exp_v > got_v && (exp_v - got_v) > tol) ||
      (exp_v < got_v && (got_v - exp_v) > tol)) {
    return 0;
  }
  return 1;
}

/**
 * @brief Fold an ASCII uppercase character ('A'..'Z') to lowercase.
 * @param ch Unsigned byte value.
 * @return Lowercase ASCII byte, or unchanged byte.
 */
NO_DISCARD static unsigned char greatest_math_ascii_lower(unsigned char ch) {
  if (ch >= (unsigned char)'A' && ch <= (unsigned char)'Z') {
    return (unsigned char)(ch + ((unsigned char)'a' - (unsigned char)'A'));
  }
  return ch;
}

/**
 * @brief Print a non-NUL-terminated byte span with visible C escape sequences.
 * @param ptr Pointer to span bytes (or NULL).
 * @param len Span byte length.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_print_escaped_span(const char *ptr,
                                                             size_t len) {
  static const char hex_digits[] = "0123456789abcdef";
  size_t i = 0U;
  if (ptr == NULL) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  for (i = 0U; i < len; i++) {
    unsigned char c = (unsigned char)ptr[i];
    char seq[5];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    seq[3] = '\0';
    seq[4] = '\0';
    if (c == (unsigned char)'\n') {
      seq[0] = '\\';
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (c == (unsigned char)'\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else if (c == (unsigned char)'\\') {
      seq[0] = '\\';
      seq[1] = '\\';
    } else if (c == (unsigned char)'"') {
      seq[0] = '\\';
      seq[1] = '"';
    } else if (c >= 0x20U && c <= 0x7eU) {
      seq[0] = (char)c;
    } else {
      seq[0] = '\\';
      seq[1] = 'x';
      seq[2] = hex_digits[(c >> 4) & 0x0fU];
      seq[3] = hex_digits[c & 0x0fU];
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT, "\" [len=" GREATEST_SIZE_FMT "]",
                           (greatest_size_fmt_t)len) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print a single text line up to '\n' or '\0' with visible '\r' and
 * '\t' markers.
 * @param line_ptr Start of line within a null-terminated string.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_print_text_line(const char *line_ptr) {
  size_t i = 0U;
  while (line_ptr[i] != '\0' && line_ptr[i] != '\n') {
    char seq[3];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    if (line_ptr[i] == '\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (line_ptr[i] == '\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else {
      seq[0] = line_ptr[i];
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    i++;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_rect_in_range(
    const greatest_rect_t *exp_r, const greatest_rect_t *got_r,
    GREATEST_FLOAT tol, int *out_eq) {
  int eq = 0;
  if (out_eq == NULL || exp_r == NULL || got_r == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  eq = greatest_math_float_near(exp_r->x, got_r->x, tol) &&
       greatest_math_float_near(exp_r->y, got_r->y, tol) &&
       greatest_math_float_near(exp_r->w, got_r->w, tol) &&
       greatest_math_float_near(exp_r->h, got_r->h, tol);
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected rect: (" GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ") +/- " GREATEST_FLOAT_FMT
                         "\n     Got rect: (" GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ")\n",
                         exp_r->x, exp_r->y, exp_r->w, exp_r->h, tol, got_r->x,
                         got_r->y, got_r->w, got_r->h) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_do_assert_span_eq(const char *exp_p, size_t exp_l, const char *got_p,
                           size_t got_l, int ignore_case, int *out_eq) {
  int eq = 1;
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if ((exp_p == NULL && exp_l > 0U) || (got_p == NULL && got_l > 0U)) {
    eq = 0;
  } else if (exp_l != got_l) {
    eq = 0;
  } else {
    for (i = 0U; i < exp_l; i++) {
      unsigned char a = (unsigned char)exp_p[i];
      unsigned char b = (unsigned char)got_p[i];
      if (ignore_case != 0) {
        a = greatest_math_ascii_lower(a);
        b = greatest_math_ascii_lower(b);
      }
      if (a != b) {
        eq = 0;
        break;
      }
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_print_escaped_span(exp_p, exp_l);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_print_escaped_span(got_p, got_l);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_strcase_eq(const char *exp_s,
                                                        const char *got_s,
                                                        int *out_eq) {
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_s == NULL || got_s == NULL) {
    if (exp_s == got_s) {
      *out_eq = 1;
      return GREATEST_ERR_SUCCESS;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",
                         exp_s != NULL ? exp_s : "(null)",
                         got_s != NULL ? got_s : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  return greatest_do_assert_span_eq(exp_s, strlen(exp_s), got_s, strlen(got_s),
                                    1, out_eq);
}

NO_DISCARD greatest_err_t
greatest_do_assert_str_rel(const char *haystack, const char *needle,
                           greatest_str_rel_mode_t mode, int *out_eq) {
  const char *mode_label = NULL;
  int eq = 0;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (mode == GREATEST_STR_REL_CONTAINS) {
    mode_label = "contain";
  } else if (mode == GREATEST_STR_REL_PREFIX) {
    mode_label = "start with";
  } else if (mode == GREATEST_STR_REL_SUFFIX) {
    mode_label = "end with";
  } else {
    return GREATEST_ERR_BOUNDS;
  }
  if (haystack != NULL && needle != NULL) {
    size_t h_len = strlen(haystack);
    size_t n_len = strlen(needle);
    if (mode == GREATEST_STR_REL_CONTAINS) {
      eq = ((strstr)(haystack, needle) != NULL);
    } else if (mode == GREATEST_STR_REL_PREFIX) {
      eq = (n_len <= h_len && memcmp(haystack, needle, n_len) == 0);
    } else {
      eq = (n_len <= h_len &&
            memcmp(&haystack[h_len - n_len], needle, n_len) == 0);
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected string to %s: \"%s\"\n"
                         "     Got: \"%s\"\n",
                         mode_label, needle != NULL ? needle : "(null)",
                         haystack != NULL ? haystack : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_str_contains(const char *haystack,
                                                          const char *needle,
                                                          int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_CONTAINS,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_str_prefix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_PREFIX,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_str_suffix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_SUFFIX,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_text_eq(const char *exp_s,
                                                     const char *got_s,
                                                     int *out_eq) {
  size_t idx = 0U;
  size_t line_start = 0U;
  unsigned long line_no = 1UL;
  unsigned long col_no = 1UL;
  unsigned long visual_col = 0UL;
  unsigned long sp = 0UL;
  char pad_spaces[36];
  size_t pad_len = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_s == NULL || got_s == NULL) {
    if (exp_s == got_s) {
      *out_eq = 1;
      return GREATEST_ERR_SUCCESS;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",
                         exp_s != NULL ? exp_s : "(null)",
                         got_s != NULL ? got_s : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  while (exp_s[idx] != '\0' && exp_s[idx] == got_s[idx]) {
    if (exp_s[idx] == '\n') {
      line_no++;
      col_no = 1UL;
      visual_col = 0UL;
      line_start = idx + 1U;
    } else if (exp_s[idx] == '\r' || exp_s[idx] == '\t') {
      col_no++;
      visual_col += 2UL;
    } else {
      col_no++;
      visual_col += 1UL;
    }
    idx++;
  }
  if (exp_s[idx] == '\0' && got_s[idx] == '\0') {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "\nText mismatch at Line " GREATEST_ULONG_FMT
                       ", Col " GREATEST_ULONG_FMT ":\n  - ",
                       line_no, col_no) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  rc = greatest_print_text_line(&exp_s[line_start]);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n  + ") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  rc = greatest_print_text_line(&got_s[line_start]);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (visual_col > 32UL) {
    visual_col = 32UL;
  }
  for (sp = 0UL; sp < visual_col; sp++) {
    pad_spaces[pad_len++] = ' ';
  }
  pad_spaces[pad_len] = '\0';
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n    %s^\n", pad_spaces) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_snapshot(const char *path,
                                               const void *data, size_t len,
                                               int is_text, int *out_match) {
  const unsigned char *bytes = (const unsigned char *)data;
  FILE *fp = NULL;
  unsigned char buf[64];
  size_t offset = 0U;
  size_t file_total = 0U;
  size_t mismatch_pos = 0U;
  int mismatch = 0;
  int has_byte_diff = 0;
  unsigned char exp_byte = 0U;
  unsigned char got_byte = 0U;
  if (path == NULL || out_match == NULL || (data == NULL && len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_match = 0;
  if ((greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS) != 0U) {
    GREATEST_FOPEN_WRITE(&fp, path);
    if (fp == NULL) {
      return GREATEST_ERR_IO;
    }
    while (offset < len) {
      size_t chunk = len - offset;
      if (chunk > sizeof(buf)) {
        chunk = sizeof(buf);
      }
      if (GREATEST_FWRITE(&bytes[offset], 1U, chunk, fp) != chunk) {
        GREATEST_FCLOSE(fp);
        return GREATEST_ERR_IO;
      }
      offset += chunk;
    }
    if (GREATEST_FCLOSE(fp) != 0) {
      return GREATEST_ERR_IO;
    }
    *out_match = 1;
    return GREATEST_ERR_SUCCESS;
  }
  GREATEST_FOPEN_READ(&fp, path);
  if (fp == NULL) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nSnapshot missing or unreadable: '%s' (pass -u to update)\n",
            path) < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_SNAPSHOT_MISMATCH;
  }
  for (;;) {
    size_t got_n = GREATEST_FREAD(buf, 1U, sizeof(buf), fp);
    if (got_n > 0U) {
      size_t j = 0U;
      for (j = 0U; j < got_n; j++) {
        if (file_total + j >= len) {
          mismatch = 1;
          mismatch_pos = len;
          break;
        }
        if (buf[j] != bytes[file_total + j]) {
          mismatch = 1;
          mismatch_pos = file_total + j;
          exp_byte = buf[j];
          got_byte = bytes[file_total + j];
          has_byte_diff = 1;
          break;
        }
      }
      file_total += got_n;
      if (mismatch) {
        break;
      }
    }
    if (got_n < sizeof(buf)) {
      if (GREATEST_FERROR(fp) != 0) {
        GREATEST_FCLOSE(fp);
        return GREATEST_ERR_IO;
      }
      break;
    }
  }
  if (GREATEST_FCLOSE(fp) != 0) {
    return GREATEST_ERR_IO;
  }
  if (!mismatch && file_total != len) {
    mismatch = 1;
    mismatch_pos = file_total;
  }
  if (mismatch) {
    const char *kind = is_text != 0 ? "text" : "binary";
    int pr_rc = 0;
    if (has_byte_diff) {
      pr_rc = GREATEST_FPRINTF_EXT(
          GREATEST_STDOUT,
          "\nSnapshot %s mismatch in '%s' at byte " GREATEST_SIZE_FMT
          " (file=0x%02x, got=0x%02x)\n",
          kind, path, (greatest_size_fmt_t)mismatch_pos, (unsigned int)exp_byte,
          (unsigned int)got_byte);
    } else {
      pr_rc = GREATEST_FPRINTF_EXT(
          GREATEST_STDOUT,
          "\nSnapshot %s length mismatch in '%s' at byte " GREATEST_SIZE_FMT
          "\n",
          kind, path, (greatest_size_fmt_t)mismatch_pos);
    }
    if (pr_rc < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_SNAPSHOT_MISMATCH;
  }
  *out_match = 1;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_pixels_near(
    const greatest_image_view_t *exp_img, const greatest_image_view_t *got_img,
    unsigned char max_channel_delta, unsigned long max_bad_pixels,
    int *out_eq) {
  static const char ramp[] = " .:-=+*#%@";
  unsigned char heat[128];
  unsigned long bad_pixels = 0UL;
  unsigned int max_delta_seen = 0U;
  unsigned int min_x = 0U;
  unsigned int min_y = 0U;
  unsigned int max_x = 0U;
  unsigned int max_y = 0U;
  unsigned int x = 0U;
  unsigned int y = 0U;
  unsigned int hx = 0U;
  unsigned int hy = 0U;
  if (out_eq == NULL || exp_img == NULL || got_img == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_img->width != got_img->width || exp_img->height != got_img->height) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nImage dimension mismatch: expected " GREATEST_UINT_FMT
            "x" GREATEST_UINT_FMT ", got " GREATEST_UINT_FMT
            "x" GREATEST_UINT_FMT "\n",
            exp_img->width, exp_img->height, got_img->width,
            got_img->height) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  if (exp_img->width == 0U || exp_img->height == 0U) {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (exp_img->rgba == NULL || got_img->rgba == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (exp_img->stride < exp_img->width * 4U ||
      got_img->stride < got_img->width * 4U) {
    return GREATEST_ERR_BOUNDS;
  }
  memset(heat, 0, sizeof(heat));
  min_x = exp_img->width;
  min_y = exp_img->height;
  for (y = 0U; y < exp_img->height; y++) {
    const unsigned char *exp_row = &exp_img->rgba[y * exp_img->stride];
    const unsigned char *got_row = &got_img->rgba[y * got_img->stride];
    hy = (y * 8U) / exp_img->height;
    for (x = 0U; x < exp_img->width; x++) {
      unsigned int px_max_d = 0U;
      unsigned int c = 0U;
      hx = (x * 16U) / exp_img->width;
      for (c = 0U; c < 4U; c++) {
        unsigned char ea = exp_row[x * 4U + c];
        unsigned char ga = got_row[x * 4U + c];
        unsigned int d =
            ea > ga ? (unsigned int)(ea - ga) : (unsigned int)(ga - ea);
        if (d > px_max_d) {
          px_max_d = d;
        }
      }
      if (px_max_d > (unsigned int)max_channel_delta) {
        unsigned int cell_idx = hy * 16U + hx;
        bad_pixels++;
        if (px_max_d > max_delta_seen) {
          max_delta_seen = px_max_d;
        }
        if (x < min_x) {
          min_x = x;
        }
        if (y < min_y) {
          min_y = y;
        }
        if (x > max_x) {
          max_x = x;
        }
        if (y > max_y) {
          max_y = y;
        }
        if ((unsigned char)px_max_d > heat[cell_idx]) {
          heat[cell_idx] = (unsigned char)px_max_d;
        }
      }
    }
  }
  if (bad_pixels <= max_bad_pixels) {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "\nRGBA pixel diff failed: " GREATEST_ULONG_FMT
                       " bad pixel(s) (allowed " GREATEST_ULONG_FMT
                       "), max_delta=" GREATEST_UINT_FMT
                       ", dirty_bbox=(" GREATEST_UINT_FMT "," GREATEST_UINT_FMT
                       ")..(" GREATEST_UINT_FMT "," GREATEST_UINT_FMT ")\n",
                       bad_pixels, max_bad_pixels, max_delta_seen, min_x, min_y,
                       max_x, max_y) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  for (hy = 0U; hy < 8U; hy++) {
    char row_str[19];
    row_str[0] = '|';
    for (hx = 0U; hx < 16U; hx++) {
      unsigned int v = (unsigned int)heat[hy * 16U + hx];
      unsigned int r_idx = (v == 0U) ? 0U : (1U + ((v * 8U) / 255U));
      row_str[1U + hx] = ramp[r_idx];
    }
    row_str[17] = '|';
    row_str[18] = '\0';
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", row_str) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_vclock_init(greatest_vclock_t *clk,
                                               unsigned long start_sec,
                                               unsigned long start_nsec) {
  if (clk == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (start_nsec >= 1000000000UL) {
    return GREATEST_ERR_BOUNDS;
  }
  clk->sec = start_sec;
  clk->nsec = start_nsec;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Internal helper adding (add_sec, rem_nsec) to a validated virtual
 * clock with overflow protection.
 * @param clk Virtual clock instance.
 * @param add_sec Whole seconds to add.
 * @param rem_nsec Sub-second nanoseconds to add (< 1000000000UL).
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL,
 * GREATEST_ERR_BAD_STATE if clk->nsec >= 1000000000UL, or GREATEST_ERR_BOUNDS
 * on second overflow.
 */
NO_DISCARD static greatest_err_t greatest_vclock_add(greatest_vclock_t *clk,
                                                     unsigned long add_sec,
                                                     unsigned long rem_nsec) {
  unsigned long total_nsec = 0UL;
  unsigned long sec_inc = add_sec;
  if (clk == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (clk->nsec >= 1000000000UL) {
    return GREATEST_ERR_BAD_STATE;
  }
  total_nsec = clk->nsec + rem_nsec;
  if (total_nsec >= 1000000000UL) {
    sec_inc += 1UL;
    total_nsec -= 1000000000UL;
  }
  if (clk->sec > ((~0UL) - sec_inc)) {
    return GREATEST_ERR_BOUNDS;
  }
  clk->sec += sec_inc;
  clk->nsec = total_nsec;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_vclock_advance_ms(greatest_vclock_t *clk,
                                                     unsigned long delta_ms) {
  return greatest_vclock_add(clk, delta_ms / 1000UL,
                             (delta_ms % 1000UL) * 1000000UL);
}

NO_DISCARD greatest_err_t greatest_vclock_advance_us(greatest_vclock_t *clk,
                                                     unsigned long delta_us) {
  return greatest_vclock_add(clk, delta_us / 1000000UL,
                             (delta_us % 1000000UL) * 1000UL);
}

NO_DISCARD greatest_err_t greatest_vclock_now_ms(const greatest_vclock_t *clk,
                                                 unsigned long *out_ms) {
  unsigned long sub_ms = 0UL;
  if (clk == NULL || out_ms == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (clk->nsec >= 1000000000UL) {
    return GREATEST_ERR_BAD_STATE;
  }
  sub_ms = clk->nsec / 1000000UL;
  if (clk->sec > (((~0UL) - sub_ms) / 1000UL)) {
    return GREATEST_ERR_BOUNDS;
  }
  *out_ms = (clk->sec * 1000UL) + sub_ms;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_vclock_cmp(const greatest_vclock_t *a,
                                              const greatest_vclock_t *b,
                                              int *out_cmp) {
  if (a == NULL || b == NULL || out_cmp == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (a->sec < b->sec) {
    *out_cmp = -1;
  } else if (a->sec > b->sec) {
    *out_cmp = 1;
  } else if (a->nsec < b->nsec) {
    *out_cmp = -1;
  } else if (a->nsec > b->nsec) {
    *out_cmp = 1;
  } else {
    *out_cmp = 0;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_init(greatest_mock_stream_t *st,
                                                    const void *rx_buf,
                                                    size_t rx_len, void *tx_buf,
                                                    size_t tx_cap) {
  if (st == NULL || (rx_buf == NULL && rx_len > 0U) ||
      (tx_buf == NULL && tx_cap > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  memset(st, 0, sizeof(*st));
  st->rx_buf = (const unsigned char *)rx_buf;
  st->rx_len = rx_len;
  st->tx_buf = (unsigned char *)tx_buf;
  st->tx_cap = tx_cap;
  st->fault_err = GREATEST_ERR_IO;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_set_chunking(
    greatest_mock_stream_t *st, size_t max_read_chunk, size_t max_write_chunk) {
  if (st == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  st->max_read_chunk = max_read_chunk;
  st->max_write_chunk = max_write_chunk;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_inject_fault(
    greatest_mock_stream_t *st, unsigned long fail_at_op,
    greatest_err_t err_code) {
  if (st == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (fail_at_op > 0UL && err_code == GREATEST_ERR_SUCCESS) {
    return GREATEST_ERR_BAD_STATE;
  }
  st->fault_at_op = fail_at_op;
  st->fault_err = err_code;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_read(greatest_mock_stream_t *st,
                                                    void *dst, size_t req_len,
                                                    size_t *out_read) {
  size_t avail = 0U;
  size_t n = 0U;
  if (st == NULL || out_read == NULL || (dst == NULL && req_len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_read = 0U;
  st->op_count++;
  if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {
    st->fault_at_op = 0UL;
    return st->fault_err;
  }
  avail = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;
  n = req_len < avail ? req_len : avail;
  if (st->max_read_chunk > 0U && n > st->max_read_chunk) {
    n = st->max_read_chunk;
  }
  if (n > 0U) {
    GREATEST_RAW_MEMCPY(dst, req_len, &st->rx_buf[st->rx_pos], n);
    st->rx_pos += n;
  }
  *out_read = n;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_write(greatest_mock_stream_t *st,
                                                     const void *src,
                                                     size_t req_len,
                                                     size_t *out_written) {
  size_t avail = 0U;
  size_t n = 0U;
  if (st == NULL || out_written == NULL || (src == NULL && req_len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_written = 0U;
  st->op_count++;
  if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {
    st->fault_at_op = 0UL;
    return st->fault_err;
  }
  if (req_len == 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (st->tx_pos >= st->tx_cap) {
    return GREATEST_ERR_BOUNDS;
  }
  avail = st->tx_cap - st->tx_pos;
  n = req_len < avail ? req_len : avail;
  if (st->max_write_chunk > 0U && n > st->max_write_chunk) {
    n = st->max_write_chunk;
  }
  GREATEST_RAW_MEMCPY(&st->tx_buf[st->tx_pos], avail, src, n);
  st->tx_pos += n;
  *out_written = n;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_remaining(
    const greatest_mock_stream_t *st, size_t *out_rem) {
  if (st == NULL || out_rem == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_rem = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_init(greatest_spy_t *spy) {
  if (spy == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  memset(spy, 0, sizeof(*spy));
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_clear(greatest_spy_t *spy) {
  return greatest_spy_init(spy);
}

NO_DISCARD greatest_err_t greatest_spy_record(greatest_spy_t *spy,
                                              const char *event_name) {
  if (spy == NULL || event_name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (spy->count >= (size_t)GREATEST_SPY_MAX_EVENTS) {
    spy->dropped++;
    return GREATEST_ERR_BOUNDS;
  }
  spy->events[spy->count] = event_name;
  spy->count++;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print recorded spy sequence in comma-separated format.
 * @param spy Validated spy instance.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_spy_print_actual(const greatest_spy_t *spy) {
  size_t i = 0U;
  for (i = 0U; i < spy->count; i++) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",
                         spy->events[i]) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,
                           "\" (count=" GREATEST_SIZE_FMT
                           ", dropped=" GREATEST_SIZE_FMT ")\n",
                           (greatest_size_fmt_t)spy->count,
                           (greatest_size_fmt_t)spy->dropped) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_check_seq(const greatest_spy_t *spy,
                                                 const char *const *expected,
                                                 size_t expected_count,
                                                 int *out_eq) {
  int eq = 1;
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (spy == NULL || out_eq == NULL ||
      (expected == NULL && expected_count > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (spy->dropped != 0U || spy->count != expected_count) {
    eq = 0;
  } else {
    for (i = 0U; i < expected_count; i++) {
      if (expected[i] == NULL || strcmp(spy->events[i], expected[i]) != 0) {
        eq = 0;
        break;
      }
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected spy seq: \"") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    for (i = 0U; i < expected_count; i++) {
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",
                           expected[i] != NULL ? expected[i] : "(null)") < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"\n     Got spy seq: \"") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_spy_print_actual(spy);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_check_csv(const greatest_spy_t *spy,
                                                 const char *expected_csv,
                                                 int *out_eq) {
  int eq = 1;
  size_t pos = 0U;
  size_t idx = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (spy == NULL || expected_csv == NULL || out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (spy->dropped != 0U) {
    eq = 0;
  } else if (expected_csv[0] == '\0') {
    eq = (spy->count == 0U);
  } else {
    for (;;) {
      size_t start = pos;
      size_t tok_len = 0U;
      while (expected_csv[pos] != '\0' && expected_csv[pos] != ',') {
        pos++;
      }
      tok_len = pos - start;
      if (idx >= spy->count || strlen(spy->events[idx]) != tok_len ||
          memcmp(spy->events[idx], &expected_csv[start], tok_len) != 0) {
        eq = 0;
        break;
      }
      idx++;
      if (expected_csv[pos] == '\0') {
        break;
      }
      pos++;
    }
    if (eq && idx != spy->count) {
      eq = 0;
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected spy CSV: \"%s\"\n     Got spy seq: \"",
                         expected_csv) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_spy_print_actual(spy);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

/** @brief Token escaping mode for structured streaming emitter. */
enum greatest_rpt_tok_mode {
  /** @brief Raw unescaped string token. */
  GREATEST_RPT_RAW = 0,
  /** @brief XML entity-escaped string (&amp;, &lt;, &gt;, &quot;, &apos;). */
  GREATEST_RPT_XML = 1,
  /** @brief RFC 8259 JSON / YAML 1.2 double-quoted string escape. */
  GREATEST_RPT_JSON = 2,
  /** @brief JetBrains TeamCity service message '|'-escaped string. */
  GREATEST_RPT_TC = 3,
  /** @brief GitHub Actions workflow command property-escaped string. */
  GREATEST_RPT_GH_PROP = 4,
  /** @brief GitHub Actions workflow command data-escaped string. */
  GREATEST_RPT_GH_DATA = 5
};

/**
 * @brief Resolve active structured report output FILE stream.
 * @return Active report_out stream, or GREATEST_STDOUT when unset.
 */
NO_DISCARD static FILE *greatest_math_report_stream(void) {
  return greatest_info.report_out != NULL ? greatest_info.report_out
                                          : GREATEST_STDOUT;
}

/**
 * @brief Format an unsigned int as base-10 ASCII into a stack buffer.
 * @param buf Destination character buffer (>= 16 bytes, non-NULL).
 * @param buf_sz Capacity of buf in bytes.
 * @param val Unsigned integer value to format.
 */
static void greatest_fmt_uint_buf(char *buf, size_t buf_sz, unsigned int val) {
  GREATEST_FMT_UINT_BUF(buf, buf_sz, val);
}

/**
 * @brief Check whether active output format wraps test cases inside a suite
 * block that must be opened and closed.
 * @param fmt Active greatest_output_fmt_t.
 * @return 1 if suite-scoped, 0 otherwise.
 */
NO_DISCARD static int
greatest_math_fmt_uses_suite_block(greatest_output_fmt_t fmt) {
  return (fmt == GREATEST_OUTPUT_JUNIT || fmt == GREATEST_OUTPUT_SONARQUBE ||
          fmt == GREATEST_OUTPUT_TEAMCITY || fmt == GREATEST_OUTPUT_GITHUB ||
          fmt == GREATEST_OUTPUT_GTEST_JSON)
             ? 1
             : 0;
}

/**
 * @brief Stream an XML-escaped string (&, <, >, ", ') in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_xml_str(FILE *out,
                                                              const char *str) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    const char *esc = NULL;
    char one[2];
    one[0] = '\0';
    one[1] = '\0';
    if (c == (unsigned char)'&') {
      esc = "&amp;";
    } else if (c == (unsigned char)'<') {
      esc = "&lt;";
    } else if (c == (unsigned char)'>') {
      esc = "&gt;";
    } else if (c == (unsigned char)'"') {
      esc = "&quot;";
    } else if (c == (unsigned char)'\'') {
      esc = "&apos;";
    } else if (c >= 0x20U && c <= 0x7eU) {
      one[0] = (char)c;
      esc = one;
    } else {
      one[0] = '?';
      esc = one;
    }
    if (GREATEST_FPRINTF(out, "%s", esc) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream an RFC-8259 JSON / YAML 1.2 double-quoted escaped string in
 * O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_json_str(FILE *out, const char *str) {
  static const char hex_digits[] = "0123456789abcdef";
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    char seq[7];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    seq[3] = '\0';
    seq[4] = '\0';
    seq[5] = '\0';
    seq[6] = '\0';
    if (c == (unsigned char)'"') {
      seq[0] = '\\';
      seq[1] = '"';
    } else if (c == (unsigned char)'\\') {
      seq[0] = '\\';
      seq[1] = '\\';
    } else if (c == (unsigned char)'\n') {
      seq[0] = '\\';
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (c == (unsigned char)'\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else if (c < 0x20U) {
      seq[0] = '\\';
      seq[1] = 'u';
      seq[2] = '0';
      seq[3] = '0';
      seq[4] = hex_digits[(c >> 4) & 0x0fU];
      seq[5] = hex_digits[c & 0x0fU];
    } else {
      seq[0] = (char)c;
    }
    if (GREATEST_FPRINTF(out, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream a JetBrains TeamCity '|'-escaped string in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_tc_str(FILE *out,
                                                             const char *str) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    char seq[3];
    seq[0] = '|';
    seq[1] = '\0';
    seq[2] = '\0';
    if (c == (unsigned char)'\'') {
      seq[1] = '\'';
    } else if (c == (unsigned char)'\n') {
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[1] = 'r';
    } else if (c == (unsigned char)'|') {
      seq[1] = '|';
    } else if (c == (unsigned char)'[') {
      seq[1] = '[';
    } else if (c == (unsigned char)']') {
      seq[1] = ']';
    } else if (c >= 0x20U && c <= 0x7eU) {
      seq[0] = (char)c;
    } else {
      seq[0] = '?';
    }
    if (GREATEST_FPRINTF(out, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream a GitHub Actions workflow-escaped string in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @param is_prop Non-zero to also escape ':' (%3A) and ',' (%2C) for
 * properties.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_gh_str(FILE *out, const char *str, int is_prop) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    const char *esc = NULL;
    char one[2];
    one[0] = '\0';
    one[1] = '\0';
    if (c == (unsigned char)'%') {
      esc = "%25";
    } else if (c == (unsigned char)'\r') {
      esc = "%0D";
    } else if (c == (unsigned char)'\n') {
      esc = "%0A";
    } else if (is_prop != 0 && c == (unsigned char)':') {
      esc = "%3A";
    } else if (is_prop != 0 && c == (unsigned char)',') {
      esc = "%2C";
    } else if (c >= 0x20U && c <= 0x7eU) {
      one[0] = (char)c;
      esc = one;
    } else {
      one[0] = '?';
      esc = one;
    }
    if (GREATEST_FPRINTF(out, "%s", esc) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream an array of tagged string tokens with mode-selected escaping.
 * @param out Destination FILE stream.
 * @param parts Array of null-terminated token strings.
 * @param modes Parallel array of enum greatest_rpt_tok_mode tags.
 * @param count Number of tokens to emit.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_parts(FILE *out, const char *const *parts,
                           const unsigned char *modes, size_t count) {
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  for (i = 0U; i < count; i++) {
    unsigned char m = modes[i];
    if (m == (unsigned char)GREATEST_RPT_RAW) {
      if (GREATEST_FPRINTF(out, "%s", parts[i]) < 0) {
        return GREATEST_ERR_FAILURE;
      }
    } else if (m == (unsigned char)GREATEST_RPT_XML) {
      rc = greatest_report_emit_xml_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_JSON) {
      rc = greatest_report_emit_json_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_TC) {
      rc = greatest_report_emit_tc_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_GH_PROP) {
      rc = greatest_report_emit_gh_str(out, parts[i], 1);
    } else {
      rc = greatest_report_emit_gh_str(out, parts[i], 0);
    }
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Emit top-level structured report preamble once per run.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_ensure_header(void) {
  static const char sarif_h1[] =
      "{\"version\":\"2.1.0\",\"runs\":[{\"tool\":{\"driver\":{\"name\":"
      "\"greatest\",\"version\":\"1.5.0\",";
  static const char sarif_h2[] =
      "\"rules\":[{\"id\":\"GREATEST_FAIL\",\"shortDescription\":{\"text\":"
      "\"Assertion "
      "failed\"}},{\"id\":\"GREATEST_SKIP\",\"shortDescription\":"
      "{\"text\":\"Test skipped\"}}]}},\"results\":[";
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = greatest_info.output_fmt;
  const char *hdr1 = NULL;
  const char *hdr2 = "";
  if (greatest_info.report_header_emitted != 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_TAP) {
    hdr1 = "TAP version 13\n";
  } else if (fmt == GREATEST_OUTPUT_TAP14) {
    hdr1 = "TAP version 14\n";
  } else if (fmt == GREATEST_OUTPUT_JUNIT) {
    hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<testsuites>\n";
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
           "<testExecutions version=\"1\">\n";
  } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    hdr1 = "Test Run By greatest\n";
  } else if (fmt == GREATEST_OUTPUT_JSON) {
    hdr1 = "{\"tests\":[";
  } else if (fmt == GREATEST_OUTPUT_CTRF) {
    hdr1 = "{\"reportFormat\":\"CTRF\",\"specVersion\":\"0.0.0\",\"results\":{"
           "\"tool\":{\"name\":\"greatest\",\"version\":\"1.5.0\"},\"tests\":"
           "[";
  } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    hdr1 = "{\"name\":\"AllTests\",\"testsuites\":[";
  } else if (fmt == GREATEST_OUTPUT_SARIF) {
    hdr1 = sarif_h1;
    hdr2 = sarif_h2;
  }
  if (hdr1 != NULL) {
    if (GREATEST_FPRINTF(out, "%s%s", hdr1, hdr2) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  greatest_info.report_header_emitted = 1U;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Emit TAP v13, TAP v14, JUnit, SonarQube, Subunit v1, or DejaGnu
 * per-test record.
 * @param out Destination FILE stream.
 * @param s_name Active suite name.
 * @param msg_s Active test message string.
 * @param file_s Active failure filename string.
 * @param test_num_str Formatted 1-based test index string.
 * @param line_str Formatted failure line string.
 * @param effective_res Test result (PASS, FAIL, or SKIP).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_text_or_xml_test(
    FILE *out, const char *s_name, const char *msg_s, const char *file_s,
    const char *test_num_str, const char *line_str, int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  greatest_output_fmt_t fmt = g->output_fmt;
  const char *parts[12];
  unsigned char modes[12];
  size_t n = 0U;
  int pr_rc = 0;
  if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      if (fmt == GREATEST_OUTPUT_TAP14) {
        parts[n] = "not ok ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = test_num_str;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = " - ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = g->name_buf;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = "\n  ---\n  message: \"";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = msg_s;
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;
        parts[n] = "\"\n  severity: fail\n  at:\n    file: \"";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = file_s;
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;
        parts[n] = "\"\n    line: ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = line_str;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = "\n  ...\n";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        return greatest_report_emit_parts(out, parts, modes, n);
      }
      pr_rc =
          GREATEST_FPRINTF(out, "not ok %s - %s # FAIL %s (%s:%s)\n",
                           test_num_str, g->name_buf, msg_s, file_s, line_str);
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      pr_rc = GREATEST_FPRINTF(out, "ok %s - %s # SKIP %s\n", test_num_str,
                               g->name_buf, msg_s);
    } else {
      pr_rc = GREATEST_FPRINTF(out, "ok %s - %s\n", test_num_str, g->name_buf);
    }
    return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_JUNIT || fmt == GREATEST_OUTPUT_SONARQUBE) {
    int is_sonar = (fmt == GREATEST_OUTPUT_SONARQUBE);
    if (is_sonar) {
      parts[n] = "    <testCase name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\" duration=\"0";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "    <testcase classname=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\" name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
    }
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "\"><failure message=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] =
          is_sonar ? "</failure></testCase>\n" : "</failure></testcase>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "\"><skipped message=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = is_sonar ? "\"/></testCase>\n" : "\"/></testcase>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "\"/>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_SUBUNIT) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      pr_rc = GREATEST_FPRINTF(
          out, "test: %s.%s\nfailure: %s.%s [\n%s:%s: %s\n]\n", s_name,
          g->name_buf, s_name, g->name_buf, file_s, line_str, msg_s);
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      pr_rc = GREATEST_FPRINTF(out, "test: %s.%s\nskip: %s.%s [\n%s\n]\n",
                               s_name, g->name_buf, s_name, g->name_buf, msg_s);
    } else {
      pr_rc = GREATEST_FPRINTF(out, "test: %s.%s\nsuccess: %s.%s\n", s_name,
                               g->name_buf, s_name, g->name_buf);
    }
    return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
  }
  /* GREATEST_OUTPUT_DEJAGNU */
  if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
    pr_rc = GREATEST_FPRINTF(out, "FAIL: %s/%s (%s at %s:%s)\n", s_name,
                             g->name_buf, msg_s, file_s, line_str);
  } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
    pr_rc = GREATEST_FPRINTF(out, "UNSUPPORTED: %s/%s (%s)\n", s_name,
                             g->name_buf, msg_s);
  } else {
    pr_rc = GREATEST_FPRINTF(out, "PASS: %s/%s\n", s_name, g->name_buf);
  }
  return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
}

/** @brief Backing storage for the default root runner context during swaps. */
static greatest_run_info greatest_root_context_slot;
/** @brief Currently bound external runner context pointer (NULL = root). */
static greatest_run_info *greatest_active_context_slot = NULL;
/** @brief Global runner spinlock word (0 = unlocked, 1 = locked). */
static volatile long greatest_runner_lock = 0L;

/**
 * @brief Emit TeamCity, GitHub Actions, flat JSON, CTRF, GoogleTest JSON, or
 * SARIF v2.1.0 per-test record.
 * @param out Destination FILE stream.
 * @param s_name Active suite name.
 * @param msg_s Active test message string.
 * @param file_s Active failure filename string.
 * @param line_str Formatted failure line string.
 * @param sarif_line_str Formatted >=1 line string for SARIF region.startLine.
 * @param effective_res Test result (PASS, FAIL, or SKIP).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_json_or_ci_test(
    FILE *out, const char *s_name, const char *msg_s, const char *file_s,
    const char *line_str, const char *sarif_line_str, int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  greatest_output_fmt_t fmt = g->output_fmt;
  const char *parts[16];
  unsigned char modes[16];
  size_t n = 0U;
  const char *comma = g->json_emitted_tests > 0U ? "," : "";
  if (fmt == GREATEST_OUTPUT_TEAMCITY) {
    parts[n] = "##teamcity[testStarted name='";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_TC;
    parts[n] = "']\n";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "##teamcity[testFailed name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' message='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' details='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "##teamcity[testIgnored name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' message='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    parts[n] = "##teamcity[testFinished name='";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_TC;
    parts[n] = "']\n";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_GITHUB) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "::error file=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = ",line=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = ",title=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = "::";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "::notice title=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = " (SKIP)::";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "PASS ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_SARIF) {
    if (effective_res == (int)GREATEST_TEST_RES_PASS) {
      return GREATEST_ERR_SUCCESS;
    }
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] =
          "{\"ruleId\":\"GREATEST_FAIL\",\"level\":\"error\",\"message\":{"
          "\"text\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "/";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ": ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"},\"locations\":[{\"physicalLocation\":{"
                 "\"artifactLocation\":{\"uri\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"},\"region\":{\"startLine\":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = sarif_line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "}}}]}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] =
          "{\"ruleId\":\"GREATEST_SKIP\",\"level\":\"note\",\"message\":{"
          "\"text\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "/";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ": ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"}}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = "{\"name\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    parts[n] = "\",\"classname\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = s_name;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"
                 "\"0s\",\"failures\":[{\"failure\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "\\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"type\":\"\"}]}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"SUPPRESSED\",\"time\":"
                 "\"0s\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"
                 "\"0s\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  /* GREATEST_OUTPUT_JSON or GREATEST_OUTPUT_CTRF */
  {
    int is_ctrf = (fmt == GREATEST_OUTPUT_CTRF);
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = "{\"suite\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = s_name;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    parts[n] = "\",\"name\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = is_ctrf ? "\",\"status\":\"failed\",\"duration\":0,"
                           "\"message\":\""
                         : "\",\"status\":\"FAIL\",\"message\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = is_ctrf ? "\",\"filePath\":\"" : "\",\"file\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"line\":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = is_ctrf ? "\",\"status\":\"skipped\",\"duration\":0,"
                           "\"message\":\""
                         : "\",\"status\":\"SKIP\",\"message\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = is_ctrf ? "\",\"status\":\"passed\",\"duration\":0}"
                         : "\",\"status\":\"PASS\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
}

NO_DISCARD static greatest_err_t
greatest_report_on_suite_pre(const char *suite_name) {
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = greatest_info.output_fmt;
  const char *parts[4];
  unsigned char modes[4];
  size_t n = 0U;
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  greatest_info.current_suite_name = suite_name;
  if (fmt == GREATEST_OUTPUT_TAP) {
    return GREATEST_FPRINTF(out, "# Suite %s\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_TAP14) {
    return GREATEST_FPRINTF(out, "# Subtest: %s\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    return GREATEST_FPRINTF(out, "Running %s ...\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (greatest_math_fmt_uses_suite_block(fmt)) {
    if (fmt == GREATEST_OUTPUT_JUNIT) {
      parts[n] = "  <testsuite name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
      parts[n] = "  <file path=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {
      parts[n] = "##teamcity[testSuiteStarted name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_GITHUB) {
      parts[n] = "::group::Suite ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      /* GREATEST_OUTPUT_GTEST_JSON */
      parts[n] = greatest_info.report_suite_count > 0U ? ",{\"name\":\""
                                                       : "{\"name\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"testsuite\":[";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      greatest_info.json_emitted_tests = 0U;
      greatest_info.report_suite_count++;
    }
    rc = greatest_report_emit_parts(out, parts, modes, n);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    greatest_info.report_suite_open = 1U;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD static greatest_err_t
greatest_report_on_test_result(int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  const char *s_name =
      g->current_suite_name != NULL ? g->current_suite_name : "default";
  const char *msg_s = g->msg != NULL ? g->msg : "";
  const char *file_s = g->fail_file != NULL ? g->fail_file : "?";
  unsigned int test_num = g->tests_run + g->suite.tests_run + 1U;
  unsigned int sarif_line = g->fail_line > 0U ? g->fail_line : 1U;
  char test_num_str[24];
  char line_str[24];
  char sarif_line_str[24];
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (greatest_math_fmt_uses_suite_block(g->output_fmt) &&
      g->report_suite_open == 0U) {
    rc = greatest_report_on_suite_pre(s_name);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
    g->suite.failed++;
  } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
    g->suite.skipped++;
  } else {
    g->suite.passed++;
  }
  greatest_fmt_uint_buf(test_num_str, sizeof(test_num_str), test_num);
  greatest_fmt_uint_buf(line_str, sizeof(line_str), g->fail_line);
  greatest_fmt_uint_buf(sarif_line_str, sizeof(sarif_line_str), sarif_line);
  if ((int)g->output_fmt <= (int)GREATEST_OUTPUT_DEJAGNU) {
    return greatest_report_emit_text_or_xml_test(
        out, s_name, msg_s, file_s, test_num_str, line_str, effective_res);
  }
  return greatest_report_emit_json_or_ci_test(
      out, s_name, msg_s, file_s, line_str, sarif_line_str, effective_res);
}

NO_DISCARD static greatest_err_t greatest_report_on_suite_post(void) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = g->output_fmt;
  if (g->report_suite_open == 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_JUNIT) {
    if (GREATEST_FPRINTF(out, "  </testsuite>\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    if (GREATEST_FPRINTF(out, "  </file>\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_GITHUB) {
    if (GREATEST_FPRINTF(out, "::endgroup::\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {
    const char *parts[3];
    unsigned char modes[3];
    parts[0] = "##teamcity[testSuiteFinished name='";
    modes[0] = (unsigned char)GREATEST_RPT_RAW;
    parts[1] = g->current_suite_name;
    modes[1] = (unsigned char)GREATEST_RPT_TC;
    parts[2] = "']\n";
    modes[2] = (unsigned char)GREATEST_RPT_RAW;
    if (greatest_report_emit_parts(out, parts, modes, 3U) !=
        GREATEST_ERR_SUCCESS) {
      return GREATEST_ERR_FAILURE;
    }
  } else {
    /* GREATEST_OUTPUT_GTEST_JSON */
    unsigned int suite_total =
        g->suite.passed + g->suite.failed + g->suite.skipped;
    if (GREATEST_FPRINTF(
            out,
            "],\"tests\":" GREATEST_UINT_FMT ",\"failures\":" GREATEST_UINT_FMT
            ",\"disabled\":" GREATEST_UINT_FMT ",\"errors\":0,\"time\":\"0s\"}",
            suite_total, g->suite.failed, g->suite.skipped) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    g->json_emitted_tests = 0U;
  }
  g->report_suite_open = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD static greatest_err_t greatest_report_on_finish(void) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = g->output_fmt;
  int pr_rc = 0;
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {
    pr_rc = GREATEST_FPRINTF(out, "1.." GREATEST_UINT_FMT "\n", g->tests_run);
  } else if (fmt == GREATEST_OUTPUT_JUNIT) {
    pr_rc = GREATEST_FPRINTF(out, "</testsuites>\n");
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    pr_rc = GREATEST_FPRINTF(out, "</testExecutions>\n");
  } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    pr_rc =
        GREATEST_FPRINTF(out,
                         "\n\t\t=== greatest Summary ===\n\n"
                         "# of expected passes\t\t" GREATEST_UINT_FMT "\n"
                         "# of unexpected failures\t" GREATEST_UINT_FMT "\n"
                         "# of unsupported tests\t\t" GREATEST_UINT_FMT "\n",
                         g->passed, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_GITHUB) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "::notice title=greatest summary::total=" GREATEST_UINT_FMT
        ", passed=" GREATEST_UINT_FMT ", failed=" GREATEST_UINT_FMT
        ", skipped=" GREATEST_UINT_FMT ", assertions=" GREATEST_UINT_FMT "\n",
        g->tests_run, g->passed, g->failed, g->skipped, g->assertions);
  } else if (fmt == GREATEST_OUTPUT_JSON) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"total\":" GREATEST_UINT_FMT ",\"passed\":" GREATEST_UINT_FMT
        ",\"failed\":" GREATEST_UINT_FMT ",\"skipped\":" GREATEST_UINT_FMT
        ",\"assertions\":" GREATEST_UINT_FMT "}\n",
        g->tests_run, g->passed, g->failed, g->skipped, g->assertions);
  } else if (fmt == GREATEST_OUTPUT_CTRF) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"summary\":{\"tests\":" GREATEST_UINT_FMT
        ",\"passed\":" GREATEST_UINT_FMT ",\"failed\":" GREATEST_UINT_FMT
        ",\"skipped\":" GREATEST_UINT_FMT
        ",\"pending\":0,\"other\":0,\"start\":0,\"stop\":0}}}\n",
        g->tests_run, g->passed, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"tests\":" GREATEST_UINT_FMT ",\"failures\":" GREATEST_UINT_FMT
        ",\"disabled\":" GREATEST_UINT_FMT ",\"errors\":0,\"time\":\"0s\"}\n",
        g->tests_run, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_SARIF) {
    pr_rc = GREATEST_FPRINTF(out, "]}]}\n");
  }
  if (pr_rc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  if (GREATEST_FFLUSH(out) != 0) {
    return GREATEST_ERR_FAILURE;
  }
  if (g->owns_report_out != 0U) {
    FILE *to_close = g->report_out;
    g->report_out = NULL;
    g->owns_report_out = 0U;
    if (GREATEST_FCLOSE(to_close) != 0) {
      return GREATEST_ERR_IO;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_set_output_format(greatest_output_fmt_t fmt) {
  if ((int)fmt < (int)GREATEST_OUTPUT_CLASSIC ||
      (int)fmt > (int)GREATEST_OUTPUT_SARIF) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.output_fmt = fmt;
  greatest_info.report_header_emitted = 0U;
  greatest_info.report_suite_open = 0U;
  greatest_info.json_emitted_tests = 0U;
  greatest_info.report_suite_count = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_report_stream(FILE *fp) {
  if (greatest_info.owns_report_out != 0U) {
    FILE *to_close = greatest_info.report_out;
    greatest_info.report_out = NULL;
    greatest_info.owns_report_out = 0U;
    if (GREATEST_FCLOSE(to_close) != 0) {
      return GREATEST_ERR_IO;
    }
  }
  greatest_info.report_out = fp;
  greatest_info.owns_report_out = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_open_report_file(const char *path,
                                                    greatest_output_fmt_t fmt) {
  FILE *fp = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (path == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  rc = greatest_set_output_format(fmt);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_set_report_stream(NULL);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  GREATEST_FOPEN_WRITE(&fp, path);
  if (fp == NULL) {
    return GREATEST_ERR_IO;
  }
  greatest_info.report_out = fp;
  greatest_info.owns_report_out = 1U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_close_report_file(void) {
  return greatest_set_report_stream(NULL);
}

NO_DISCARD greatest_err_t greatest_set_color(int enable) {
  if (enable != 0) {
    greatest_info.flags = (unsigned char)(greatest_info.flags |
                                          (unsigned char)GREATEST_FLAG_COLOR);
  } else {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags &
                        (unsigned char)(~GREATEST_FLAG_COLOR));
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_ctest_dart(int enable) {
  if (enable != 0) {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags |
                        (unsigned char)GREATEST_FLAG_CTEST_DART);
  } else {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags &
                        (unsigned char)(~GREATEST_FLAG_CTEST_DART));
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_int(const char *name,
                                                 greatest_i64_t value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[3];
  unsigned char modes[3];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"numeric/integer\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  rc = greatest_report_emit_parts(out, parts, modes, 3U);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF_EXT(out, GREATEST_INT64_FMT "</DartMeasurement>\n",
                           value) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_float(const char *name,
                                                   GREATEST_FLOAT value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[3];
  unsigned char modes[3];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"numeric/double\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  rc = greatest_report_emit_parts(out, parts, modes, 3U);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF(out, GREATEST_FLOAT_FMT "</DartMeasurement>\n", value) <
      0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_text(const char *name,
                                                  const char *value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[5];
  unsigned char modes[5];
  if (name == NULL || value == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"text/string\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  parts[3] = value;
  modes[3] = (unsigned char)GREATEST_RPT_XML;
  parts[4] = "</DartMeasurement>\n";
  modes[4] = (unsigned char)GREATEST_RPT_RAW;
  return greatest_report_emit_parts(out, parts, modes, 5U);
}

NO_DISCARD static greatest_err_t greatest_report_emit_ctest_summary(void) {
  greatest_err_t rc = greatest_emit_dart_int(
      "Assertions", (greatest_i64_t)greatest_info.assertions);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_emit_dart_int("OomTotalAllocs",
                              (greatest_i64_t)greatest_info.oom.total_allocs);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  return greatest_emit_dart_int("OomPeakLiveBytes",
                                (greatest_i64_t)greatest_info.oom.peak_bytes);
}

NO_DISCARD greatest_err_t greatest_set_seed(unsigned long seed) {
  greatest_info.cli_seed = seed;
  greatest_info.has_cli_seed = 1U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_get_seed(unsigned long *out_seed) {
  if (out_seed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_seed = greatest_info.has_cli_seed != 0U ? greatest_info.cli_seed : 0UL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_repeat(unsigned int count) {
  if (count == 0U) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.repeat_count = count;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_get_repeat(unsigned int *out_count) {
  if (out_count == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_count = greatest_info.repeat_count;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_wall_time_ms(unsigned long *out_ms) {
  if (out_ms == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ms = 0UL;
  GREATEST_RAW_WALL_MS(out_ms);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_swap_run_info(greatest_run_info *next_info,
                                                 greatest_run_info **out_prev) {
  greatest_run_info *prev = NULL;
  if (next_info == NULL || out_prev == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  prev = greatest_active_context_slot != NULL ? greatest_active_context_slot
                                              : &greatest_root_context_slot;
  if (prev != &greatest_info) {
    GREATEST_RAW_MEMCPY(prev, sizeof(*prev), &greatest_info,
                        sizeof(greatest_info));
  }
  if (next_info != &greatest_info) {
    GREATEST_RAW_MEMCPY(&greatest_info, sizeof(greatest_info), next_info,
                        sizeof(*next_info));
  }
  greatest_active_context_slot = next_info;
  *out_prev = prev;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_lock_acquire(void) {
  unsigned long spins = 0UL;
  for (spins = 0UL; spins < (unsigned long)GREATEST_LOCK_MAX_SPINS; spins++) {
    long prev = 1L;
    GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 1L, prev);
    if (prev == 0L) {
      return GREATEST_ERR_SUCCESS;
    }
  }
  return GREATEST_ERR_BAD_STATE;
}

NO_DISCARD greatest_err_t greatest_lock_release(void) {
  long prev = 0L;
  GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 0L, prev);
  if (prev == 0L) {
    return GREATEST_ERR_BAD_STATE;
  }
  return GREATEST_ERR_SUCCESS;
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

/** @brief Internal implementation chunk 1 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_1_()                                                \
  NO_DISCARD static greatest_err_t greatest_report_on_suite_pre(               \
      const char *suite_name);                                                 \
  NO_DISCARD static greatest_err_t greatest_report_on_test_result(             \
      int effective_res);                                                      \
  NO_DISCARD static greatest_err_t greatest_report_on_suite_post(void);        \
  NO_DISCARD static greatest_err_t greatest_report_on_finish(void);            \
  NO_DISCARD static greatest_err_t greatest_report_emit_ctest_summary(void);   \
  NO_DISCARD static greatest_err_t greatest_string_equal_cb(                   \
      const void *expd, const void *got, void *udata, int *out_equal) {        \
    size_t *size = (size_t *)udata;                                            \
    if (out_equal == NULL) {                                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (expd == NULL || got == NULL) {                                         \
      *out_equal = (expd == got);                                              \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (size != NULL) {                                                        \
      *out_equal =                                                             \
          (0 == strncmp((const char *)expd, (const char *)got, *size));        \
    } else {                                                                   \
      *out_equal = (0 == strcmp((const char *)expd, (const char *)got));       \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_string_printf_cb(const void *t,    \
                                                             void *udata) {    \
    size_t *size = (size_t *)udata;                                            \
    int rc = 0;                                                                \
    if (t == NULL) {                                                           \
      rc = GREATEST_FPRINTF(GREATEST_STDOUT, "(null)");                        \
    } else if (size != NULL) {                                                 \
      rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%.*s", (int)(*size),             \
                            (const char *)t);                                  \
    } else {                                                                   \
      rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s", (const char *)t);           \
    }                                                                          \
    if (rc < 0) {                                                              \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_memory_equal_cb(                   \
      const void *expd, const void *got, void *udata, int *out_equal) {        \
    greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;           \
    if (out_equal == NULL || env == NULL) {                                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (env->size == 0U) {                                                     \
      *out_equal = 1;                                                          \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (expd == NULL || got == NULL) {                                         \
      *out_equal = (expd == got);                                              \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    *out_equal = (0 == memcmp(expd, got, env->size));                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_memory_printf_cb(const void *t,    \
                                                             void *udata) {    \
    greatest_memory_cmp_env *env = (greatest_memory_cmp_env *)udata;           \
    const unsigned char *buf = (const unsigned char *)t;                       \
    unsigned char diff_mark = ' ';                                             \
    FILE *out = GREATEST_STDOUT;                                               \
    size_t i = 0;                                                              \
    size_t line_i = 0;                                                         \
    size_t line_len = 0;                                                       \
    if (env == NULL || buf == NULL || env->exp == NULL || env->got == NULL) {  \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    for (i = 0; i < env->size; i += line_len) {                                \
      diff_mark = ' ';                                                         \
      line_len = env->size - i;                                                \
      if (line_len > 16U) {                                                    \
        line_len = 16U;                                                        \
      }                                                                        \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        if (env->exp[line_i] != env->got[line_i]) {                            \
          diff_mark = 'X';                                                     \
        }                                                                      \
      }                                                                        \
      if (GREATEST_FPRINTF(out, "\n%04x %c ", (unsigned int)i, diff_mark) <    \
          0) {                                                                 \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        int m = env->exp[line_i] == env->got[line_i];                          \
        if (GREATEST_FPRINTF(out, "%02x%c", buf[line_i], m ? ' ' : '<') < 0) { \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
      for (line_i = 0; line_i < 16U - line_len; line_i++) {                    \
        if (GREATEST_FPRINTF(out, "   ") < 0) {                                \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
      if (GREATEST_FPRINTF(out, " ") < 0) {                                    \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      for (line_i = i; line_i < i + line_len; line_i++) {                      \
        unsigned char c = buf[line_i];                                         \
        if (GREATEST_FPRINTF(out, "%c",                                        \
                             (c >= 0x20U && c <= 0x7eU) ? (int)c : '.') < 0) { \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    if (GREATEST_FPRINTF(out, "\n") < 0) {                                     \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 2 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_2_()                                                \
  NO_DISCARD greatest_err_t greatest_memcpy(void *dest, size_t dest_sz,        \
                                            const void *src, size_t count) {   \
    if (dest == NULL || src == NULL) {                                         \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (count > dest_sz) {                                                     \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    if (count > 0U) {                                                          \
      GREATEST_RAW_MEMCPY(dest, dest_sz, src, count);                          \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_test_res greatest_record_fail(                           \
      const char *file, unsigned int line, const char *msg) {                  \
    greatest_info.fail_file = file;                                            \
    greatest_info.fail_line = line;                                            \
    greatest_info.msg = msg;                                                   \
    if (GREATEST_ABORT_ON_FAIL()) {                                            \
      GREATEST_ABORT();                                                        \
    }                                                                          \
    return GREATEST_TEST_RES_FAIL;                                             \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_ignore_test_fn(int tag, ...) {            \
    if (tag != 0) {                                                            \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_name_match(                               \
      const char *name, const char *filter, int res_if_none, int *out_match) { \
    size_t offset = 0;                                                         \
    size_t filter_len = 0;                                                     \
    if (out_match == NULL) {                                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_match = 0;                                                            \
    if (name == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    filter_len = filter != NULL ? strlen(filter) : 0U;                         \
    if (filter_len == 0U) {                                                    \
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
  NO_DISCARD greatest_err_t greatest_buffer_test_name(const char *name) {      \
    struct greatest_run_info *g = &greatest_info;                              \
    size_t len = 0;                                                            \
    size_t size = sizeof(g->name_buf);                                         \
    size_t suffix_len = 0;                                                     \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    memset(g->name_buf, 0x00, size);                                           \
    len = name != NULL ? strlen(name) : 0U;                                    \
    if (len >= size) {                                                         \
      len = size - 1U;                                                         \
    }                                                                          \
    rc = greatest_memcpy(g->name_buf, size, name, len);                        \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (g->name_suffix != NULL && (len + 1U < size)) {                         \
      g->name_buf[len] = '_';                                                  \
      suffix_len = strlen(g->name_suffix);                                     \
      if (len + 1U + suffix_len >= size) {                                     \
        suffix_len = size - (len + 1U) - 1U;                                   \
      }                                                                        \
      return greatest_memcpy(&g->name_buf[len + 1U], size - (len + 1U),        \
                             g->name_suffix, suffix_len);                      \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_test_pre(const char *name,                \
                                              int *out_should_run) {           \
    struct greatest_run_info *g = &greatest_info;                              \
    int match_filter = 0;                                                      \
    int match_exclude = 0;                                                     \
    int match = 0;                                                             \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_should_run == NULL) {                                              \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_should_run = 0;                                                       \
    rc = greatest_buffer_test_name(name);                                      \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    rc = greatest_name_match(g->name_buf, g->test_filter, 1, &match_filter);   \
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
        if ((g->flags & GREATEST_FLAG_GTEST_LIST) != 0U &&                     \
            g->current_suite_name == NULL) {                                   \
          if (GREATEST_FPRINTF(GREATEST_STDOUT, "default.\n") < 0) {           \
            return GREATEST_ERR_FAILURE;                                       \
          }                                                                    \
          g->current_suite_name = "default";                                   \
        }                                                                      \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", g->name_buf) < 0) {    \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
      goto clear;                                                              \
    }                                                                          \
    if (match && (!GREATEST_FIRST_FAIL() || g->suite.failed == 0U)) {          \
      struct greatest_prng *p = &g->prng[1];                                   \
      if (p->random_order) {                                                   \
        p->count++;                                                            \
        if (!p->initialized || ((p->count - 1UL) != p->state)) {               \
          goto clear;                                                          \
        }                                                                      \
      }                                                                        \
      if (g->running_test) {                                                   \
        if (GREATEST_FPRINTF(GREATEST_STDERR,                                  \
                             "Error: Test run inside another test.\n") < 0) {  \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
      GREATEST_SET_TIME(g->suite.pre_test);                                    \
      g->current_test_failures = 0U;                                           \
      g->defer_count = 0U;                                                     \
      g->trace_depth = 0U;                                                     \
      g->trace_overflow = 0U;                                                  \
      if (g->setup != NULL) {                                                  \
        rc = g->setup(g->setup_udata);                                         \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
      }                                                                        \
      p->count_run++;                                                          \
      g->running_test = 1;                                                     \
      *out_should_run = 1;                                                     \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
  clear:                                                                       \
    g->name_suffix = NULL;                                                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 3 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_3_()                                                \
  NO_DISCARD greatest_err_t greatest_do_pass(void) {                           \
    struct greatest_run_info *g = &greatest_info;                              \
    int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;                        \
    int fmt_rc = 0;                                                            \
    if (GREATEST_IS_VERBOSE()) {                                               \
      fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s %s: %s",                  \
                                color ? "\x1b[32mPASS\x1b[0m" : "PASS",        \
                                g->name_buf, g->msg != NULL ? g->msg : "");    \
    } else {                                                                   \
      fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s",                         \
                                color ? "\x1b[32m.\x1b[0m" : ".");             \
    }                                                                          \
    if (fmt_rc < 0) {                                                          \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    g->suite.passed++;                                                         \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_fail(void) {                           \
    struct greatest_run_info *g = &greatest_info;                              \
    int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;                        \
    const char *fail_kw = color ? "\x1b[31mFAIL\x1b[0m" : "FAIL";              \
    if (GREATEST_IS_VERBOSE()) {                                               \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT, "%s %s: %s (" GREATEST_FILE_LINE_FMT ")",       \
              fail_kw, g->name_buf, g->msg != NULL ? g->msg : "",              \
              g->fail_file != NULL ? g->fail_file : "?", g->fail_line) < 0) {  \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else {                                                                   \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s",                              \
                           color ? "\x1b[31mF\x1b[0m" : "F") < 0) {            \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      g->col++;                                                                \
      if (g->col != 0U) {                                                      \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                     \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        g->col = 0U;                                                           \
      }                                                                        \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT, "%s %s: %s (" GREATEST_FILE_LINE_FMT ")\n",     \
              fail_kw, g->name_buf, g->msg != NULL ? g->msg : "",              \
              g->fail_file != NULL ? g->fail_file : "?", g->fail_line) < 0) {  \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    if (g->prng[0].random_order != 0U || g->prng[1].random_order != 0U) {      \
      unsigned long active_seed =                                              \
          g->prng[1].random_order != 0U ? g->prng[1].seed : g->prng[0].seed;   \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           " [seed: " GREATEST_ULONG_FMT "]%s", active_seed,   \
                           GREATEST_IS_VERBOSE() ? "" : "\n") < 0) {           \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    if (g->trace_depth > 0U) {                                                 \
      greatest_err_t tr_rc = greatest_trace_print();                           \
      if (tr_rc != GREATEST_ERR_SUCCESS) {                                     \
        return tr_rc;                                                          \
      }                                                                        \
    }                                                                          \
    g->suite.failed++;                                                         \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_skip(void) {                           \
    struct greatest_run_info *g = &greatest_info;                              \
    int color = (g->flags & GREATEST_FLAG_COLOR) != 0U;                        \
    int fmt_rc = 0;                                                            \
    if (GREATEST_IS_VERBOSE()) {                                               \
      fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s %s: %s",                  \
                                color ? "\x1b[33mSKIP\x1b[0m" : "SKIP",        \
                                g->name_buf, g->msg != NULL ? g->msg : "");    \
    } else {                                                                   \
      fmt_rc = GREATEST_FPRINTF(GREATEST_STDOUT, "%s",                         \
                                color ? "\x1b[33ms\x1b[0m" : "s");             \
    }                                                                          \
    if (fmt_rc < 0) {                                                          \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    g->suite.skipped++;                                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_test_post(int res) {                      \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    greatest_err_t defer_rc = GREATEST_ERR_SUCCESS;                            \
    greatest_err_t td_rc = GREATEST_ERR_SUCCESS;                               \
    int effective_res = res;                                                   \
    GREATEST_SET_TIME(greatest_info.suite.post_test);                          \
    defer_rc = greatest_defer_drain();                                         \
    if (greatest_info.teardown != NULL) {                                      \
      void *udata = greatest_info.teardown_udata;                              \
      td_rc = greatest_info.teardown(udata);                                   \
    }                                                                          \
    if (greatest_info.current_test_failures > 0U) {                            \
      effective_res = (int)GREATEST_TEST_RES_FAIL;                             \
      greatest_info.current_test_failures = 0U;                                \
    }                                                                          \
    greatest_info.running_test = 0;                                            \
    if (defer_rc != GREATEST_ERR_SUCCESS) {                                    \
      greatest_info.trace_depth = 0U;                                          \
      greatest_info.trace_overflow = 0U;                                       \
      return defer_rc;                                                         \
    }                                                                          \
    if (td_rc != GREATEST_ERR_SUCCESS) {                                       \
      greatest_info.trace_depth = 0U;                                          \
      greatest_info.trace_overflow = 0U;                                       \
      return td_rc;                                                            \
    }                                                                          \
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {                 \
      rc = greatest_report_on_test_result(effective_res);                      \
      greatest_info.trace_depth = 0U;                                          \
      greatest_info.trace_overflow = 0U;                                       \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
      greatest_info.name_suffix = NULL;                                        \
      greatest_info.suite.tests_run++;                                         \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (effective_res <= GREATEST_TEST_RES_FAIL) {                             \
      rc = greatest_do_fail();                                                 \
    } else if (effective_res >= GREATEST_TEST_RES_SKIP) {                      \
      rc = greatest_do_skip();                                                 \
    } else {                                                                   \
      rc = greatest_do_pass();                                                 \
    }                                                                          \
    greatest_info.trace_depth = 0U;                                            \
    greatest_info.trace_overflow = 0U;                                         \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    greatest_info.name_suffix = NULL;                                          \
    greatest_info.suite.tests_run++;                                           \
    greatest_info.col++;                                                       \
    if (GREATEST_IS_VERBOSE()) {                                               \
      GREATEST_CLOCK_DIFF(greatest_info.suite.pre_test,                        \
                          greatest_info.suite.post_test);                      \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else if (greatest_info.width > 0U &&                                     \
               greatest_info.col % greatest_info.width == 0U) {                \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      greatest_info.col = 0U;                                                  \
    }                                                                          \
    if (GREATEST_FFLUSH(GREATEST_STDOUT) != 0) {                               \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 4 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_4_()                                                \
  NO_DISCARD greatest_err_t greatest_report_suite(void) {                      \
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {                 \
      return greatest_report_on_suite_post();                                  \
    }                                                                          \
    if (greatest_info.suite.tests_run > 0U) {                                  \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT,                                                 \
              "\n" GREATEST_UINT_FMT " test%s - " GREATEST_UINT_FMT            \
              " passed, " GREATEST_UINT_FMT " failed, " GREATEST_UINT_FMT      \
              " skipped",                                                      \
              greatest_info.suite.tests_run,                                   \
              greatest_info.suite.tests_run == 1U ? "" : "s",                  \
              greatest_info.suite.passed, greatest_info.suite.failed,          \
              greatest_info.suite.skipped) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      GREATEST_CLOCK_DIFF(greatest_info.suite.pre_suite,                       \
                          greatest_info.suite.post_suite);                     \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_update_counts_and_reset_suite(void) {     \
    if (greatest_info.running_test != 0U) {                                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    greatest_info.setup = NULL;                                                \
    greatest_info.setup_udata = NULL;                                          \
    greatest_info.teardown = NULL;                                             \
    greatest_info.teardown_udata = NULL;                                       \
    greatest_info.passed += greatest_info.suite.passed;                        \
    greatest_info.failed += greatest_info.suite.failed;                        \
    greatest_info.skipped += greatest_info.suite.skipped;                      \
    greatest_info.tests_run += greatest_info.suite.tests_run;                  \
    memset(&greatest_info.suite, 0, sizeof(greatest_info.suite));              \
    greatest_info.col = 0U;                                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_suite_pre(const char *suite_name,         \
                                               int *out_should_run) {          \
    struct greatest_prng *p = &greatest_info.prng[0];                          \
    int match = 0;                                                             \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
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
      if (!p->initialized || ((p->count - 1UL) != p->state)) {                 \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
    }                                                                          \
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC &&                 \
        greatest_info.report_suite_open != 0U) {                               \
      rc = greatest_report_on_suite_post();                                    \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    rc = greatest_update_counts_and_reset_suite();                             \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    greatest_info.current_suite_name = suite_name;                             \
    if (GREATEST_GTEST_LIST() && GREATEST_LIST_ONLY()) {                       \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s.\n", suite_name) < 0) {        \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      *out_should_run = 1;                                                     \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {                 \
      rc = greatest_report_on_suite_pre(suite_name);                           \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    } else if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n* Suite %s:\n",            \
                                suite_name) < 0) {                             \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    p->count_run++;                                                            \
    GREATEST_SET_TIME(greatest_info.suite.pre_suite);                          \
    if (greatest_info.suite_setup != NULL) {                                   \
      rc = greatest_info.suite_setup(greatest_info.suite_setup_udata);         \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    *out_should_run = 1;                                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 5 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_5_()                                                \
  NO_DISCARD greatest_err_t greatest_suite_post(void) {                        \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (GREATEST_GTEST_LIST() && GREATEST_LIST_ONLY()) {                       \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    GREATEST_SET_TIME(greatest_info.suite.post_suite);                         \
    if (greatest_info.suite_teardown != NULL) {                                \
      rc = greatest_info.suite_teardown(greatest_info.suite_teardown_udata);   \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    return greatest_report_suite();                                            \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_run_suite(greatest_suite_cb *suite_cb,    \
                                               const char *suite_name) {       \
    int greatest_should_run = 0;                                               \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (suite_cb == NULL) {                                                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    rc = greatest_suite_pre(suite_name, &greatest_should_run);                 \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (greatest_should_run) {                                                 \
      unsigned int prev_in_suite = greatest_info.in_suite;                     \
      greatest_info.suite_err = GREATEST_ERR_SUCCESS;                          \
      greatest_info.in_suite = 1U;                                             \
      suite_cb();                                                              \
      greatest_info.in_suite = prev_in_suite;                                  \
      if (greatest_info.suite_err != GREATEST_ERR_SUCCESS) {                   \
        return greatest_info.suite_err;                                        \
      }                                                                        \
      return greatest_suite_post();                                            \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_equal_t(                        \
      const void *expd, const void *got, greatest_type_info *type_info,        \
      void *udata, int *out_eq) {                                              \
    int eq = 0;                                                                \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (type_info == NULL || type_info->equal == NULL) {                       \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    rc = type_info->equal(expd, got, udata, &eq);                              \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (!eq) {                                                                 \
      if (type_info->print != NULL) {                                          \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ") < 0) {           \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        rc = type_info->print(expd, udata);                                    \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ") < 0) {           \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
        rc = type_info->print(got, udata);                                     \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                     \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_usage(const char *name) {                 \
    static const char usage_part1[] =                                          \
        "  -h, --help  print this Help\n"                                      \
        "  -l          List suites and tests, then exit (dry run)\n"           \
        "  -f          Stop runner after first failure\n"                      \
        "  -a          Abort on first failure (implies -f)\n"                  \
        "  -v          Verbose output\n";                                      \
    static const char usage_part2[] =                                          \
        "  -s SUITE    only run suites containing substring SUITE\n"           \
        "  -t TEST     only run tests containing substring TEST\n"             \
        "  -e          only run exact name match for -s or -t\n"               \
        "  -x EXCLUDE  exclude tests containing substring EXCLUDE\n"           \
        "  -u          Update golden snapshot files instead of comparing\n";   \
    static const char usage_part3[] =                                          \
        "  -S SEED     override shuffle PRNG seed\n"                           \
        "  -R COUNT    set repeat iteration count (1..65535)\n"                \
        "  --color     enable ANSI color output\n"                             \
        "  --ctest-dart  emit CTest/CDash <DartMeasurement> metrics\n"         \
        "  --tap, --tap14 [--tap14-file PATH]  emit TAP v13 / TAP v14\n"       \
        "  --junit [--junit-file PATH]         emit JUnit XML\n";              \
    static const char usage_part4[] =                                          \
        "  --sonarqube [--sonarqube-file PATH] emit SonarQube XML\n"           \
        "  --subunit [--subunit-file PATH]     emit Subunit v1 stream\n"       \
        "  --dejagnu [--dejagnu-file PATH]     emit DejaGnu summary\n"         \
        "  --teamcity, --github                emit TeamCity / GitHub CI "     \
        "logs\n"                                                               \
        "  --json [--json-file PATH]           emit flat JSON\n"               \
        "  --ctrf [--ctrf-file PATH]           emit CTRF JSON\n"               \
        "  --gtest-json [--gtest-json-file P]  emit GoogleTest JSON\n"         \
        "  --sarif [--sarif-file PATH]         emit SARIF v2.1.0 JSON\n";      \
    static const char usage_part5[] =                                          \
        "This program contains tests written using Google Test compatible "    \
        "flags:\n"                                                             \
        "  --gtest_list_tests, --gtest_filter=PAT, "                           \
        "--gtest_output=xml|json[:PATH]\n"                                     \
        "  Env: GREATEST_OUTPUT, GREATEST_OUTPUT_FILE, GREATEST_COLOR, "       \
        "NO_COLOR,\n"                                                          \
        "       GREATEST_FILTER, GREATEST_SEED, GREATEST_REPEAT\n";            \
    if (GREATEST_FPRINTF(GREATEST_STDOUT,                                      \
                         "Usage: %s [-hlfavexu] [-s SUITE] [-t TEST] "         \
                         "[-x EXCLUDE] [-S SEED] [-R COUNT]\n%s%s%s%s%s",      \
                         name != NULL ? name : "test", usage_part1,            \
                         usage_part2, usage_part3, usage_part4,                \
                         usage_part5) < 0) {                                   \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 6 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_6_()                                                \
  NO_DISCARD static greatest_err_t greatest_parse_ulong_arg(                   \
      const char *str, unsigned long *out_val) {                               \
    unsigned long val = 0UL;                                                   \
    size_t i = 0U;                                                             \
    if (str == NULL || str[0] == '\0') {                                       \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    for (i = 0U; str[i] != '\0'; i++) {                                        \
      unsigned long digit = 0UL;                                               \
      if (str[i] < '0' || str[i] > '9') {                                      \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      digit = (unsigned long)(str[i] - '0');                                   \
      if (val > (((~0UL) - digit) / 10UL)) {                                   \
        return GREATEST_ERR_BOUNDS;                                            \
      }                                                                        \
      val = (val * 10UL) + digit;                                              \
    }                                                                          \
    *out_val = val;                                                            \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static int greatest_ascii_eq_nocase(const char *str,              \
                                                 const char *lower_lit) {      \
    size_t i = 0U;                                                             \
    for (i = 0U;; i++) {                                                       \
      unsigned char ca = (unsigned char)str[i];                                \
      unsigned char cb = (unsigned char)lower_lit[i];                          \
      if (ca >= (unsigned char)'A' && ca <= (unsigned char)'Z') {              \
        ca = (unsigned char)(ca + ((unsigned char)'a' - (unsigned char)'A'));  \
      }                                                                        \
      if (ca != cb) {                                                          \
        return 0;                                                              \
      }                                                                        \
      if (ca == 0U) {                                                          \
        return 1;                                                              \
      }                                                                        \
    }                                                                          \
  }                                                                            \
  NO_DISCARD static int greatest_parse_bool_flag(const char *val) {            \
    static const char *const yes_vals[5] = {"1", "yes", "true", "always",      \
                                            "on"};                             \
    static const char *const no_vals[5] = {"0", "no", "false", "never",        \
                                           "off"};                             \
    size_t i = 0U;                                                             \
    for (i = 0U; i < 5U; i++) {                                                \
      if (greatest_ascii_eq_nocase(val, yes_vals[i])) {                        \
        return 1;                                                              \
      }                                                                        \
    }                                                                          \
    for (i = 0U; i < 5U; i++) {                                                \
      if (greatest_ascii_eq_nocase(val, no_vals[i])) {                         \
        return 0;                                                              \
      }                                                                        \
    }                                                                          \
    return -1;                                                                 \
  }                                                                            \
  NO_DISCARD static int greatest_parse_fmt_name(                               \
      const char *name, greatest_output_fmt_t *out_fmt) {                      \
    static const struct {                                                      \
      const char *name;                                                        \
      greatest_output_fmt_t fmt;                                               \
    } fmt_names[17] = {{"classic", GREATEST_OUTPUT_CLASSIC},                   \
                       {"tap", GREATEST_OUTPUT_TAP},                           \
                       {"tap13", GREATEST_OUTPUT_TAP},                         \
                       {"tap14", GREATEST_OUTPUT_TAP14},                       \
                       {"junit", GREATEST_OUTPUT_JUNIT},                       \
                       {"xml", GREATEST_OUTPUT_JUNIT},                         \
                       {"sonarqube", GREATEST_OUTPUT_SONARQUBE},               \
                       {"subunit", GREATEST_OUTPUT_SUBUNIT},                   \
                       {"dejagnu", GREATEST_OUTPUT_DEJAGNU},                   \
                       {"teamcity", GREATEST_OUTPUT_TEAMCITY},                 \
                       {"clion", GREATEST_OUTPUT_TEAMCITY},                    \
                       {"github", GREATEST_OUTPUT_GITHUB},                     \
                       {"json", GREATEST_OUTPUT_JSON},                         \
                       {"ctrf", GREATEST_OUTPUT_CTRF},                         \
                       {"gtest-json", GREATEST_OUTPUT_GTEST_JSON},             \
                       {"gtest_json", GREATEST_OUTPUT_GTEST_JSON},             \
                       {"sarif", GREATEST_OUTPUT_SARIF}};                      \
    size_t i = 0U;                                                             \
    for (i = 0U; i < 17U; i++) {                                               \
      if (greatest_ascii_eq_nocase(name, fmt_names[i].name)) {                 \
        *out_fmt = fmt_names[i].fmt;                                           \
        return 1;                                                              \
      }                                                                        \
    }                                                                          \
    return 0;                                                                  \
  }                                                                            \
  static void greatest_trim_stars(char *s, const char **out_trimmed) {         \
    size_t len = 0U;                                                           \
    while (*s == '*') {                                                        \
      s++;                                                                     \
    }                                                                          \
    len = strlen(s);                                                           \
    while (len > 0U && s[len - 1U] == '*') {                                   \
      len--;                                                                   \
      s[len] = '\0';                                                           \
    }                                                                          \
    *out_trimmed = s;                                                          \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_gtest_filter(const char *pattern) {   \
    char *buf = greatest_info.filter_buf;                                      \
    char *colon = NULL;                                                        \
    char *dot = NULL;                                                          \
    const char *s_part = NULL;                                                 \
    const char *t_part = NULL;                                                 \
    size_t len = 0U;                                                           \
    int has_wildcard = 0;                                                      \
    if (pattern == NULL) {                                                     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    len = strlen(pattern);                                                     \
    if (len >= sizeof(greatest_info.filter_buf)) {                             \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    GREATEST_RAW_MEMCPY(buf, sizeof(greatest_info.filter_buf), pattern,        \
                        len + 1U);                                             \
    greatest_info.suite_filter = NULL;                                         \
    greatest_info.test_filter = NULL;                                          \
    greatest_info.test_exclude = NULL;                                         \
    greatest_info.exact_name_match = 0U;                                       \
    colon = (strchr)(buf, ':');                                                \
    if (colon != NULL) {                                                       \
      *colon = '\0';                                                           \
    }                                                                          \
    if (buf[0] == '\0' || 0 == strcmp(buf, "*")) {                             \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (buf[0] == '-') {                                                       \
      dot = (strchr)(&buf[1], '.');                                            \
      greatest_trim_stars(dot != NULL ? (dot + 1) : &buf[1], &t_part);         \
      if (t_part[0] != '\0') {                                                 \
        greatest_info.test_exclude = t_part;                                   \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    has_wildcard = ((strchr)(buf, '*') != NULL);                               \
    dot = (strchr)(buf, '.');                                                  \
    if (dot != NULL) {                                                         \
      *dot = '\0';                                                             \
      greatest_trim_stars(buf, &s_part);                                       \
      greatest_trim_stars(dot + 1, &t_part);                                   \
      if (s_part[0] != '\0' && 0 != strcmp(s_part, "default")) {               \
        greatest_info.suite_filter = s_part;                                   \
      }                                                                        \
      if (t_part[0] != '\0') {                                                 \
        greatest_info.test_filter = t_part;                                    \
      }                                                                        \
    } else {                                                                   \
      greatest_trim_stars(buf, &t_part);                                       \
      if (t_part[0] != '\0') {                                                 \
        greatest_info.test_filter = t_part;                                    \
      }                                                                        \
    }                                                                          \
    if (!has_wildcard) {                                                       \
      greatest_info.exact_name_match = 1U;                                     \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 7 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_7_()                                                \
  NO_DISCARD static greatest_err_t greatest_apply_gtest_output(                \
      const char *spec) {                                                      \
    greatest_output_fmt_t fmt = GREATEST_OUTPUT_JUNIT;                         \
    const char *default_path = "TEST_DTL.XML";                                 \
    const char *rest = NULL;                                                   \
    if (0 == strncmp(spec, "xml", 3)) {                                        \
      rest = &spec[3];                                                         \
    } else if (0 == strncmp(spec, "json", 4)) {                                \
      fmt = GREATEST_OUTPUT_GTEST_JSON;                                        \
      default_path = "TEST_DTL.JSN";                                           \
      rest = &spec[4];                                                         \
    } else {                                                                   \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    if (rest[0] == '\0' || (rest[0] == ':' && rest[1] == '\0')) {              \
      return greatest_open_report_file(default_path, fmt);                     \
    }                                                                          \
    if (rest[0] == ':') {                                                      \
      return greatest_open_report_file(&rest[1], fmt);                         \
    }                                                                          \
    return GREATEST_ERR_BOUNDS;                                                \
  }                                                                            \
  static void greatest_first_env(const char *const *names, size_t count,       \
                                 char *buf, size_t buf_sz) {                   \
    size_t i = 0U;                                                             \
    buf[0] = '\0';                                                             \
    for (i = 0U; i < count; i++) {                                             \
      GREATEST_GETENV_BUF(names[i], buf, buf_sz);                              \
      if (buf[0] != '\0') {                                                    \
        return;                                                                \
      }                                                                        \
    }                                                                          \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_apply_env(void) {                         \
    static const char *const tc_vars[2] = {"TEAMCITY_VERSION",                 \
                                           "TEAMCITY_PROCESS_FLOW_ID"};        \
    static const char *const color_vars[3] = {"GREATEST_COLOR", "GTEST_COLOR", \
                                              "CLICOLOR_FORCE"};               \
    static const char *const filter_vars[2] = {"GREATEST_FILTER",              \
                                               "GTEST_FILTER"};                \
    static const char *const seed_vars[2] = {"GREATEST_SEED",                  \
                                             "GTEST_RANDOM_SEED"};             \
    static const char *const repeat_vars[2] = {"GREATEST_REPEAT",              \
                                               "GTEST_REPEAT"};                \
    char val[GREATEST_FILTER_BUF_SIZE];                                        \
    char file_val[GREATEST_FILTER_BUF_SIZE];                                   \
    unsigned long parsed_ul = 0UL;                                             \
    int bool_v = -1;                                                           \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    GREATEST_GETENV_BUF("GREATEST_OUTPUT", val, sizeof(val));                  \
    GREATEST_GETENV_BUF("GREATEST_OUTPUT_FILE", file_val, sizeof(file_val));   \
    if (val[0] != '\0') {                                                      \
      greatest_output_fmt_t fmt = GREATEST_OUTPUT_CLASSIC;                     \
      if (greatest_ascii_eq_nocase(val, "auto")) {                             \
        greatest_first_env(tc_vars, 2U, val, sizeof(val));                     \
        if (val[0] != '\0') {                                                  \
          fmt = GREATEST_OUTPUT_TEAMCITY;                                      \
        } else {                                                               \
          GREATEST_GETENV_BUF("GITHUB_ACTIONS", val, sizeof(val));             \
          if (greatest_parse_bool_flag(val) == 1) {                            \
            fmt = GREATEST_OUTPUT_GITHUB;                                      \
          }                                                                    \
        }                                                                      \
      } else if (!greatest_parse_fmt_name(val, &fmt)) {                        \
        return GREATEST_ERR_BOUNDS;                                            \
      }                                                                        \
      if (file_val[0] != '\0' && fmt != GREATEST_OUTPUT_CLASSIC) {             \
        rc = greatest_open_report_file(file_val, fmt);                         \
      } else {                                                                 \
        rc = greatest_set_output_format(fmt);                                  \
      }                                                                        \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    } else {                                                                   \
      GREATEST_GETENV_BUF("GTEST_OUTPUT", val, sizeof(val));                   \
      if (val[0] != '\0') {                                                    \
        rc = greatest_apply_gtest_output(val);                                 \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
      } else {                                                                 \
        greatest_first_env(tc_vars, 2U, val, sizeof(val));                     \
        if (val[0] != '\0') {                                                  \
          rc = greatest_set_output_format(GREATEST_OUTPUT_TEAMCITY);           \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    GREATEST_GETENV_BUF("NO_COLOR", val, sizeof(val));                         \
    if (val[0] != '\0') {                                                      \
      rc = greatest_set_color(0);                                              \
    } else {                                                                   \
      greatest_first_env(color_vars, 3U, val, sizeof(val));                    \
      bool_v = greatest_parse_bool_flag(val);                                  \
      if (bool_v >= 0) {                                                       \
        rc = greatest_set_color(bool_v);                                       \
      }                                                                        \
    }                                                                          \
    greatest_first_env(filter_vars, 2U, val, sizeof(val));                     \
    if (val[0] != '\0') {                                                      \
      rc = greatest_set_gtest_filter(val);                                     \
    }                                                                          \
    greatest_first_env(seed_vars, 2U, val, sizeof(val));                       \
    if (val[0] != '\0') {                                                      \
      if (greatest_parse_ulong_arg(val, &parsed_ul) != GREATEST_ERR_SUCCESS) { \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      rc = greatest_set_seed(parsed_ul);                                       \
    }                                                                          \
    greatest_first_env(repeat_vars, 2U, val, sizeof(val));                     \
    if (val[0] != '\0') {                                                      \
      if (greatest_parse_ulong_arg(val, &parsed_ul) != GREATEST_ERR_SUCCESS || \
          parsed_ul == 0UL || parsed_ul > 65535UL) {                           \
        return GREATEST_ERR_BOUNDS;                                            \
      }                                                                        \
      rc = greatest_set_repeat((unsigned int)parsed_ul);                       \
    }                                                                          \
    GREATEST_GETENV_BUF("GREATEST_UPDATE_SNAPSHOTS", val, sizeof(val));        \
    if (greatest_parse_bool_flag(val) == 1) {                                  \
      rc = greatest_set_update_snapshots(1);                                   \
    }                                                                          \
    GREATEST_GETENV_BUF("GREATEST_CTEST_DART", val, sizeof(val));              \
    if (greatest_parse_bool_flag(val) == 1) {                                  \
      rc = greatest_set_ctest_dart(1);                                         \
    } else {                                                                   \
      GREATEST_GETENV_BUF("DART_TEST_FROM_DART", val, sizeof(val));            \
      if (val[0] != '\0') {                                                    \
        rc = greatest_set_ctest_dart(1);                                       \
      }                                                                        \
    }                                                                          \
    return rc;                                                                 \
  }

/** @brief Internal implementation chunk 8 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_8_()                                                \
  static void greatest_match_kv_opt(int argc, char **argv, int *io_idx,        \
                                    const char *key, const char **out_val,     \
                                    int *out_hit) {                            \
    const char *arg = argv[*io_idx];                                           \
    size_t klen = strlen(key);                                                 \
    *out_val = NULL;                                                           \
    *out_hit = 0;                                                              \
    if (0 == strncmp(arg, key, klen)) {                                        \
      if (arg[klen] == '=') {                                                  \
        *out_hit = 1;                                                          \
        *out_val = &arg[klen + 1U];                                            \
      } else if (arg[klen] == '\0') {                                          \
        *out_hit = 1;                                                          \
        if (argc > (*io_idx) + 1) {                                            \
          (*io_idx)++;                                                         \
          *out_val = argv[*io_idx];                                            \
        }                                                                      \
      }                                                                        \
    }                                                                          \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_parse_gtest_opt(                   \
      int argc, char **argv, int *io_idx, int *out_matched) {                  \
    static const char *const noop_prefixes[5] = {                              \
        "--gtest_also_run_disabled_tests", "--gtest_shuffle",                  \
        "--gtest_print_time", "--gtest_catch_exceptions", "--gtest_brief"};    \
    const char *arg = argv[*io_idx];                                           \
    const char *opt_val = NULL;                                                \
    unsigned long parsed_ul = 0UL;                                             \
    size_t k = 0U;                                                             \
    int hit = 0;                                                               \
    int bool_v = -1;                                                           \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    *out_matched = 1;                                                          \
    if (0 == strcmp("--gtest_list_tests", arg)) {                              \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags | GREATEST_FLAG_GTEST_LIST);     \
      return greatest_list_only();                                             \
    }                                                                          \
    if (0 == strcmp("--gtest_break_on_failure", arg)) {                        \
      return greatest_abort_on_fail();                                         \
    }                                                                          \
    for (k = 0U; k < 5U; k++) {                                                \
      if (0 == strncmp(arg, noop_prefixes[k], strlen(noop_prefixes[k]))) {     \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
    }                                                                          \
    greatest_match_kv_opt(argc, argv, io_idx, "--gtest_filter", &opt_val,      \
                          &hit);                                               \
    if (hit) {                                                                 \
      if (opt_val == NULL ||                                                   \
          greatest_set_gtest_filter(opt_val) != GREATEST_ERR_SUCCESS) {        \
        rc = greatest_usage(argv[0]);                                          \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    greatest_match_kv_opt(argc, argv, io_idx, "--gtest_output", &opt_val,      \
                          &hit);                                               \
    if (hit) {                                                                 \
      if (opt_val == NULL) {                                                   \
        rc = greatest_usage(argv[0]);                                          \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      } else {                                                                 \
        rc = greatest_apply_gtest_output(opt_val);                             \
        if (rc == GREATEST_ERR_BOUNDS) {                                       \
          rc = greatest_usage(argv[0]);                                        \
          if (rc != GREATEST_ERR_SUCCESS) {                                    \
            return rc;                                                         \
          }                                                                    \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        }                                                                      \
      }                                                                        \
      return rc;                                                               \
    }                                                                          \
    greatest_match_kv_opt(argc, argv, io_idx, "--gtest_color", &opt_val,       \
                          &hit);                                               \
    if (hit) {                                                                 \
      if (opt_val == NULL) {                                                   \
        rc = greatest_usage(argv[0]);                                          \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      } else {                                                                 \
        bool_v = greatest_parse_bool_flag(opt_val);                            \
        if (bool_v >= 0) {                                                     \
          rc = greatest_set_color(bool_v);                                     \
        }                                                                      \
      }                                                                        \
      return rc;                                                               \
    }                                                                          \
    greatest_match_kv_opt(argc, argv, io_idx, "--gtest_repeat", &opt_val,      \
                          &hit);                                               \
    if (hit) {                                                                 \
      if (opt_val == NULL ||                                                   \
          greatest_parse_ulong_arg(opt_val, &parsed_ul) !=                     \
              GREATEST_ERR_SUCCESS ||                                          \
          parsed_ul == 0UL || parsed_ul > 65535UL) {                           \
        rc = greatest_usage(argv[0]);                                          \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      } else {                                                                 \
        rc = greatest_set_repeat((unsigned int)parsed_ul);                     \
      }                                                                        \
      return rc;                                                               \
    }                                                                          \
    greatest_match_kv_opt(argc, argv, io_idx, "--gtest_random_seed", &opt_val, \
                          &hit);                                               \
    if (hit) {                                                                 \
      if (opt_val == NULL || greatest_parse_ulong_arg(opt_val, &parsed_ul) !=  \
                                 GREATEST_ERR_SUCCESS) {                       \
        rc = greatest_usage(argv[0]);                                          \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
        GREATEST_EXIT(EXIT_FAILURE);                                           \
      } else {                                                                 \
        rc = greatest_set_seed(parsed_ul);                                     \
      }                                                                        \
      return rc;                                                               \
    }                                                                          \
    *out_matched = 0;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 9 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_9_()                                                \
  NO_DISCARD greatest_err_t greatest_parse_options(int argc, char **argv) {    \
    int i = 0;                                                                 \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (argv == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (argc < 0) {                                                            \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    for (i = 1; i < argc; i++) {                                               \
      if (argv[i] != NULL && argv[i][0] == '-') {                              \
        char f = argv[i][1];                                                   \
        unsigned long parsed_ul = 0UL;                                         \
        rc = GREATEST_ERR_SUCCESS;                                             \
        if ((f == 's' || f == 't' || f == 'x' || f == 'S' || f == 'R') &&      \
            argc <= i + 1) {                                                   \
          rc = greatest_usage(argv[0]);                                        \
          if (rc != GREATEST_ERR_SUCCESS) {                                    \
            return rc;                                                         \
          }                                                                    \
          GREATEST_EXIT(EXIT_FAILURE);                                         \
        } else if (f == 'h') {                                                 \
          rc = greatest_usage(argv[0]);                                        \
          if (rc != GREATEST_ERR_SUCCESS) {                                    \
            return rc;                                                         \
          }                                                                    \
          GREATEST_EXIT(EXIT_SUCCESS);                                         \
        } else {                                                               \
          switch (f) {                                                         \
          case 's':                                                            \
            rc = greatest_set_suite_filter(argv[i + 1]);                       \
            i++;                                                               \
            break;                                                             \
          case 't':                                                            \
            rc = greatest_set_test_filter(argv[i + 1]);                        \
            i++;                                                               \
            break;                                                             \
          case 'x':                                                            \
            rc = greatest_set_test_exclude(argv[i + 1]);                       \
            i++;                                                               \
            break;                                                             \
          case 'S':                                                            \
            if (greatest_parse_ulong_arg(argv[i + 1], &parsed_ul) !=           \
                GREATEST_ERR_SUCCESS) {                                        \
              rc = greatest_usage(argv[0]);                                    \
              if (rc != GREATEST_ERR_SUCCESS) {                                \
                return rc;                                                     \
              }                                                                \
              GREATEST_EXIT(EXIT_FAILURE);                                     \
            } else {                                                           \
              rc = greatest_set_seed(parsed_ul);                               \
              i++;                                                             \
            }                                                                  \
            break;                                                             \
          case 'R':                                                            \
            if (greatest_parse_ulong_arg(argv[i + 1], &parsed_ul) !=           \
                    GREATEST_ERR_SUCCESS ||                                    \
                parsed_ul == 0UL || parsed_ul > 65535UL) {                     \
              rc = greatest_usage(argv[0]);                                    \
              if (rc != GREATEST_ERR_SUCCESS) {                                \
                return rc;                                                     \
              }                                                                \
              GREATEST_EXIT(EXIT_FAILURE);                                     \
            } else {                                                           \
              rc = greatest_set_repeat((unsigned int)parsed_ul);               \
              i++;                                                             \
            }                                                                  \
            break;                                                             \
          case 'e':                                                            \
            rc = greatest_set_exact_name_match();                              \
            break;                                                             \
          case 'f':                                                            \
            rc = greatest_stop_at_first_fail();                                \
            break;                                                             \
          case 'a':                                                            \
            rc = greatest_abort_on_fail();                                     \
            break;                                                             \
          case 'l':                                                            \
            rc = greatest_list_only();                                         \
            break;                                                             \
          case 'v':                                                            \
            rc = greatest_set_verbosity(                                       \
                (unsigned int)greatest_info.verbosity + 1U);                   \
            break;                                                             \
          case 'u':                                                            \
            rc = greatest_set_update_snapshots(1);                             \
            break;                                                             \
          default:                                                             \
          case '-': {                                                          \
            static const struct {                                              \
              const char *opt;                                                 \
              greatest_output_fmt_t fmt;                                       \
              int has_path;                                                    \
            } fmt_opts[21] = {                                                 \
                {"--tap", GREATEST_OUTPUT_TAP, 0},                             \
                {"--tap14", GREATEST_OUTPUT_TAP14, 0},                         \
                {"--tap14-file", GREATEST_OUTPUT_TAP14, 1},                    \
                {"--junit", GREATEST_OUTPUT_JUNIT, 0},                         \
                {"--junit-file", GREATEST_OUTPUT_JUNIT, 1},                    \
                {"--sonarqube", GREATEST_OUTPUT_SONARQUBE, 0},                 \
                {"--sonarqube-file", GREATEST_OUTPUT_SONARQUBE, 1},            \
                {"--subunit", GREATEST_OUTPUT_SUBUNIT, 0},                     \
                {"--subunit-file", GREATEST_OUTPUT_SUBUNIT, 1},                \
                {"--dejagnu", GREATEST_OUTPUT_DEJAGNU, 0},                     \
                {"--dejagnu-file", GREATEST_OUTPUT_DEJAGNU, 1},                \
                {"--teamcity", GREATEST_OUTPUT_TEAMCITY, 0},                   \
                {"--github", GREATEST_OUTPUT_GITHUB, 0},                       \
                {"--json", GREATEST_OUTPUT_JSON, 0},                           \
                {"--json-file", GREATEST_OUTPUT_JSON, 1},                      \
                {"--ctrf", GREATEST_OUTPUT_CTRF, 0},                           \
                {"--ctrf-file", GREATEST_OUTPUT_CTRF, 1},                      \
                {"--gtest-json", GREATEST_OUTPUT_GTEST_JSON, 0},               \
                {"--gtest-json-file", GREATEST_OUTPUT_GTEST_JSON, 1},          \
                {"--sarif", GREATEST_OUTPUT_SARIF, 0},                         \
                {"--sarif-file", GREATEST_OUTPUT_SARIF, 1}};                   \
            size_t opt_idx = 0U;                                               \
            int matched_fmt_opt = 0;                                           \
            if (0 == strncmp("--help", argv[i], 6)) {                          \
              rc = greatest_usage(argv[0]);                                    \
              if (rc != GREATEST_ERR_SUCCESS) {                                \
                return rc;                                                     \
              }                                                                \
              GREATEST_EXIT(EXIT_SUCCESS);                                     \
            } else if (0 == strcmp("--update-snapshots", argv[i])) {           \
              rc = greatest_set_update_snapshots(1);                           \
            } else if (0 == strcmp("--color", argv[i])) {                      \
              rc = greatest_set_color(1);                                      \
            } else if (0 == strcmp("--ctest-dart", argv[i])) {                 \
              rc = greatest_set_ctest_dart(1);                                 \
            } else if (0 == strcmp("--", argv[i])) {                           \
              return GREATEST_ERR_SUCCESS;                                     \
            } else {                                                           \
              if (0 == strncmp("--gtest_", argv[i], 8)) {                      \
                rc = greatest_parse_gtest_opt(argc, argv, &i,                  \
                                              &matched_fmt_opt);               \
              }                                                                \
              if (!matched_fmt_opt) {                                          \
                for (opt_idx = 0U; opt_idx < 21U; opt_idx++) {                 \
                  if (0 == strcmp(fmt_opts[opt_idx].opt, argv[i])) {           \
                    matched_fmt_opt = 1;                                       \
                    if (fmt_opts[opt_idx].has_path != 0) {                     \
                      if (argc <= i + 1) {                                     \
                        rc = greatest_usage(argv[0]);                          \
                        if (rc != GREATEST_ERR_SUCCESS) {                      \
                          return rc;                                           \
                        }                                                      \
                        GREATEST_EXIT(EXIT_FAILURE);                           \
                      } else {                                                 \
                        rc = greatest_open_report_file(argv[i + 1],            \
                                                       fmt_opts[opt_idx].fmt); \
                        i++;                                                   \
                      }                                                        \
                    } else {                                                   \
                      rc = greatest_set_output_format(fmt_opts[opt_idx].fmt);  \
                    }                                                          \
                    break;                                                     \
                  }                                                            \
                }                                                              \
              }                                                                \
              if (!matched_fmt_opt) {                                          \
                if (GREATEST_FPRINTF(GREATEST_STDOUT,                          \
                                     "Unknown argument '%s'\n",                \
                                     argv[i]) < 0) {                           \
                  return GREATEST_ERR_FAILURE;                                 \
                }                                                              \
                rc = greatest_usage(argv[0]);                                  \
                if (rc != GREATEST_ERR_SUCCESS) {                              \
                  return rc;                                                   \
                }                                                              \
                GREATEST_EXIT(EXIT_FAILURE);                                   \
              }                                                                \
            }                                                                  \
          }                                                                    \
          }                                                                    \
        }                                                                      \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 10 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_10_()                                               \
  NO_DISCARD greatest_err_t greatest_all_passed(int *out_passed) {             \
    if (out_passed == NULL) {                                                  \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_passed = (greatest_info.failed == 0U);                                \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_test_filter(const char *filter) {     \
    greatest_info.test_filter = filter;                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_test_exclude(const char *filter) {    \
    greatest_info.test_exclude = filter;                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_suite_filter(const char *filter) {    \
    greatest_info.suite_filter = filter;                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_exact_name_match(void) {              \
    greatest_info.exact_name_match = 1U;                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_stop_at_first_fail(void) {                \
    return greatest_set_flag(GREATEST_FLAG_FIRST_FAIL);                        \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_abort_on_fail(void) {                     \
    return greatest_set_flag(GREATEST_FLAG_ABORT_ON_FAIL);                     \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_list_only(void) {                         \
    return greatest_set_flag(GREATEST_FLAG_LIST_ONLY);                         \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_get_report(                               \
      struct greatest_report_t *report) {                                      \
    if (report == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    report->passed = greatest_info.passed;                                     \
    report->failed = greatest_info.failed;                                     \
    report->skipped = greatest_info.skipped;                                   \
    report->assertions = greatest_info.assertions;                             \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_get_verbosity(                            \
      unsigned int *out_verbosity) {                                           \
    if (out_verbosity == NULL) {                                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_verbosity = (unsigned int)greatest_info.verbosity;                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_verbosity(unsigned int verbosity) {   \
    if (verbosity > 0xFFU) {                                                   \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    greatest_info.verbosity = (unsigned char)verbosity;                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_flag(greatest_flag_t flag) {          \
    if (((unsigned int)flag == 0U) || (((unsigned int)flag & ~0x7FU) != 0U)) { \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    greatest_info.flags =                                                      \
        (unsigned char)(greatest_info.flags | (unsigned char)flag);            \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_update_snapshots(int enable) {        \
    if (enable != 0) {                                                         \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags |                                \
                          (unsigned char)GREATEST_FLAG_UPDATE_SNAPSHOTS);      \
    } else {                                                                   \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags &                                \
                          (unsigned char)(~GREATEST_FLAG_UPDATE_SNAPSHOTS));   \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_test_suffix(const char *suffix) {     \
    greatest_info.name_suffix = suffix;                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_setup_cb(greatest_setup_cb *cb,       \
                                                  void *udata) {               \
    greatest_info.setup = cb;                                                  \
    greatest_info.setup_udata = udata;                                         \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_teardown_cb(greatest_teardown_cb *cb, \
                                                     void *udata) {            \
    greatest_info.teardown = cb;                                               \
    greatest_info.teardown_udata = udata;                                      \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 11 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_11_()                                               \
  NO_DISCARD greatest_err_t greatest_prng_init_first_pass(int id) {            \
    if (id < 0 || id > 1) {                                                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    greatest_info.prng[id].random_order = 1U;                                  \
    greatest_info.prng[id].count_run = 0UL;                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_prng_init_second_pass(                    \
      int id, unsigned long seed, int *out_success) {                          \
    struct greatest_prng *p = NULL;                                            \
    if (out_success == NULL) {                                                 \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_success = 0;                                                          \
    if (id < 0 || id > 1) {                                                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    p = &greatest_info.prng[id];                                               \
    if (p->count == 0UL) {                                                     \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    p->count_ceil = p->count;                                                  \
    for (p->m = 1UL; p->m < p->count; p->m <<= 1) {                            \
    }                                                                          \
    p->state = seed & 0x1fffffffUL;                                            \
    p->seed = seed;                                                            \
    p->a = 4UL * p->state;                                                     \
    p->a = (p->a ? p->a : 4UL) | 1UL;                                          \
    p->c = 2147483647UL;                                                       \
    p->initialized = 1U;                                                       \
    if (greatest_info.verbosity >= 2U) {                                       \
      if (GREATEST_FPRINTF(GREATEST_STDERR,                                    \
                           "init_second_pass: a " GREATEST_ULONG_FMT           \
                           ", c " GREATEST_ULONG_FMT                           \
                           ", state " GREATEST_ULONG_FMT "\n",                 \
                           p->a, p->c, p->state) < 0) {                        \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    *out_success = 1;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_prng_step(int id) {                       \
    struct greatest_prng *p = NULL;                                            \
    if (id < 0 || id > 1) {                                                    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    p = &greatest_info.prng[id];                                               \
    if (p->m == 0UL || p->count_ceil == 0UL) {                                 \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    do {                                                                       \
      p->state = ((p->a * p->state) + p->c) & (p->m - 1UL);                    \
    } while (p->state >= p->count_ceil);                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_init(void) {                              \
    memset(&greatest_info, 0, sizeof(greatest_info));                          \
    greatest_info.width = GREATEST_DEFAULT_WIDTH;                              \
    greatest_info.repeat_count = 1U;                                           \
    GREATEST_SET_TIME(greatest_info.begin);                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_print_report(void) {                      \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (!GREATEST_LIST_ONLY()) {                                               \
      if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC &&               \
          greatest_info.report_suite_open != 0U) {                             \
        rc = greatest_report_on_suite_post();                                  \
        if (rc != GREATEST_ERR_SUCCESS) {                                      \
          return rc;                                                           \
        }                                                                      \
      }                                                                        \
      rc = greatest_update_counts_and_reset_suite();                           \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
      GREATEST_SET_TIME(greatest_info.end);                                    \
      if (greatest_info.output_fmt != GREATEST_OUTPUT_CLASSIC) {               \
        return greatest_report_on_finish();                                    \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\nTotal: " GREATEST_UINT_FMT " test%s",            \
                           greatest_info.tests_run,                            \
                           greatest_info.tests_run == 1U ? "" : "s") < 0) {    \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      GREATEST_CLOCK_DIFF(greatest_info.begin, greatest_info.end);             \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           ", " GREATEST_UINT_FMT " assertion%s\n",            \
                           greatest_info.assertions,                           \
                           greatest_info.assertions == 1U ? "" : "s") < 0) {   \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "Pass: " GREATEST_UINT_FMT                          \
                           ", fail: " GREATEST_UINT_FMT                        \
                           ", skip: " GREATEST_UINT_FMT ".\n",                 \
                           greatest_info.passed, greatest_info.failed,         \
                           greatest_info.skipped) < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      if ((greatest_info.flags & GREATEST_FLAG_CTEST_DART) != 0U) {            \
        return greatest_report_emit_ctest_summary();                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 12 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_12_()                                               \
  NO_DISCARD greatest_err_t greatest_alloc_run_info(                           \
      greatest_run_info **out_info) {                                          \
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
    info->repeat_count = 1U;                                                   \
    *out_info = info;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_free_run_info(greatest_run_info *info) {  \
    if (info == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    GREATEST_FREE(info);                                                       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_defer_push(greatest_defer_cb *cb,         \
                                                void *udata) {                 \
    if (cb == NULL) {                                                          \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (greatest_info.defer_count >= (unsigned int)GREATEST_MAX_DEFERS) {      \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    greatest_info.defers[greatest_info.defer_count].cb = cb;                   \
    greatest_info.defers[greatest_info.defer_count].udata = udata;             \
    greatest_info.defer_count++;                                               \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_defer_free_cb(void *ptr) {                \
    GREATEST_FREE(ptr);                                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_defer_drain(void) {                       \
    greatest_err_t first_err = GREATEST_ERR_SUCCESS;                           \
    greatest_err_t cb_rc = GREATEST_ERR_SUCCESS;                               \
    while (greatest_info.defer_count > 0U) {                                   \
      greatest_defer_cb *cb = NULL;                                            \
      void *udata = NULL;                                                      \
      greatest_info.defer_count--;                                             \
      cb = greatest_info.defers[greatest_info.defer_count].cb;                 \
      udata = greatest_info.defers[greatest_info.defer_count].udata;           \
      greatest_info.defers[greatest_info.defer_count].cb = NULL;               \
      greatest_info.defers[greatest_info.defer_count].udata = NULL;            \
      cb_rc = cb(udata);                                                       \
      if (cb_rc != GREATEST_ERR_SUCCESS &&                                     \
          first_err == GREATEST_ERR_SUCCESS) {                                 \
        first_err = cb_rc;                                                     \
      }                                                                        \
    }                                                                          \
    return first_err;                                                          \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_record_expect_fail(                       \
      const char *file, unsigned int line, const char *msg) {                  \
    greatest_info.fail_file = file;                                            \
    greatest_info.fail_line = line;                                            \
    greatest_info.msg = msg;                                                   \
    greatest_info.current_test_failures++;                                     \
    if (GREATEST_FPRINTF(GREATEST_STDOUT,                                      \
                         "\nEXPECT FAIL %s: %s (" GREATEST_FILE_LINE_FMT       \
                         ")\n",                                                \
                         greatest_info.name_buf, msg != NULL ? msg : "",       \
                         file != NULL ? file : "?", line) < 0) {               \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    if (GREATEST_ABORT_ON_FAIL()) {                                            \
      GREATEST_ABORT();                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_suite_setup_cb(                       \
      greatest_suite_lifecycle_cb *cb, void *udata) {                          \
    greatest_info.suite_setup = cb;                                            \
    greatest_info.suite_setup_udata = udata;                                   \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_suite_teardown_cb(                    \
      greatest_suite_lifecycle_cb *cb, void *udata) {                          \
    greatest_info.suite_teardown = cb;                                         \
    greatest_info.suite_teardown_udata = udata;                                \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_trace_push(                               \
      const char *file, unsigned int line, const char *label) {                \
    if (greatest_info.trace_depth < (unsigned int)GREATEST_MAX_TRACE_DEPTH) {  \
      greatest_info.trace_frames[greatest_info.trace_depth].file = file;       \
      greatest_info.trace_frames[greatest_info.trace_depth].label = label;     \
      greatest_info.trace_frames[greatest_info.trace_depth].line = line;       \
      greatest_info.trace_depth++;                                             \
    } else {                                                                   \
      greatest_info.trace_overflow++;                                          \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 13 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_13_()                                               \
  NO_DISCARD greatest_err_t greatest_trace_pop(void) {                         \
    if (greatest_info.trace_overflow > 0U) {                                   \
      greatest_info.trace_overflow--;                                          \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (greatest_info.trace_depth == 0U) {                                     \
      return GREATEST_ERR_BAD_STATE;                                           \
    }                                                                          \
    greatest_info.trace_depth--;                                               \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_trace_print(void) {                       \
    unsigned int i = 0U;                                                       \
    for (i = 0U; i < greatest_info.trace_depth; i++) {                         \
      const greatest_trace_frame_t *fr = &greatest_info.trace_frames[i];       \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\n  trace: %s (" GREATEST_FILE_LINE_FMT ")",       \
                           fr->label != NULL ? fr->label : "?",                \
                           fr->file != NULL ? fr->file : "?", fr->line) < 0) { \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    if (greatest_info.trace_overflow > 0U) {                                   \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\n  trace: ... (+" GREATEST_UINT_FMT               \
                           " truncated frame(s))",                             \
                           greatest_info.trace_overflow) < 0) {                \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    greatest_info.trace_depth = 0U;                                            \
    greatest_info.trace_overflow = 0U;                                         \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_check_fault(                   \
      greatest_oom_info_t *oom, size_t add_bytes, size_t single_bytes) {       \
    unsigned long call_num = 0UL;                                              \
    oom->total_allocs++;                                                       \
    call_num = oom->total_allocs;                                              \
    if (oom->fail_after > 0UL) {                                               \
      if (oom->fail_sticky != 0U) {                                            \
        if (call_num >= oom->fail_after) {                                     \
          oom->injected_failures++;                                            \
          return GREATEST_ERR_OUT_OF_MEMORY;                                   \
        }                                                                      \
      } else if (call_num == oom->fail_after) {                                \
        oom->fail_after = 0UL;                                                 \
        oom->injected_failures++;                                              \
        return GREATEST_ERR_OUT_OF_MEMORY;                                     \
      }                                                                        \
    }                                                                          \
    if (oom->fail_every > 0UL && (call_num % oom->fail_every) == 0UL) {        \
      oom->injected_failures++;                                                \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    if (oom->max_single_alloc > 0U && single_bytes > oom->max_single_alloc) {  \
      oom->injected_failures++;                                                \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    if (oom->max_live_bytes > 0U &&                                            \
        (oom->live_bytes + add_bytes) > oom->max_live_bytes) {                 \
      oom->injected_failures++;                                                \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_alloc_ctx(                     \
      greatest_oom_info_t *oom, size_t size, const char *file,                 \
      unsigned int line, void **out_ptr) {                                     \
    size_t i = 0U;                                                             \
    size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;                        \
    size_t alloc_sz = 0U;                                                      \
    void *raw = NULL;                                                          \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_ptr == NULL) {                                                     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_ptr = NULL;                                                           \
    for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {                  \
      if (oom->slots[i].ptr == NULL) {                                         \
        slot_idx = i;                                                          \
        break;                                                                 \
      }                                                                        \
    }                                                                          \
    if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {                        \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    rc = greatest_oom_check_fault(oom, size, size);                            \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    alloc_sz = size > 0U ? size : 1U;                                          \
    raw = GREATEST_MALLOC(alloc_sz);                                           \
    if (raw == NULL) {                                                         \
      oom->injected_failures++;                                                \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    oom->slots[slot_idx].ptr = raw;                                            \
    oom->slots[slot_idx].size = size;                                          \
    oom->slots[slot_idx].file = file;                                          \
    oom->slots[slot_idx].line = line;                                          \
    oom->live_blocks++;                                                        \
    oom->live_bytes += size;                                                   \
    if (oom->live_bytes > oom->peak_bytes) {                                   \
      oom->peak_bytes = oom->live_bytes;                                       \
    }                                                                          \
    *out_ptr = raw;                                                            \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 14 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_14_()                                               \
  NO_DISCARD static greatest_err_t greatest_oom_calloc_ctx(                    \
      greatest_oom_info_t *oom, size_t nmemb, size_t size, const char *file,   \
      unsigned int line, void **out_ptr) {                                     \
    size_t total = 0U;                                                         \
    void *raw = NULL;                                                          \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_ptr == NULL) {                                                     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_ptr = NULL;                                                           \
    if (nmemb != 0U && size > (~(size_t)0U) / nmemb) {                         \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    total = nmemb * size;                                                      \
    rc = greatest_oom_alloc_ctx(oom, total, file, line, &raw);                 \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (total > 0U) {                                                          \
      memset(raw, 0, total);                                                   \
    }                                                                          \
    *out_ptr = raw;                                                            \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_realloc_ctx(                   \
      greatest_oom_info_t *oom, void *ptr, size_t size, const char *file,      \
      unsigned int line, void **out_ptr) {                                     \
    size_t i = 0U;                                                             \
    size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;                        \
    size_t old_size = 0U;                                                      \
    size_t add_bytes = 0U;                                                     \
    size_t alloc_sz = 0U;                                                      \
    size_t copy_sz = 0U;                                                       \
    void *new_ptr = NULL;                                                      \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_ptr == NULL) {                                                     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_ptr = NULL;                                                           \
    if (ptr == NULL) {                                                         \
      return greatest_oom_alloc_ctx(oom, size, file, line, out_ptr);           \
    }                                                                          \
    for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {                  \
      if (oom->slots[i].ptr == ptr) {                                          \
        slot_idx = i;                                                          \
        break;                                                                 \
      }                                                                        \
    }                                                                          \
    if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {                        \
      oom->invalid_frees++;                                                    \
      oom->last_invalid_free_file = file;                                      \
      oom->last_invalid_free_line = line;                                      \
      return GREATEST_ERR_DOUBLE_FREE;                                         \
    }                                                                          \
    old_size = oom->slots[slot_idx].size;                                      \
    add_bytes = size > old_size ? (size - old_size) : 0U;                      \
    rc = greatest_oom_check_fault(oom, add_bytes, size);                       \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    alloc_sz = size > 0U ? size : 1U;                                          \
    new_ptr = GREATEST_MALLOC(alloc_sz);                                       \
    if (new_ptr == NULL) {                                                     \
      oom->injected_failures++;                                                \
      return GREATEST_ERR_OUT_OF_MEMORY;                                       \
    }                                                                          \
    copy_sz = old_size < size ? old_size : size;                               \
    if (copy_sz > 0U) {                                                        \
      GREATEST_RAW_MEMCPY(new_ptr, alloc_sz, ptr, copy_sz);                    \
    }                                                                          \
    GREATEST_FREE(ptr);                                                        \
    oom->live_bytes = (oom->live_bytes - old_size) + size;                     \
    if (oom->live_bytes > oom->peak_bytes) {                                   \
      oom->peak_bytes = oom->live_bytes;                                       \
    }                                                                          \
    oom->slots[slot_idx].ptr = new_ptr;                                        \
    oom->slots[slot_idx].size = size;                                          \
    oom->slots[slot_idx].file = file;                                          \
    oom->slots[slot_idx].line = line;                                          \
    *out_ptr = new_ptr;                                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_free_ctx(                      \
      greatest_oom_info_t *oom, void *ptr, const char *file,                   \
      unsigned int line) {                                                     \
    size_t i = 0U;                                                             \
    if (ptr == NULL) {                                                         \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {                  \
      if (oom->slots[i].ptr == ptr) {                                          \
        oom->live_bytes -= oom->slots[i].size;                                 \
        oom->live_blocks--;                                                    \
        oom->total_frees++;                                                    \
        oom->slots[i].ptr = NULL;                                              \
        oom->slots[i].size = 0U;                                               \
        oom->slots[i].file = NULL;                                             \
        oom->slots[i].line = 0U;                                               \
        GREATEST_FREE(ptr);                                                    \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
    }                                                                          \
    oom->invalid_frees++;                                                      \
    oom->last_invalid_free_file = file;                                        \
    oom->last_invalid_free_line = line;                                        \
    return GREATEST_ERR_DOUBLE_FREE;                                           \
  }

/** @brief Internal implementation chunk 15 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_15_()                                               \
  NO_DISCARD static greatest_err_t greatest_oom_vtable_alloc(                  \
      size_t size, void *udata, void **out_ptr) {                              \
    greatest_run_info *info =                                                  \
        udata != NULL ? (greatest_run_info *)udata : &greatest_info;           \
    return greatest_oom_alloc_ctx(&info->oom, size, "vtable_alloc", 0U,        \
                                  out_ptr);                                    \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_vtable_calloc(                 \
      size_t nmemb, size_t size, void *udata, void **out_ptr) {                \
    greatest_run_info *info =                                                  \
        udata != NULL ? (greatest_run_info *)udata : &greatest_info;           \
    return greatest_oom_calloc_ctx(&info->oom, nmemb, size, "vtable_calloc",   \
                                   0U, out_ptr);                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_vtable_realloc(                \
      void *ptr, size_t size, void *udata, void **out_ptr) {                   \
    greatest_run_info *info =                                                  \
        udata != NULL ? (greatest_run_info *)udata : &greatest_info;           \
    return greatest_oom_realloc_ctx(&info->oom, ptr, size, "vtable_realloc",   \
                                    0U, out_ptr);                              \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_oom_vtable_free(void *ptr,         \
                                                            void *udata) {     \
    greatest_run_info *info =                                                  \
        udata != NULL ? (greatest_run_info *)udata : &greatest_info;           \
    return greatest_oom_free_ctx(&info->oom, ptr, "vtable_free", 0U);          \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_reset(void) {                         \
    memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));                  \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_fail_after(unsigned long call_index,  \
                                                    int sticky) {              \
    if (sticky < 0 || sticky > 1) {                                            \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    greatest_info.oom.fail_after = call_index;                                 \
    greatest_info.oom.fail_sticky = (unsigned char)sticky;                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_fail_every(unsigned long period) {    \
    greatest_info.oom.fail_every = period;                                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_set_max_single(size_t max_bytes) {    \
    greatest_info.oom.max_single_alloc = max_bytes;                            \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_set_budget(size_t max_live_bytes) {   \
    greatest_info.oom.max_live_bytes = max_live_bytes;                         \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_alloc(                                \
      size_t size, const char *file, unsigned int line, void **out_ptr) {      \
    return greatest_oom_alloc_ctx(&greatest_info.oom, size, file, line,        \
                                  out_ptr);                                    \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_calloc(                               \
      size_t nmemb, size_t size, const char *file, unsigned int line,          \
      void **out_ptr) {                                                        \
    return greatest_oom_calloc_ctx(&greatest_info.oom, nmemb, size, file,      \
                                   line, out_ptr);                             \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_realloc(                              \
      void *ptr, size_t size, const char *file, unsigned int line,             \
      void **out_ptr) {                                                        \
    return greatest_oom_realloc_ctx(&greatest_info.oom, ptr, size, file, line, \
                                    out_ptr);                                  \
  }

/** @brief Internal implementation chunk 16 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_16_()                                               \
  NO_DISCARD greatest_err_t greatest_oom_free(void *ptr, const char *file,     \
                                              unsigned int line) {             \
    return greatest_oom_free_ctx(&greatest_info.oom, ptr, file, line);         \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_get_allocator(                        \
      greatest_allocator_t *out_alloc) {                                       \
    if (out_alloc == NULL) {                                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    out_alloc->alloc_fn = greatest_oom_vtable_alloc;                           \
    out_alloc->calloc_fn = greatest_oom_vtable_calloc;                         \
    out_alloc->realloc_fn = greatest_oom_vtable_realloc;                       \
    out_alloc->free_fn = greatest_oom_vtable_free;                             \
    out_alloc->udata = NULL;                                                   \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_get_stats(                            \
      unsigned long *out_allocs, unsigned long *out_frees,                     \
      size_t *out_live_bytes, size_t *out_peak_bytes) {                        \
    if (out_allocs != NULL) {                                                  \
      *out_allocs = greatest_info.oom.total_allocs;                            \
    }                                                                          \
    if (out_frees != NULL) {                                                   \
      *out_frees = greatest_info.oom.total_frees;                              \
    }                                                                          \
    if (out_live_bytes != NULL) {                                              \
      *out_live_bytes = greatest_info.oom.live_bytes;                          \
    }                                                                          \
    if (out_peak_bytes != NULL) {                                              \
      *out_peak_bytes = greatest_info.oom.peak_bytes;                          \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_oom_check_leaks(void) {                   \
    greatest_oom_info_t *oom = &greatest_info.oom;                             \
    size_t i = 0U;                                                             \
    if (oom->invalid_frees > 0UL) {                                            \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT,                                                 \
              "\nOOM ERROR: " GREATEST_ULONG_FMT                               \
              " invalid/double free(s) (last at " GREATEST_FILE_LINE_FMT       \
              ")\n",                                                           \
              oom->invalid_frees,                                              \
              oom->last_invalid_free_file != NULL                              \
                  ? oom->last_invalid_free_file                                \
                  : "?",                                                       \
              oom->last_invalid_free_line) < 0) {                              \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
      return GREATEST_ERR_DOUBLE_FREE;                                         \
    }                                                                          \
    if (oom->live_blocks > 0U) {                                               \
      for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {                \
        if (oom->slots[i].ptr != NULL) {                                       \
          if (GREATEST_FPRINTF_EXT(                                            \
                  GREATEST_STDOUT,                                             \
                  "\nOOM LEAK: " GREATEST_SIZE_FMT                             \
                  " bytes at " GREATEST_FILE_LINE_FMT "\n",                    \
                  (greatest_size_fmt_t)oom->slots[i].size,                     \
                  oom->slots[i].file != NULL ? oom->slots[i].file : "?",       \
                  oom->slots[i].line) < 0) {                                   \
            return GREATEST_ERR_IO;                                            \
          }                                                                    \
        }                                                                      \
      }                                                                        \
      return GREATEST_ERR_LEAK_DETECTED;                                       \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_run_oom_sweep(                            \
      greatest_oom_target_cb *cb, void *udata, int sticky,                     \
      unsigned long *out_steps_run) {                                          \
    unsigned long limit = 0UL;                                                 \
    unsigned long step = 0UL;                                                  \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    greatest_err_t leak_rc = GREATEST_ERR_SUCCESS;                             \
    if (cb == NULL || out_steps_run == NULL) {                                 \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_steps_run = 0UL;                                                      \
    if (sticky < 0 || sticky > 1) {                                            \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));                  \
    rc = cb(udata);                                                            \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    leak_rc = greatest_oom_check_leaks();                                      \
    if (leak_rc != GREATEST_ERR_SUCCESS) {                                     \
      return leak_rc;                                                          \
    }                                                                          \
    limit = greatest_info.oom.total_allocs;                                    \
    for (step = 1UL; step <= limit; step++) {                                  \
      if (step > (unsigned long)GREATEST_OOM_MAX_SWEEP_STEPS) {                \
        return GREATEST_ERR_BOUNDS;                                            \
      }                                                                        \
      memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));                \
      greatest_info.oom.fail_after = step;                                     \
      greatest_info.oom.fail_sticky = (unsigned char)sticky;                   \
      rc = cb(udata);                                                          \
      if (rc != GREATEST_ERR_OUT_OF_MEMORY && rc != GREATEST_ERR_SUCCESS) {    \
        return rc;                                                             \
      }                                                                        \
      leak_rc = greatest_oom_check_leaks();                                    \
      if (leak_rc != GREATEST_ERR_SUCCESS) {                                   \
        return leak_rc;                                                        \
      }                                                                        \
      *out_steps_run = step;                                                   \
      if (greatest_info.oom.injected_failures > 0UL &&                         \
          greatest_info.oom.total_allocs > limit) {                            \
        limit = greatest_info.oom.total_allocs;                                \
      }                                                                        \
    }                                                                          \
    memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));                  \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 17 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_17_()                                               \
  static void greatest_math_ieee_unpack(                                       \
      GREATEST_FLOAT val, int *out_is_max_exp, int *out_has_mant) {            \
    const GREATEST_FLOAT one = (GREATEST_FLOAT)1.0;                            \
    const unsigned char *one_b = (const unsigned char *)&one;                  \
    const unsigned char *b = (const unsigned char *)&val;                      \
    unsigned int n = (unsigned int)sizeof(val);                                \
    unsigned int be = (unsigned int)one_b[0] >> 5U;                            \
    unsigned int is_f64 = n >> 3U;                                             \
    unsigned int i0 = (1U - be) * (n - 1U);                                    \
    unsigned int i1 = (1U - be) * (n - 2U) + be;                               \
    unsigned int b0 = (unsigned int)b[i0];                                     \
    unsigned int b1 = (unsigned int)b[i1];                                     \
    unsigned int sh1 = 1U + 3U * is_f64;                                       \
    unsigned int sh2 = 7U - 3U * is_f64;                                       \
    unsigned int exp_max = 0xFFU + 0x700U * is_f64;                            \
    unsigned int b1_mask = 0x7FU - 0x70U * is_f64;                             \
    unsigned int exp_bits = ((b0 & 0x7FU) << sh1) | (b1 >> sh2);               \
    unsigned int mant_or = b1 & b1_mask;                                       \
    unsigned int k = 0U;                                                       \
    for (k = 2U; k < n; k++) {                                                 \
      unsigned int ik = (1U - be) * (n - 1U - k) + be * k;                     \
      mant_or |= (unsigned int)b[ik];                                          \
    }                                                                          \
    *out_is_max_exp = (exp_bits == exp_max) ? 1 : 0;                           \
    *out_has_mant = (mant_or != 0U) ? 1 : 0;                                   \
  }                                                                            \
  NO_DISCARD int greatest_math_is_nan(GREATEST_FLOAT val) {                    \
    int is_max_exp = 0;                                                        \
    int has_mant = 0;                                                          \
    greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);                    \
    return (is_max_exp != 0 && has_mant != 0) ? 1 : 0;                         \
  }                                                                            \
  NO_DISCARD int greatest_math_is_finite(GREATEST_FLOAT val) {                 \
    int is_max_exp = 0;                                                        \
    int has_mant = 0;                                                          \
    greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);                    \
    return is_max_exp == 0 ? 1 : 0;                                            \
  }                                                                            \
  NO_DISCARD int greatest_math_float_near(                                     \
      GREATEST_FLOAT exp_v, GREATEST_FLOAT got_v, GREATEST_FLOAT tol) {        \
    if (greatest_math_is_nan(exp_v) || greatest_math_is_nan(got_v) ||          \
        greatest_math_is_nan(tol) || tol < (GREATEST_FLOAT)0.0) {              \
      return 0;                                                                \
    }                                                                          \
    if ((exp_v > got_v && (exp_v - got_v) > tol) ||                            \
        (exp_v < got_v && (got_v - exp_v) > tol)) {                            \
      return 0;                                                                \
    }                                                                          \
    return 1;                                                                  \
  }                                                                            \
  NO_DISCARD static unsigned char greatest_math_ascii_lower(                   \
      unsigned char ch) {                                                      \
    if (ch >= (unsigned char)'A' && ch <= (unsigned char)'Z') {                \
      return (unsigned char)(ch + ((unsigned char)'a' - (unsigned char)'A'));  \
    }                                                                          \
    return ch;                                                                 \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_print_escaped_span(                \
      const char *ptr, size_t len) {                                           \
    static const char hex_digits[] = "0123456789abcdef";                       \
    size_t i = 0U;                                                             \
    if (ptr == NULL) {                                                         \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "(null)") < 0) {                   \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"") < 0) {                         \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    for (i = 0U; i < len; i++) {                                               \
      unsigned char c = (unsigned char)ptr[i];                                 \
      char seq[5];                                                             \
      seq[0] = '\0';                                                           \
      seq[1] = '\0';                                                           \
      seq[2] = '\0';                                                           \
      seq[3] = '\0';                                                           \
      seq[4] = '\0';                                                           \
      if (c == (unsigned char)'\n') {                                          \
        seq[0] = '\\';                                                         \
        seq[1] = 'n';                                                          \
      } else if (c == (unsigned char)'\r') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = 'r';                                                          \
      } else if (c == (unsigned char)'\t') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = 't';                                                          \
      } else if (c == (unsigned char)'\\') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = '\\';                                                         \
      } else if (c == (unsigned char)'"') {                                    \
        seq[0] = '\\';                                                         \
        seq[1] = '"';                                                          \
      } else if (c >= 0x20U && c <= 0x7eU) {                                   \
        seq[0] = (char)c;                                                      \
      } else {                                                                 \
        seq[0] = '\\';                                                         \
        seq[1] = 'x';                                                          \
        seq[2] = hex_digits[(c >> 4) & 0x0fU];                                 \
        seq[3] = hex_digits[c & 0x0fU];                                        \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {                  \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,                                  \
                             "\" [len=" GREATEST_SIZE_FMT "]",                 \
                             (greatest_size_fmt_t)len) < 0) {                  \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 18 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_18_()                                               \
  NO_DISCARD static greatest_err_t greatest_print_text_line(                   \
      const char *line_ptr) {                                                  \
    size_t i = 0U;                                                             \
    while (line_ptr[i] != '\0' && line_ptr[i] != '\n') {                       \
      char seq[3];                                                             \
      seq[0] = '\0';                                                           \
      seq[1] = '\0';                                                           \
      seq[2] = '\0';                                                           \
      if (line_ptr[i] == '\r') {                                               \
        seq[0] = '\\';                                                         \
        seq[1] = 'r';                                                          \
      } else if (line_ptr[i] == '\t') {                                        \
        seq[0] = '\\';                                                         \
        seq[1] = 't';                                                          \
      } else {                                                                 \
        seq[0] = line_ptr[i];                                                  \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {                  \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      i++;                                                                     \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_rect_in_range(                  \
      const greatest_rect_t *exp_r, const greatest_rect_t *got_r,              \
      GREATEST_FLOAT tol, int *out_eq) {                                       \
    int eq = 0;                                                                \
    if (out_eq == NULL || exp_r == NULL || got_r == NULL) {                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    eq = greatest_math_float_near(exp_r->x, got_r->x, tol) &&                  \
         greatest_math_float_near(exp_r->y, got_r->y, tol) &&                  \
         greatest_math_float_near(exp_r->w, got_r->w, tol) &&                  \
         greatest_math_float_near(exp_r->h, got_r->h, tol);                    \
    if (!eq) {                                                                 \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\nExpected rect: (" GREATEST_FLOAT_FMT             \
                           ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT     \
                           ", " GREATEST_FLOAT_FMT ") +/- " GREATEST_FLOAT_FMT \
                           "\n     Got rect: (" GREATEST_FLOAT_FMT             \
                           ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT     \
                           ", " GREATEST_FLOAT_FMT ")\n",                      \
                           exp_r->x, exp_r->y, exp_r->w, exp_r->h, tol,        \
                           got_r->x, got_r->y, got_r->w, got_r->h) < 0) {      \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_span_eq(                        \
      const char *exp_p, size_t exp_l, const char *got_p, size_t got_l,        \
      int ignore_case, int *out_eq) {                                          \
    int eq = 1;                                                                \
    size_t i = 0U;                                                             \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if ((exp_p == NULL && exp_l > 0U) || (got_p == NULL && got_l > 0U)) {      \
      eq = 0;                                                                  \
    } else if (exp_l != got_l) {                                               \
      eq = 0;                                                                  \
    } else {                                                                   \
      for (i = 0U; i < exp_l; i++) {                                           \
        unsigned char a = (unsigned char)exp_p[i];                             \
        unsigned char b = (unsigned char)got_p[i];                             \
        if (ignore_case != 0) {                                                \
          a = greatest_math_ascii_lower(a);                                    \
          b = greatest_math_ascii_lower(b);                                    \
        }                                                                      \
        if (a != b) {                                                          \
          eq = 0;                                                              \
          break;                                                               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    if (!eq) {                                                                 \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ") < 0) {             \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      rc = greatest_print_escaped_span(exp_p, exp_l);                          \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ") < 0) {             \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      rc = greatest_print_escaped_span(got_p, got_l);                          \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_strcase_eq(                     \
      const char *exp_s, const char *got_s, int *out_eq) {                     \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (exp_s == NULL || got_s == NULL) {                                      \
      if (exp_s == got_s) {                                                    \
        *out_eq = 1;                                                           \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",  \
                           exp_s != NULL ? exp_s : "(null)",                   \
                           got_s != NULL ? got_s : "(null)") < 0) {            \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    return greatest_do_assert_span_eq(exp_s, strlen(exp_s), got_s,             \
                                      strlen(got_s), 1, out_eq);               \
  }

/** @brief Internal implementation chunk 19 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_19_()                                               \
  NO_DISCARD greatest_err_t greatest_do_assert_str_rel(                        \
      const char *haystack, const char *needle, greatest_str_rel_mode_t mode,  \
      int *out_eq) {                                                           \
    const char *mode_label = NULL;                                             \
    int eq = 0;                                                                \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (mode == GREATEST_STR_REL_CONTAINS) {                                   \
      mode_label = "contain";                                                  \
    } else if (mode == GREATEST_STR_REL_PREFIX) {                              \
      mode_label = "start with";                                               \
    } else if (mode == GREATEST_STR_REL_SUFFIX) {                              \
      mode_label = "end with";                                                 \
    } else {                                                                   \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    if (haystack != NULL && needle != NULL) {                                  \
      size_t h_len = strlen(haystack);                                         \
      size_t n_len = strlen(needle);                                           \
      if (mode == GREATEST_STR_REL_CONTAINS) {                                 \
        eq = ((strstr)(haystack, needle) != NULL);                             \
      } else if (mode == GREATEST_STR_REL_PREFIX) {                            \
        eq = (n_len <= h_len && memcmp(haystack, needle, n_len) == 0);         \
      } else {                                                                 \
        eq = (n_len <= h_len &&                                                \
              memcmp(&haystack[h_len - n_len], needle, n_len) == 0);           \
      }                                                                        \
    }                                                                          \
    if (!eq) {                                                                 \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\nExpected string to %s: \"%s\"\n"                 \
                           "     Got: \"%s\"\n",                               \
                           mode_label, needle != NULL ? needle : "(null)",     \
                           haystack != NULL ? haystack : "(null)") < 0) {      \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_str_contains(                   \
      const char *haystack, const char *needle, int *out_eq) {                 \
    return greatest_do_assert_str_rel(haystack, needle,                        \
                                      GREATEST_STR_REL_CONTAINS, out_eq);      \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_str_prefix(                     \
      const char *haystack, const char *needle, int *out_eq) {                 \
    return greatest_do_assert_str_rel(haystack, needle,                        \
                                      GREATEST_STR_REL_PREFIX, out_eq);        \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_str_suffix(                     \
      const char *haystack, const char *needle, int *out_eq) {                 \
    return greatest_do_assert_str_rel(haystack, needle,                        \
                                      GREATEST_STR_REL_SUFFIX, out_eq);        \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_do_assert_text_eq(                        \
      const char *exp_s, const char *got_s, int *out_eq) {                     \
    size_t idx = 0U;                                                           \
    size_t line_start = 0U;                                                    \
    unsigned long line_no = 1UL;                                               \
    unsigned long col_no = 1UL;                                                \
    unsigned long visual_col = 0UL;                                            \
    unsigned long sp = 0UL;                                                    \
    char pad_spaces[36];                                                       \
    size_t pad_len = 0U;                                                       \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (out_eq == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (exp_s == NULL || got_s == NULL) {                                      \
      if (exp_s == got_s) {                                                    \
        *out_eq = 1;                                                           \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",  \
                           exp_s != NULL ? exp_s : "(null)",                   \
                           got_s != NULL ? got_s : "(null)") < 0) {            \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    while (exp_s[idx] != '\0' && exp_s[idx] == got_s[idx]) {                   \
      if (exp_s[idx] == '\n') {                                                \
        line_no++;                                                             \
        col_no = 1UL;                                                          \
        visual_col = 0UL;                                                      \
        line_start = idx + 1U;                                                 \
      } else if (exp_s[idx] == '\r' || exp_s[idx] == '\t') {                   \
        col_no++;                                                              \
        visual_col += 2UL;                                                     \
      } else {                                                                 \
        col_no++;                                                              \
        visual_col += 1UL;                                                     \
      }                                                                        \
      idx++;                                                                   \
    }                                                                          \
    if (exp_s[idx] == '\0' && got_s[idx] == '\0') {                            \
      *out_eq = 1;                                                             \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (GREATEST_FPRINTF(GREATEST_STDOUT,                                      \
                         "\nText mismatch at Line " GREATEST_ULONG_FMT         \
                         ", Col " GREATEST_ULONG_FMT ":\n  - ",                \
                         line_no, col_no) < 0) {                               \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    rc = greatest_print_text_line(&exp_s[line_start]);                         \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n  + ") < 0) {                     \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    rc = greatest_print_text_line(&got_s[line_start]);                         \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (visual_col > 32UL) {                                                   \
      visual_col = 32UL;                                                       \
    }                                                                          \
    for (sp = 0UL; sp < visual_col; sp++) {                                    \
      pad_spaces[pad_len++] = ' ';                                             \
    }                                                                          \
    pad_spaces[pad_len] = '\0';                                                \
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n    %s^\n", pad_spaces) < 0) {    \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 20 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_20_()                                               \
  NO_DISCARD greatest_err_t greatest_do_snapshot(                              \
      const char *path, const void *data, size_t len, int is_text,             \
      int *out_match) {                                                        \
    const unsigned char *bytes = (const unsigned char *)data;                  \
    FILE *fp = NULL;                                                           \
    unsigned char buf[64];                                                     \
    size_t offset = 0U;                                                        \
    size_t file_total = 0U;                                                    \
    size_t mismatch_pos = 0U;                                                  \
    int mismatch = 0;                                                          \
    int has_byte_diff = 0;                                                     \
    unsigned char exp_byte = 0U;                                               \
    unsigned char got_byte = 0U;                                               \
    if (path == NULL || out_match == NULL || (data == NULL && len > 0U)) {     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_match = 0;                                                            \
    if ((greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS) != 0U) {        \
      GREATEST_FOPEN_WRITE(&fp, path);                                         \
      if (fp == NULL) {                                                        \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
      while (offset < len) {                                                   \
        size_t chunk = len - offset;                                           \
        if (chunk > sizeof(buf)) {                                             \
          chunk = sizeof(buf);                                                 \
        }                                                                      \
        if (GREATEST_FWRITE(&bytes[offset], 1U, chunk, fp) != chunk) {         \
          GREATEST_FCLOSE(fp);                                                 \
          return GREATEST_ERR_IO;                                              \
        }                                                                      \
        offset += chunk;                                                       \
      }                                                                        \
      if (GREATEST_FCLOSE(fp) != 0) {                                          \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
      *out_match = 1;                                                          \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    GREATEST_FOPEN_READ(&fp, path);                                            \
    if (fp == NULL) {                                                          \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT,                                                 \
              "\nSnapshot missing or unreadable: '%s' (pass -u to update)\n",  \
              path) < 0) {                                                     \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
      return GREATEST_ERR_SNAPSHOT_MISMATCH;                                   \
    }                                                                          \
    for (;;) {                                                                 \
      size_t got_n = GREATEST_FREAD(buf, 1U, sizeof(buf), fp);                 \
      if (got_n > 0U) {                                                        \
        size_t j = 0U;                                                         \
        for (j = 0U; j < got_n; j++) {                                         \
          if (file_total + j >= len) {                                         \
            mismatch = 1;                                                      \
            mismatch_pos = len;                                                \
            break;                                                             \
          }                                                                    \
          if (buf[j] != bytes[file_total + j]) {                               \
            mismatch = 1;                                                      \
            mismatch_pos = file_total + j;                                     \
            exp_byte = buf[j];                                                 \
            got_byte = bytes[file_total + j];                                  \
            has_byte_diff = 1;                                                 \
            break;                                                             \
          }                                                                    \
        }                                                                      \
        file_total += got_n;                                                   \
        if (mismatch) {                                                        \
          break;                                                               \
        }                                                                      \
      }                                                                        \
      if (got_n < sizeof(buf)) {                                               \
        if (GREATEST_FERROR(fp) != 0) {                                        \
          GREATEST_FCLOSE(fp);                                                 \
          return GREATEST_ERR_IO;                                              \
        }                                                                      \
        break;                                                                 \
      }                                                                        \
    }                                                                          \
    if (GREATEST_FCLOSE(fp) != 0) {                                            \
      return GREATEST_ERR_IO;                                                  \
    }                                                                          \
    if (!mismatch && file_total != len) {                                      \
      mismatch = 1;                                                            \
      mismatch_pos = file_total;                                               \
    }                                                                          \
    if (mismatch) {                                                            \
      const char *kind = is_text != 0 ? "text" : "binary";                     \
      int pr_rc = 0;                                                           \
      if (has_byte_diff) {                                                     \
        pr_rc = GREATEST_FPRINTF_EXT(                                          \
            GREATEST_STDOUT,                                                   \
            "\nSnapshot %s mismatch in '%s' at byte " GREATEST_SIZE_FMT        \
            " (file=0x%02x, got=0x%02x)\n",                                    \
            kind, path, (greatest_size_fmt_t)mismatch_pos,                     \
            (unsigned int)exp_byte, (unsigned int)got_byte);                   \
      } else {                                                                 \
        pr_rc = GREATEST_FPRINTF_EXT(                                          \
            GREATEST_STDOUT,                                                   \
            "\nSnapshot %s length mismatch in '%s' at byte " GREATEST_SIZE_FMT \
            "\n",                                                              \
            kind, path, (greatest_size_fmt_t)mismatch_pos);                    \
      }                                                                        \
      if (pr_rc < 0) {                                                         \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
      return GREATEST_ERR_SNAPSHOT_MISMATCH;                                   \
    }                                                                          \
    *out_match = 1;                                                            \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 21 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_21_()                                               \
  NO_DISCARD greatest_err_t greatest_do_assert_pixels_near(                    \
      const greatest_image_view_t *exp_img,                                    \
      const greatest_image_view_t *got_img, unsigned char max_channel_delta,   \
      unsigned long max_bad_pixels, int *out_eq) {                             \
    static const char ramp[] = " .:-=+*#%@";                                   \
    unsigned char heat[128];                                                   \
    unsigned long bad_pixels = 0UL;                                            \
    unsigned int max_delta_seen = 0U;                                          \
    unsigned int min_x = 0U;                                                   \
    unsigned int min_y = 0U;                                                   \
    unsigned int max_x = 0U;                                                   \
    unsigned int max_y = 0U;                                                   \
    unsigned int x = 0U;                                                       \
    unsigned int y = 0U;                                                       \
    unsigned int hx = 0U;                                                      \
    unsigned int hy = 0U;                                                      \
    if (out_eq == NULL || exp_img == NULL || got_img == NULL) {                \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (exp_img->width != got_img->width ||                                    \
        exp_img->height != got_img->height) {                                  \
      if (GREATEST_FPRINTF(                                                    \
              GREATEST_STDOUT,                                                 \
              "\nImage dimension mismatch: expected " GREATEST_UINT_FMT        \
              "x" GREATEST_UINT_FMT ", got " GREATEST_UINT_FMT                 \
              "x" GREATEST_UINT_FMT "\n",                                      \
              exp_img->width, exp_img->height, got_img->width,                 \
              got_img->height) < 0) {                                          \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (exp_img->width == 0U || exp_img->height == 0U) {                       \
      *out_eq = 1;                                                             \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (exp_img->rgba == NULL || got_img->rgba == NULL) {                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (exp_img->stride < exp_img->width * 4U ||                               \
        got_img->stride < got_img->width * 4U) {                               \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    memset(heat, 0, sizeof(heat));                                             \
    min_x = exp_img->width;                                                    \
    min_y = exp_img->height;                                                   \
    for (y = 0U; y < exp_img->height; y++) {                                   \
      const unsigned char *exp_row = &exp_img->rgba[y * exp_img->stride];      \
      const unsigned char *got_row = &got_img->rgba[y * got_img->stride];      \
      hy = (y * 8U) / exp_img->height;                                         \
      for (x = 0U; x < exp_img->width; x++) {                                  \
        unsigned int px_max_d = 0U;                                            \
        unsigned int c = 0U;                                                   \
        hx = (x * 16U) / exp_img->width;                                       \
        for (c = 0U; c < 4U; c++) {                                            \
          unsigned char ea = exp_row[x * 4U + c];                              \
          unsigned char ga = got_row[x * 4U + c];                              \
          unsigned int d =                                                     \
              ea > ga ? (unsigned int)(ea - ga) : (unsigned int)(ga - ea);     \
          if (d > px_max_d) {                                                  \
            px_max_d = d;                                                      \
          }                                                                    \
        }                                                                      \
        if (px_max_d > (unsigned int)max_channel_delta) {                      \
          unsigned int cell_idx = hy * 16U + hx;                               \
          bad_pixels++;                                                        \
          if (px_max_d > max_delta_seen) {                                     \
            max_delta_seen = px_max_d;                                         \
          }                                                                    \
          if (x < min_x) {                                                     \
            min_x = x;                                                         \
          }                                                                    \
          if (y < min_y) {                                                     \
            min_y = y;                                                         \
          }                                                                    \
          if (x > max_x) {                                                     \
            max_x = x;                                                         \
          }                                                                    \
          if (y > max_y) {                                                     \
            max_y = y;                                                         \
          }                                                                    \
          if ((unsigned char)px_max_d > heat[cell_idx]) {                      \
            heat[cell_idx] = (unsigned char)px_max_d;                          \
          }                                                                    \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    if (bad_pixels <= max_bad_pixels) {                                        \
      *out_eq = 1;                                                             \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (GREATEST_FPRINTF(GREATEST_STDOUT,                                      \
                         "\nRGBA pixel diff failed: " GREATEST_ULONG_FMT       \
                         " bad pixel(s) (allowed " GREATEST_ULONG_FMT          \
                         "), max_delta=" GREATEST_UINT_FMT                     \
                         ", dirty_bbox=(" GREATEST_UINT_FMT                    \
                         "," GREATEST_UINT_FMT ")..(" GREATEST_UINT_FMT        \
                         "," GREATEST_UINT_FMT ")\n",                          \
                         bad_pixels, max_bad_pixels, max_delta_seen, min_x,    \
                         min_y, max_x, max_y) < 0) {                           \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    for (hy = 0U; hy < 8U; hy++) {                                             \
      char row_str[19];                                                        \
      row_str[0] = '|';                                                        \
      for (hx = 0U; hx < 16U; hx++) {                                          \
        unsigned int v = (unsigned int)heat[hy * 16U + hx];                    \
        unsigned int r_idx = (v == 0U) ? 0U : (1U + ((v * 8U) / 255U));        \
        row_str[1U + hx] = ramp[r_idx];                                        \
      }                                                                        \
      row_str[17] = '|';                                                       \
      row_str[18] = '\0';                                                      \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", row_str) < 0) {          \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 22 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_22_()                                               \
  NO_DISCARD greatest_err_t greatest_vclock_init(greatest_vclock_t *clk,       \
                                                 unsigned long start_sec,      \
                                                 unsigned long start_nsec) {   \
    if (clk == NULL) {                                                         \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (start_nsec >= 1000000000UL) {                                          \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    clk->sec = start_sec;                                                      \
    clk->nsec = start_nsec;                                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_vclock_add(                        \
      greatest_vclock_t *clk, unsigned long add_sec, unsigned long rem_nsec) { \
    unsigned long total_nsec = 0UL;                                            \
    unsigned long sec_inc = add_sec;                                           \
    if (clk == NULL) {                                                         \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (clk->nsec >= 1000000000UL) {                                           \
      return GREATEST_ERR_BAD_STATE;                                           \
    }                                                                          \
    total_nsec = clk->nsec + rem_nsec;                                         \
    if (total_nsec >= 1000000000UL) {                                          \
      sec_inc += 1UL;                                                          \
      total_nsec -= 1000000000UL;                                              \
    }                                                                          \
    if (clk->sec > ((~0UL) - sec_inc)) {                                       \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    clk->sec += sec_inc;                                                       \
    clk->nsec = total_nsec;                                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_vclock_advance_ms(                        \
      greatest_vclock_t *clk, unsigned long delta_ms) {                        \
    return greatest_vclock_add(clk, delta_ms / 1000UL,                         \
                               (delta_ms % 1000UL) * 1000000UL);               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_vclock_advance_us(                        \
      greatest_vclock_t *clk, unsigned long delta_us) {                        \
    return greatest_vclock_add(clk, delta_us / 1000000UL,                      \
                               (delta_us % 1000000UL) * 1000UL);               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_vclock_now_ms(                            \
      const greatest_vclock_t *clk, unsigned long *out_ms) {                   \
    unsigned long sub_ms = 0UL;                                                \
    if (clk == NULL || out_ms == NULL) {                                       \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (clk->nsec >= 1000000000UL) {                                           \
      return GREATEST_ERR_BAD_STATE;                                           \
    }                                                                          \
    sub_ms = clk->nsec / 1000000UL;                                            \
    if (clk->sec > (((~0UL) - sub_ms) / 1000UL)) {                             \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    *out_ms = (clk->sec * 1000UL) + sub_ms;                                    \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_vclock_cmp(                               \
      const greatest_vclock_t *a, const greatest_vclock_t *b, int *out_cmp) {  \
    if (a == NULL || b == NULL || out_cmp == NULL) {                           \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (a->sec < b->sec) {                                                     \
      *out_cmp = -1;                                                           \
    } else if (a->sec > b->sec) {                                              \
      *out_cmp = 1;                                                            \
    } else if (a->nsec < b->nsec) {                                            \
      *out_cmp = -1;                                                           \
    } else if (a->nsec > b->nsec) {                                            \
      *out_cmp = 1;                                                            \
    } else {                                                                   \
      *out_cmp = 0;                                                            \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_mock_stream_init(                         \
      greatest_mock_stream_t *st, const void *rx_buf, size_t rx_len,           \
      void *tx_buf, size_t tx_cap) {                                           \
    if (st == NULL || (rx_buf == NULL && rx_len > 0U) ||                       \
        (tx_buf == NULL && tx_cap > 0U)) {                                     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    memset(st, 0, sizeof(*st));                                                \
    st->rx_buf = (const unsigned char *)rx_buf;                                \
    st->rx_len = rx_len;                                                       \
    st->tx_buf = (unsigned char *)tx_buf;                                      \
    st->tx_cap = tx_cap;                                                       \
    st->fault_err = GREATEST_ERR_IO;                                           \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 23 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_23_()                                               \
  NO_DISCARD greatest_err_t greatest_mock_stream_set_chunking(                 \
      greatest_mock_stream_t *st, size_t max_read_chunk,                       \
      size_t max_write_chunk) {                                                \
    if (st == NULL) {                                                          \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    st->max_read_chunk = max_read_chunk;                                       \
    st->max_write_chunk = max_write_chunk;                                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_mock_stream_inject_fault(                 \
      greatest_mock_stream_t *st, unsigned long fail_at_op,                    \
      greatest_err_t err_code) {                                               \
    if (st == NULL) {                                                          \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (fail_at_op > 0UL && err_code == GREATEST_ERR_SUCCESS) {                \
      return GREATEST_ERR_BAD_STATE;                                           \
    }                                                                          \
    st->fault_at_op = fail_at_op;                                              \
    st->fault_err = err_code;                                                  \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_mock_stream_read(                         \
      greatest_mock_stream_t *st, void *dst, size_t req_len,                   \
      size_t *out_read) {                                                      \
    size_t avail = 0U;                                                         \
    size_t n = 0U;                                                             \
    if (st == NULL || out_read == NULL || (dst == NULL && req_len > 0U)) {     \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_read = 0U;                                                            \
    st->op_count++;                                                            \
    if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {            \
      st->fault_at_op = 0UL;                                                   \
      return st->fault_err;                                                    \
    }                                                                          \
    avail = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;          \
    n = req_len < avail ? req_len : avail;                                     \
    if (st->max_read_chunk > 0U && n > st->max_read_chunk) {                   \
      n = st->max_read_chunk;                                                  \
    }                                                                          \
    if (n > 0U) {                                                              \
      GREATEST_RAW_MEMCPY(dst, req_len, &st->rx_buf[st->rx_pos], n);           \
      st->rx_pos += n;                                                         \
    }                                                                          \
    *out_read = n;                                                             \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_mock_stream_write(                        \
      greatest_mock_stream_t *st, const void *src, size_t req_len,             \
      size_t *out_written) {                                                   \
    size_t avail = 0U;                                                         \
    size_t n = 0U;                                                             \
    if (st == NULL || out_written == NULL || (src == NULL && req_len > 0U)) {  \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_written = 0U;                                                         \
    st->op_count++;                                                            \
    if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {            \
      st->fault_at_op = 0UL;                                                   \
      return st->fault_err;                                                    \
    }                                                                          \
    if (req_len == 0U) {                                                       \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (st->tx_pos >= st->tx_cap) {                                            \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    avail = st->tx_cap - st->tx_pos;                                           \
    n = req_len < avail ? req_len : avail;                                     \
    if (st->max_write_chunk > 0U && n > st->max_write_chunk) {                 \
      n = st->max_write_chunk;                                                 \
    }                                                                          \
    GREATEST_RAW_MEMCPY(&st->tx_buf[st->tx_pos], avail, src, n);               \
    st->tx_pos += n;                                                           \
    *out_written = n;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_mock_stream_remaining(                    \
      const greatest_mock_stream_t *st, size_t *out_rem) {                     \
    if (st == NULL || out_rem == NULL) {                                       \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_rem = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_spy_init(greatest_spy_t *spy) {           \
    if (spy == NULL) {                                                         \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    memset(spy, 0, sizeof(*spy));                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_spy_clear(greatest_spy_t *spy) {          \
    return greatest_spy_init(spy);                                             \
  }

/** @brief Internal implementation chunk 24 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_24_()                                               \
  NO_DISCARD greatest_err_t greatest_spy_record(greatest_spy_t *spy,           \
                                                const char *event_name) {      \
    if (spy == NULL || event_name == NULL) {                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    if (spy->count >= (size_t)GREATEST_SPY_MAX_EVENTS) {                       \
      spy->dropped++;                                                          \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    spy->events[spy->count] = event_name;                                      \
    spy->count++;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_spy_print_actual(                  \
      const greatest_spy_t *spy) {                                             \
    size_t i = 0U;                                                             \
    for (i = 0U; i < spy->count; i++) {                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",         \
                           spy->events[i]) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,                                  \
                             "\" (count=" GREATEST_SIZE_FMT                    \
                             ", dropped=" GREATEST_SIZE_FMT ")\n",             \
                             (greatest_size_fmt_t)spy->count,                  \
                             (greatest_size_fmt_t)spy->dropped) < 0) {         \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_spy_check_seq(                            \
      const greatest_spy_t *spy, const char *const *expected,                  \
      size_t expected_count, int *out_eq) {                                    \
    int eq = 1;                                                                \
    size_t i = 0U;                                                             \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (spy == NULL || out_eq == NULL ||                                       \
        (expected == NULL && expected_count > 0U)) {                           \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (spy->dropped != 0U || spy->count != expected_count) {                  \
      eq = 0;                                                                  \
    } else {                                                                   \
      for (i = 0U; i < expected_count; i++) {                                  \
        if (expected[i] == NULL || strcmp(spy->events[i], expected[i]) != 0) { \
          eq = 0;                                                              \
          break;                                                               \
        }                                                                      \
      }                                                                        \
    }                                                                          \
    if (!eq) {                                                                 \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected spy seq: \"") < 0) {   \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      for (i = 0U; i < expected_count; i++) {                                  \
        if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",       \
                             expected[i] != NULL ? expected[i] : "(null)") <   \
            0) {                                                               \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      }                                                                        \
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"\n     Got spy seq: \"") < 0) { \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      rc = greatest_spy_print_actual(spy);                                     \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_spy_check_csv(                            \
      const greatest_spy_t *spy, const char *expected_csv, int *out_eq) {      \
    int eq = 1;                                                                \
    size_t pos = 0U;                                                           \
    size_t idx = 0U;                                                           \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (spy == NULL || expected_csv == NULL || out_eq == NULL) {               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_eq = 0;                                                               \
    if (spy->dropped != 0U) {                                                  \
      eq = 0;                                                                  \
    } else if (expected_csv[0] == '\0') {                                      \
      eq = (spy->count == 0U);                                                 \
    } else {                                                                   \
      for (;;) {                                                               \
        size_t start = pos;                                                    \
        size_t tok_len = 0U;                                                   \
        while (expected_csv[pos] != '\0' && expected_csv[pos] != ',') {        \
          pos++;                                                               \
        }                                                                      \
        tok_len = pos - start;                                                 \
        if (idx >= spy->count || strlen(spy->events[idx]) != tok_len ||        \
            memcmp(spy->events[idx], &expected_csv[start], tok_len) != 0) {    \
          eq = 0;                                                              \
          break;                                                               \
        }                                                                      \
        idx++;                                                                 \
        if (expected_csv[pos] == '\0') {                                       \
          break;                                                               \
        }                                                                      \
        pos++;                                                                 \
      }                                                                        \
      if (eq && idx != spy->count) {                                           \
        eq = 0;                                                                \
      }                                                                        \
    }                                                                          \
    if (!eq) {                                                                 \
      if (GREATEST_FPRINTF(GREATEST_STDOUT,                                    \
                           "\nExpected spy CSV: \"%s\"\n     Got spy seq: \"", \
                           expected_csv) < 0) {                                \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      rc = greatest_spy_print_actual(spy);                                     \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    *out_eq = eq;                                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 25 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_25_()                                               \
  enum greatest_rpt_tok_mode {                                                 \
    GREATEST_RPT_RAW = 0,                                                      \
    GREATEST_RPT_XML = 1,                                                      \
    GREATEST_RPT_JSON = 2,                                                     \
    GREATEST_RPT_TC = 3,                                                       \
    GREATEST_RPT_GH_PROP = 4,                                                  \
    GREATEST_RPT_GH_DATA = 5                                                   \
  };                                                                           \
  NO_DISCARD static FILE *greatest_math_report_stream(void) {                  \
    return greatest_info.report_out != NULL ? greatest_info.report_out         \
                                            : GREATEST_STDOUT;                 \
  }                                                                            \
  static void greatest_fmt_uint_buf(char *buf, size_t buf_sz,                  \
                                    unsigned int val) {                        \
    GREATEST_FMT_UINT_BUF(buf, buf_sz, val);                                   \
  }                                                                            \
  NO_DISCARD static int greatest_math_fmt_uses_suite_block(                    \
      greatest_output_fmt_t fmt) {                                             \
    return (fmt == GREATEST_OUTPUT_JUNIT ||                                    \
            fmt == GREATEST_OUTPUT_SONARQUBE ||                                \
            fmt == GREATEST_OUTPUT_TEAMCITY ||                                 \
            fmt == GREATEST_OUTPUT_GITHUB ||                                   \
            fmt == GREATEST_OUTPUT_GTEST_JSON)                                 \
               ? 1                                                             \
               : 0;                                                            \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_emit_xml_str(               \
      FILE *out, const char *str) {                                            \
    size_t i = 0U;                                                             \
    for (i = 0U; str[i] != '\0'; i++) {                                        \
      unsigned char c = (unsigned char)str[i];                                 \
      const char *esc = NULL;                                                  \
      char one[2];                                                             \
      one[0] = '\0';                                                           \
      one[1] = '\0';                                                           \
      if (c == (unsigned char)'&') {                                           \
        esc = "&amp;";                                                         \
      } else if (c == (unsigned char)'<') {                                    \
        esc = "&lt;";                                                          \
      } else if (c == (unsigned char)'>') {                                    \
        esc = "&gt;";                                                          \
      } else if (c == (unsigned char)'"') {                                    \
        esc = "&quot;";                                                        \
      } else if (c == (unsigned char)'\'') {                                   \
        esc = "&apos;";                                                        \
      } else if (c >= 0x20U && c <= 0x7eU) {                                   \
        one[0] = (char)c;                                                      \
        esc = one;                                                             \
      } else {                                                                 \
        one[0] = '?';                                                          \
        esc = one;                                                             \
      }                                                                        \
      if (GREATEST_FPRINTF(out, "%s", esc) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_emit_json_str(              \
      FILE *out, const char *str) {                                            \
    static const char hex_digits[] = "0123456789abcdef";                       \
    size_t i = 0U;                                                             \
    for (i = 0U; str[i] != '\0'; i++) {                                        \
      unsigned char c = (unsigned char)str[i];                                 \
      char seq[7];                                                             \
      seq[0] = '\0';                                                           \
      seq[1] = '\0';                                                           \
      seq[2] = '\0';                                                           \
      seq[3] = '\0';                                                           \
      seq[4] = '\0';                                                           \
      seq[5] = '\0';                                                           \
      seq[6] = '\0';                                                           \
      if (c == (unsigned char)'"') {                                           \
        seq[0] = '\\';                                                         \
        seq[1] = '"';                                                          \
      } else if (c == (unsigned char)'\\') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = '\\';                                                         \
      } else if (c == (unsigned char)'\n') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = 'n';                                                          \
      } else if (c == (unsigned char)'\r') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = 'r';                                                          \
      } else if (c == (unsigned char)'\t') {                                   \
        seq[0] = '\\';                                                         \
        seq[1] = 't';                                                          \
      } else if (c < 0x20U) {                                                  \
        seq[0] = '\\';                                                         \
        seq[1] = 'u';                                                          \
        seq[2] = '0';                                                          \
        seq[3] = '0';                                                          \
        seq[4] = hex_digits[(c >> 4) & 0x0fU];                                 \
        seq[5] = hex_digits[c & 0x0fU];                                        \
      } else {                                                                 \
        seq[0] = (char)c;                                                      \
      }                                                                        \
      if (GREATEST_FPRINTF(out, "%s", seq) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_emit_tc_str(                \
      FILE *out, const char *str) {                                            \
    size_t i = 0U;                                                             \
    for (i = 0U; str[i] != '\0'; i++) {                                        \
      unsigned char c = (unsigned char)str[i];                                 \
      char seq[3];                                                             \
      seq[0] = '|';                                                            \
      seq[1] = '\0';                                                           \
      seq[2] = '\0';                                                           \
      if (c == (unsigned char)'\'') {                                          \
        seq[1] = '\'';                                                         \
      } else if (c == (unsigned char)'\n') {                                   \
        seq[1] = 'n';                                                          \
      } else if (c == (unsigned char)'\r') {                                   \
        seq[1] = 'r';                                                          \
      } else if (c == (unsigned char)'|') {                                    \
        seq[1] = '|';                                                          \
      } else if (c == (unsigned char)'[') {                                    \
        seq[1] = '[';                                                          \
      } else if (c == (unsigned char)']') {                                    \
        seq[1] = ']';                                                          \
      } else if (c >= 0x20U && c <= 0x7eU) {                                   \
        seq[0] = (char)c;                                                      \
      } else {                                                                 \
        seq[0] = '?';                                                          \
      }                                                                        \
      if (GREATEST_FPRINTF(out, "%s", seq) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 26 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_26_()                                               \
  NO_DISCARD static greatest_err_t greatest_report_emit_gh_str(                \
      FILE *out, const char *str, int is_prop) {                               \
    size_t i = 0U;                                                             \
    for (i = 0U; str[i] != '\0'; i++) {                                        \
      unsigned char c = (unsigned char)str[i];                                 \
      const char *esc = NULL;                                                  \
      char one[2];                                                             \
      one[0] = '\0';                                                           \
      one[1] = '\0';                                                           \
      if (c == (unsigned char)'%') {                                           \
        esc = "%25";                                                           \
      } else if (c == (unsigned char)'\r') {                                   \
        esc = "%0D";                                                           \
      } else if (c == (unsigned char)'\n') {                                   \
        esc = "%0A";                                                           \
      } else if (is_prop != 0 && c == (unsigned char)':') {                    \
        esc = "%3A";                                                           \
      } else if (is_prop != 0 && c == (unsigned char)',') {                    \
        esc = "%2C";                                                           \
      } else if (c >= 0x20U && c <= 0x7eU) {                                   \
        one[0] = (char)c;                                                      \
        esc = one;                                                             \
      } else {                                                                 \
        one[0] = '?';                                                          \
        esc = one;                                                             \
      }                                                                        \
      if (GREATEST_FPRINTF(out, "%s", esc) < 0) {                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_emit_parts(                 \
      FILE *out, const char *const *parts, const unsigned char *modes,         \
      size_t count) {                                                          \
    size_t i = 0U;                                                             \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    for (i = 0U; i < count; i++) {                                             \
      unsigned char m = modes[i];                                              \
      if (m == (unsigned char)GREATEST_RPT_RAW) {                              \
        if (GREATEST_FPRINTF(out, "%s", parts[i]) < 0) {                       \
          return GREATEST_ERR_FAILURE;                                         \
        }                                                                      \
      } else if (m == (unsigned char)GREATEST_RPT_XML) {                       \
        rc = greatest_report_emit_xml_str(out, parts[i]);                      \
      } else if (m == (unsigned char)GREATEST_RPT_JSON) {                      \
        rc = greatest_report_emit_json_str(out, parts[i]);                     \
      } else if (m == (unsigned char)GREATEST_RPT_TC) {                        \
        rc = greatest_report_emit_tc_str(out, parts[i]);                       \
      } else if (m == (unsigned char)GREATEST_RPT_GH_PROP) {                   \
        rc = greatest_report_emit_gh_str(out, parts[i], 1);                    \
      } else {                                                                 \
        rc = greatest_report_emit_gh_str(out, parts[i], 0);                    \
      }                                                                        \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_ensure_header(void) {       \
    static const char sarif_h1[] =                                             \
        "{\"version\":\"2.1.0\",\"runs\":[{\"tool\":{\"driver\":{\"name\":"    \
        "\"greatest\",\"version\":\"1.5.0\",";                                 \
    static const char sarif_h2[] =                                             \
        "\"rules\":[{\"id\":\"GREATEST_FAIL\",\"shortDescription\":{\"text\":" \
        "\"Assertion "                                                         \
        "failed\"}},{\"id\":\"GREATEST_SKIP\",\"shortDescription\":"           \
        "{\"text\":\"Test skipped\"}}]}},\"results\":[";                       \
    FILE *out = greatest_math_report_stream();                                 \
    greatest_output_fmt_t fmt = greatest_info.output_fmt;                      \
    const char *hdr1 = NULL;                                                   \
    const char *hdr2 = "";                                                     \
    if (greatest_info.report_header_emitted != 0U) {                           \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_TAP) {                                          \
      hdr1 = "TAP version 13\n";                                               \
    } else if (fmt == GREATEST_OUTPUT_TAP14) {                                 \
      hdr1 = "TAP version 14\n";                                               \
    } else if (fmt == GREATEST_OUTPUT_JUNIT) {                                 \
      hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<testsuites>\n";     \
    } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {                             \
      hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"                    \
             "<testExecutions version=\"1\">\n";                               \
    } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {                               \
      hdr1 = "Test Run By greatest\n";                                         \
    } else if (fmt == GREATEST_OUTPUT_JSON) {                                  \
      hdr1 = "{\"tests\":[";                                                   \
    } else if (fmt == GREATEST_OUTPUT_CTRF) {                                  \
      hdr1 =                                                                   \
          "{\"reportFormat\":\"CTRF\",\"specVersion\":\"0.0.0\",\"results\":{" \
          "\"tool\":{\"name\":\"greatest\",\"version\":\"1.5.0\"},\"tests\":"  \
          "[";                                                                 \
    } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {                            \
      hdr1 = "{\"name\":\"AllTests\",\"testsuites\":[";                        \
    } else if (fmt == GREATEST_OUTPUT_SARIF) {                                 \
      hdr1 = sarif_h1;                                                         \
      hdr2 = sarif_h2;                                                         \
    }                                                                          \
    if (hdr1 != NULL) {                                                        \
      if (GREATEST_FPRINTF(out, "%s%s", hdr1, hdr2) < 0) {                     \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    }                                                                          \
    greatest_info.report_header_emitted = 1U;                                  \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 27 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_27_()                                               \
  NO_DISCARD static greatest_err_t greatest_report_emit_text_or_xml_test(      \
      FILE *out, const char *s_name, const char *msg_s, const char *file_s,    \
      const char *test_num_str, const char *line_str, int effective_res) {     \
    struct greatest_run_info *g = &greatest_info;                              \
    greatest_output_fmt_t fmt = g->output_fmt;                                 \
    const char *parts[12];                                                     \
    unsigned char modes[12];                                                   \
    size_t n = 0U;                                                             \
    int pr_rc = 0;                                                             \
    if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {          \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        if (fmt == GREATEST_OUTPUT_TAP14) {                                    \
          parts[n] = "not ok ";                                                \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = test_num_str;                                             \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = " - ";                                                    \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = g->name_buf;                                              \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = "\n  ---\n  message: \"";                                 \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = msg_s;                                                    \
          modes[n++] = (unsigned char)GREATEST_RPT_JSON;                       \
          parts[n] = "\"\n  severity: fail\n  at:\n    file: \"";              \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = file_s;                                                   \
          modes[n++] = (unsigned char)GREATEST_RPT_JSON;                       \
          parts[n] = "\"\n    line: ";                                         \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = line_str;                                                 \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          parts[n] = "\n  ...\n";                                              \
          modes[n++] = (unsigned char)GREATEST_RPT_RAW;                        \
          return greatest_report_emit_parts(out, parts, modes, n);             \
        }                                                                      \
        pr_rc = GREATEST_FPRINTF(out, "not ok %s - %s # FAIL %s (%s:%s)\n",    \
                                 test_num_str, g->name_buf, msg_s, file_s,     \
                                 line_str);                                    \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        pr_rc = GREATEST_FPRINTF(out, "ok %s - %s # SKIP %s\n", test_num_str,  \
                                 g->name_buf, msg_s);                          \
      } else {                                                                 \
        pr_rc =                                                                \
            GREATEST_FPRINTF(out, "ok %s - %s\n", test_num_str, g->name_buf);  \
      }                                                                        \
      return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;          \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_JUNIT || fmt == GREATEST_OUTPUT_SONARQUBE) {    \
      int is_sonar = (fmt == GREATEST_OUTPUT_SONARQUBE);                       \
      if (is_sonar) {                                                          \
        parts[n] = "    <testCase name=\"";                                    \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = "\" duration=\"0";                                          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = "    <testcase classname=\"";                               \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = s_name;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = "\" name=\"";                                               \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
      }                                                                        \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] = "\"><failure message=\"";                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = "\">";                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = ":";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = line_str;                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] =                                                             \
            is_sonar ? "</failure></testCase>\n" : "</failure></testcase>\n";  \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        parts[n] = "\"><skipped message=\"";                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = is_sonar ? "\"/></testCase>\n" : "\"/></testcase>\n";       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = "\"/>\n";                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_SUBUNIT) {                                      \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        pr_rc = GREATEST_FPRINTF(                                              \
            out, "test: %s.%s\nfailure: %s.%s [\n%s:%s: %s\n]\n", s_name,      \
            g->name_buf, s_name, g->name_buf, file_s, line_str, msg_s);        \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        pr_rc =                                                                \
            GREATEST_FPRINTF(out, "test: %s.%s\nskip: %s.%s [\n%s\n]\n",       \
                             s_name, g->name_buf, s_name, g->name_buf, msg_s); \
      } else {                                                                 \
        pr_rc = GREATEST_FPRINTF(out, "test: %s.%s\nsuccess: %s.%s\n", s_name, \
                                 g->name_buf, s_name, g->name_buf);            \
      }                                                                        \
      return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;          \
    }                                                                          \
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                        \
      pr_rc = GREATEST_FPRINTF(out, "FAIL: %s/%s (%s at %s:%s)\n", s_name,     \
                               g->name_buf, msg_s, file_s, line_str);          \
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {                 \
      pr_rc = GREATEST_FPRINTF(out, "UNSUPPORTED: %s/%s (%s)\n", s_name,       \
                               g->name_buf, msg_s);                            \
    } else {                                                                   \
      pr_rc = GREATEST_FPRINTF(out, "PASS: %s/%s\n", s_name, g->name_buf);     \
    }                                                                          \
    return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;            \
  }

/** @brief Internal implementation chunk 28 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_28_()                                               \
  static greatest_run_info greatest_root_context_slot;                         \
  static greatest_run_info *greatest_active_context_slot = NULL;               \
  static volatile long greatest_runner_lock = 0L;                              \
  NO_DISCARD static greatest_err_t greatest_report_emit_json_or_ci_test(       \
      FILE *out, const char *s_name, const char *msg_s, const char *file_s,    \
      const char *line_str, const char *sarif_line_str, int effective_res) {   \
    struct greatest_run_info *g = &greatest_info;                              \
    greatest_output_fmt_t fmt = g->output_fmt;                                 \
    const char *parts[16];                                                     \
    unsigned char modes[16];                                                   \
    size_t n = 0U;                                                             \
    const char *comma = g->json_emitted_tests > 0U ? "," : "";                 \
    if (fmt == GREATEST_OUTPUT_TEAMCITY) {                                     \
      parts[n] = "##teamcity[testStarted name='";                              \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = g->name_buf;                                                  \
      modes[n++] = (unsigned char)GREATEST_RPT_TC;                             \
      parts[n] = "']\n";                                                       \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] = "##teamcity[testFailed name='";                             \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = "' message='";                                              \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = "' details='";                                              \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = ":";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = line_str;                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = "']\n";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        parts[n] = "##teamcity[testIgnored name='";                            \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = "' message='";                                              \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = "']\n";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      parts[n] = "##teamcity[testFinished name='";                             \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = g->name_buf;                                                  \
      modes[n++] = (unsigned char)GREATEST_RPT_TC;                             \
      parts[n] = "']\n";                                                       \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_GITHUB) {                                       \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] = "::error file=";                                            \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;                      \
        parts[n] = ",line=";                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = line_str;                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = ",title=";                                                  \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;                      \
        parts[n] = "::";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;                      \
        parts[n] = "\n";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        parts[n] = "::notice title=";                                          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;                      \
        parts[n] = " (SKIP)::";                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;                      \
        parts[n] = "\n";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = "PASS ";                                                    \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;                      \
        parts[n] = "\n";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_SARIF) {                                        \
      if (effective_res == (int)GREATEST_TEST_RES_PASS) {                      \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
      parts[n] = comma;                                                        \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] =                                                             \
            "{\"ruleId\":\"GREATEST_FAIL\",\"level\":\"error\",\"message\":{"  \
            "\"text\":\"";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = s_name;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "/";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = ": ";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\"},\"locations\":[{\"physicalLocation\":{"                \
                   "\"artifactLocation\":{\"uri\":\"";                         \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\"},\"region\":{\"startLine\":";                           \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = sarif_line_str;                                             \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = "}}}]}";                                                    \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] =                                                             \
            "{\"ruleId\":\"GREATEST_SKIP\",\"level\":\"note\",\"message\":{"   \
            "\"text\":\"";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = s_name;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "/";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = g->name_buf;                                                \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = ": ";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\"}}";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      g->json_emitted_tests++;                                                 \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_GTEST_JSON) {                                   \
      parts[n] = comma;                                                        \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = "{\"name\":\"";                                               \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = g->name_buf;                                                  \
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;                           \
      parts[n] = "\",\"classname\":\"";                                        \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = s_name;                                                       \
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;                           \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"  \
                   "\"0s\",\"failures\":[{\"failure\":\"";                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = ":";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = line_str;                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = "\\n";                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\",\"type\":\"\"}]}";                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        parts[n] = "\",\"status\":\"RUN\",\"result\":\"SUPPRESSED\",\"time\":" \
                   "\"0s\"}";                                                  \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"  \
                   "\"0s\"}";                                                  \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      g->json_emitted_tests++;                                                 \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
    {                                                                          \
      int is_ctrf = (fmt == GREATEST_OUTPUT_CTRF);                             \
      parts[n] = comma;                                                        \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = "{\"suite\":\"";                                              \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = s_name;                                                       \
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;                           \
      parts[n] = "\",\"name\":\"";                                             \
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;                            \
      parts[n] = g->name_buf;                                                  \
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;                           \
      if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                      \
        parts[n] = is_ctrf ? "\",\"status\":\"failed\",\"duration\":0,"        \
                             "\"message\":\""                                  \
                           : "\",\"status\":\"FAIL\",\"message\":\"";          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = is_ctrf ? "\",\"filePath\":\"" : "\",\"file\":\"";          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = file_s;                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\",\"line\":";                                             \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = line_str;                                                   \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = "}";                                                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {               \
        parts[n] = is_ctrf ? "\",\"status\":\"skipped\",\"duration\":0,"       \
                             "\"message\":\""                                  \
                           : "\",\"status\":\"SKIP\",\"message\":\"";          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = msg_s;                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\"}";                                                      \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = is_ctrf ? "\",\"status\":\"passed\",\"duration\":0}"        \
                           : "\",\"status\":\"PASS\"}";                        \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      }                                                                        \
      g->json_emitted_tests++;                                                 \
      return greatest_report_emit_parts(out, parts, modes, n);                 \
    }                                                                          \
  }

/** @brief Internal implementation chunk 29 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_29_()                                               \
  NO_DISCARD static greatest_err_t greatest_report_on_suite_pre(               \
      const char *suite_name) {                                                \
    FILE *out = greatest_math_report_stream();                                 \
    greatest_output_fmt_t fmt = greatest_info.output_fmt;                      \
    const char *parts[4];                                                      \
    unsigned char modes[4];                                                    \
    size_t n = 0U;                                                             \
    greatest_err_t rc = greatest_report_ensure_header();                       \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    greatest_info.current_suite_name = suite_name;                             \
    if (fmt == GREATEST_OUTPUT_TAP) {                                          \
      return GREATEST_FPRINTF(out, "# Suite %s\n", suite_name) < 0             \
                 ? GREATEST_ERR_FAILURE                                        \
                 : GREATEST_ERR_SUCCESS;                                       \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_TAP14) {                                        \
      return GREATEST_FPRINTF(out, "# Subtest: %s\n", suite_name) < 0          \
                 ? GREATEST_ERR_FAILURE                                        \
                 : GREATEST_ERR_SUCCESS;                                       \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_DEJAGNU) {                                      \
      return GREATEST_FPRINTF(out, "Running %s ...\n", suite_name) < 0         \
                 ? GREATEST_ERR_FAILURE                                        \
                 : GREATEST_ERR_SUCCESS;                                       \
    }                                                                          \
    if (greatest_math_fmt_uses_suite_block(fmt)) {                             \
      if (fmt == GREATEST_OUTPUT_JUNIT) {                                      \
        parts[n] = "  <testsuite name=\"";                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = suite_name;                                                 \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = "\">\n";                                                    \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {                           \
        parts[n] = "  <file path=\"";                                          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = suite_name;                                                 \
        modes[n++] = (unsigned char)GREATEST_RPT_XML;                          \
        parts[n] = "\">\n";                                                    \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {                            \
        parts[n] = "##teamcity[testSuiteStarted name='";                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = suite_name;                                                 \
        modes[n++] = (unsigned char)GREATEST_RPT_TC;                           \
        parts[n] = "']\n";                                                     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else if (fmt == GREATEST_OUTPUT_GITHUB) {                              \
        parts[n] = "::group::Suite ";                                          \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = suite_name;                                                 \
        modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;                      \
        parts[n] = "\n";                                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
      } else {                                                                 \
        parts[n] = greatest_info.report_suite_count > 0U ? ",{\"name\":\""     \
                                                         : "{\"name\":\"";     \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        parts[n] = suite_name;                                                 \
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;                         \
        parts[n] = "\",\"testsuite\":[";                                       \
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;                          \
        greatest_info.json_emitted_tests = 0U;                                 \
        greatest_info.report_suite_count++;                                    \
      }                                                                        \
      rc = greatest_report_emit_parts(out, parts, modes, n);                   \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
      greatest_info.report_suite_open = 1U;                                    \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_on_test_result(             \
      int effective_res) {                                                     \
    struct greatest_run_info *g = &greatest_info;                              \
    FILE *out = greatest_math_report_stream();                                 \
    const char *s_name =                                                       \
        g->current_suite_name != NULL ? g->current_suite_name : "default";     \
    const char *msg_s = g->msg != NULL ? g->msg : "";                          \
    const char *file_s = g->fail_file != NULL ? g->fail_file : "?";            \
    unsigned int test_num = g->tests_run + g->suite.tests_run + 1U;            \
    unsigned int sarif_line = g->fail_line > 0U ? g->fail_line : 1U;           \
    char test_num_str[24];                                                     \
    char line_str[24];                                                         \
    char sarif_line_str[24];                                                   \
    greatest_err_t rc = greatest_report_ensure_header();                       \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (greatest_math_fmt_uses_suite_block(g->output_fmt) &&                   \
        g->report_suite_open == 0U) {                                          \
      rc = greatest_report_on_suite_pre(s_name);                               \
      if (rc != GREATEST_ERR_SUCCESS) {                                        \
        return rc;                                                             \
      }                                                                        \
    }                                                                          \
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {                        \
      g->suite.failed++;                                                       \
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {                 \
      g->suite.skipped++;                                                      \
    } else {                                                                   \
      g->suite.passed++;                                                       \
    }                                                                          \
    greatest_fmt_uint_buf(test_num_str, sizeof(test_num_str), test_num);       \
    greatest_fmt_uint_buf(line_str, sizeof(line_str), g->fail_line);           \
    greatest_fmt_uint_buf(sarif_line_str, sizeof(sarif_line_str), sarif_line); \
    if ((int)g->output_fmt <= (int)GREATEST_OUTPUT_DEJAGNU) {                  \
      return greatest_report_emit_text_or_xml_test(                            \
          out, s_name, msg_s, file_s, test_num_str, line_str, effective_res);  \
    }                                                                          \
    return greatest_report_emit_json_or_ci_test(                               \
        out, s_name, msg_s, file_s, line_str, sarif_line_str, effective_res);  \
  }

/** @brief Internal implementation chunk 30 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_30_()                                               \
  NO_DISCARD static greatest_err_t greatest_report_on_suite_post(void) {       \
    struct greatest_run_info *g = &greatest_info;                              \
    FILE *out = greatest_math_report_stream();                                 \
    greatest_output_fmt_t fmt = g->output_fmt;                                 \
    if (g->report_suite_open == 0U) {                                          \
      return GREATEST_ERR_SUCCESS;                                             \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_JUNIT) {                                        \
      if (GREATEST_FPRINTF(out, "  </testsuite>\n") < 0) {                     \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {                             \
      if (GREATEST_FPRINTF(out, "  </file>\n") < 0) {                          \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else if (fmt == GREATEST_OUTPUT_GITHUB) {                                \
      if (GREATEST_FPRINTF(out, "::endgroup::\n") < 0) {                       \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {                              \
      const char *parts[3];                                                    \
      unsigned char modes[3];                                                  \
      parts[0] = "##teamcity[testSuiteFinished name='";                        \
      modes[0] = (unsigned char)GREATEST_RPT_RAW;                              \
      parts[1] = g->current_suite_name;                                        \
      modes[1] = (unsigned char)GREATEST_RPT_TC;                               \
      parts[2] = "']\n";                                                       \
      modes[2] = (unsigned char)GREATEST_RPT_RAW;                              \
      if (greatest_report_emit_parts(out, parts, modes, 3U) !=                 \
          GREATEST_ERR_SUCCESS) {                                              \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
    } else {                                                                   \
      unsigned int suite_total =                                               \
          g->suite.passed + g->suite.failed + g->suite.skipped;                \
      if (GREATEST_FPRINTF(out,                                                \
                           "],\"tests\":" GREATEST_UINT_FMT                    \
                           ",\"failures\":" GREATEST_UINT_FMT                  \
                           ",\"disabled\":" GREATEST_UINT_FMT                  \
                           ",\"errors\":0,\"time\":\"0s\"}",                   \
                           suite_total, g->suite.failed,                       \
                           g->suite.skipped) < 0) {                            \
        return GREATEST_ERR_FAILURE;                                           \
      }                                                                        \
      g->json_emitted_tests = 0U;                                              \
    }                                                                          \
    g->report_suite_open = 0U;                                                 \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_on_finish(void) {           \
    struct greatest_run_info *g = &greatest_info;                              \
    FILE *out = greatest_math_report_stream();                                 \
    greatest_output_fmt_t fmt = g->output_fmt;                                 \
    int pr_rc = 0;                                                             \
    greatest_err_t rc = greatest_report_ensure_header();                       \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {          \
      pr_rc =                                                                  \
          GREATEST_FPRINTF(out, "1.." GREATEST_UINT_FMT "\n", g->tests_run);   \
    } else if (fmt == GREATEST_OUTPUT_JUNIT) {                                 \
      pr_rc = GREATEST_FPRINTF(out, "</testsuites>\n");                        \
    } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {                             \
      pr_rc = GREATEST_FPRINTF(out, "</testExecutions>\n");                    \
    } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {                               \
      pr_rc = GREATEST_FPRINTF(                                                \
          out,                                                                 \
          "\n\t\t=== greatest Summary ===\n\n"                                 \
          "# of expected passes\t\t" GREATEST_UINT_FMT "\n"                    \
          "# of unexpected failures\t" GREATEST_UINT_FMT "\n"                  \
          "# of unsupported tests\t\t" GREATEST_UINT_FMT "\n",                 \
          g->passed, g->failed, g->skipped);                                   \
    } else if (fmt == GREATEST_OUTPUT_GITHUB) {                                \
      pr_rc = GREATEST_FPRINTF(                                                \
          out,                                                                 \
          "::notice title=greatest summary::total=" GREATEST_UINT_FMT          \
          ", passed=" GREATEST_UINT_FMT ", failed=" GREATEST_UINT_FMT          \
          ", skipped=" GREATEST_UINT_FMT ", assertions=" GREATEST_UINT_FMT     \
          "\n",                                                                \
          g->tests_run, g->passed, g->failed, g->skipped, g->assertions);      \
    } else if (fmt == GREATEST_OUTPUT_JSON) {                                  \
      pr_rc = GREATEST_FPRINTF(                                                \
          out,                                                                 \
          "],\"total\":" GREATEST_UINT_FMT ",\"passed\":" GREATEST_UINT_FMT    \
          ",\"failed\":" GREATEST_UINT_FMT ",\"skipped\":" GREATEST_UINT_FMT   \
          ",\"assertions\":" GREATEST_UINT_FMT "}\n",                          \
          g->tests_run, g->passed, g->failed, g->skipped, g->assertions);      \
    } else if (fmt == GREATEST_OUTPUT_CTRF) {                                  \
      pr_rc = GREATEST_FPRINTF(                                                \
          out,                                                                 \
          "],\"summary\":{\"tests\":" GREATEST_UINT_FMT                        \
          ",\"passed\":" GREATEST_UINT_FMT ",\"failed\":" GREATEST_UINT_FMT    \
          ",\"skipped\":" GREATEST_UINT_FMT                                    \
          ",\"pending\":0,\"other\":0,\"start\":0,\"stop\":0}}}\n",            \
          g->tests_run, g->passed, g->failed, g->skipped);                     \
    } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {                            \
      pr_rc = GREATEST_FPRINTF(out,                                            \
                               "],\"tests\":" GREATEST_UINT_FMT                \
                               ",\"failures\":" GREATEST_UINT_FMT              \
                               ",\"disabled\":" GREATEST_UINT_FMT              \
                               ",\"errors\":0,\"time\":\"0s\"}\n",             \
                               g->tests_run, g->failed, g->skipped);           \
    } else if (fmt == GREATEST_OUTPUT_SARIF) {                                 \
      pr_rc = GREATEST_FPRINTF(out, "]}]}\n");                                 \
    }                                                                          \
    if (pr_rc < 0) {                                                           \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    if (GREATEST_FFLUSH(out) != 0) {                                           \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    if (g->owns_report_out != 0U) {                                            \
      FILE *to_close = g->report_out;                                          \
      g->report_out = NULL;                                                    \
      g->owns_report_out = 0U;                                                 \
      if (GREATEST_FCLOSE(to_close) != 0) {                                    \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 31 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_31_()                                               \
  NO_DISCARD greatest_err_t greatest_set_output_format(                        \
      greatest_output_fmt_t fmt) {                                             \
    if ((int)fmt < (int)GREATEST_OUTPUT_CLASSIC ||                             \
        (int)fmt > (int)GREATEST_OUTPUT_SARIF) {                               \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    greatest_info.output_fmt = fmt;                                            \
    greatest_info.report_header_emitted = 0U;                                  \
    greatest_info.report_suite_open = 0U;                                      \
    greatest_info.json_emitted_tests = 0U;                                     \
    greatest_info.report_suite_count = 0U;                                     \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_report_stream(FILE *fp) {             \
    if (greatest_info.owns_report_out != 0U) {                                 \
      FILE *to_close = greatest_info.report_out;                               \
      greatest_info.report_out = NULL;                                         \
      greatest_info.owns_report_out = 0U;                                      \
      if (GREATEST_FCLOSE(to_close) != 0) {                                    \
        return GREATEST_ERR_IO;                                                \
      }                                                                        \
    }                                                                          \
    greatest_info.report_out = fp;                                             \
    greatest_info.owns_report_out = 0U;                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_open_report_file(                         \
      const char *path, greatest_output_fmt_t fmt) {                           \
    FILE *fp = NULL;                                                           \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (path == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    rc = greatest_set_output_format(fmt);                                      \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    rc = greatest_set_report_stream(NULL);                                     \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    GREATEST_FOPEN_WRITE(&fp, path);                                           \
    if (fp == NULL) {                                                          \
      return GREATEST_ERR_IO;                                                  \
    }                                                                          \
    greatest_info.report_out = fp;                                             \
    greatest_info.owns_report_out = 1U;                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_close_report_file(void) {                 \
    return greatest_set_report_stream(NULL);                                   \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_color(int enable) {                   \
    if (enable != 0) {                                                         \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags |                                \
                          (unsigned char)GREATEST_FLAG_COLOR);                 \
    } else {                                                                   \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags &                                \
                          (unsigned char)(~GREATEST_FLAG_COLOR));              \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_ctest_dart(int enable) {              \
    if (enable != 0) {                                                         \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags |                                \
                          (unsigned char)GREATEST_FLAG_CTEST_DART);            \
    } else {                                                                   \
      greatest_info.flags =                                                    \
          (unsigned char)(greatest_info.flags &                                \
                          (unsigned char)(~GREATEST_FLAG_CTEST_DART));         \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_emit_dart_int(const char *name,           \
                                                   greatest_i64_t value) {     \
    FILE *out = greatest_math_report_stream();                                 \
    const char *parts[3];                                                      \
    unsigned char modes[3];                                                    \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (name == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    parts[0] = "<DartMeasurement name=\"";                                     \
    modes[0] = (unsigned char)GREATEST_RPT_RAW;                                \
    parts[1] = name;                                                           \
    modes[1] = (unsigned char)GREATEST_RPT_XML;                                \
    parts[2] = "\" type=\"numeric/integer\">";                                 \
    modes[2] = (unsigned char)GREATEST_RPT_RAW;                                \
    rc = greatest_report_emit_parts(out, parts, modes, 3U);                    \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (GREATEST_FPRINTF_EXT(out, GREATEST_INT64_FMT "</DartMeasurement>\n",   \
                             value) < 0) {                                     \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 32 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_32_()                                               \
  NO_DISCARD greatest_err_t greatest_emit_dart_float(const char *name,         \
                                                     GREATEST_FLOAT value) {   \
    FILE *out = greatest_math_report_stream();                                 \
    const char *parts[3];                                                      \
    unsigned char modes[3];                                                    \
    greatest_err_t rc = GREATEST_ERR_SUCCESS;                                  \
    if (name == NULL) {                                                        \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    parts[0] = "<DartMeasurement name=\"";                                     \
    modes[0] = (unsigned char)GREATEST_RPT_RAW;                                \
    parts[1] = name;                                                           \
    modes[1] = (unsigned char)GREATEST_RPT_XML;                                \
    parts[2] = "\" type=\"numeric/double\">";                                  \
    modes[2] = (unsigned char)GREATEST_RPT_RAW;                                \
    rc = greatest_report_emit_parts(out, parts, modes, 3U);                    \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    if (GREATEST_FPRINTF(out, GREATEST_FLOAT_FMT "</DartMeasurement>\n",       \
                         value) < 0) {                                         \
      return GREATEST_ERR_FAILURE;                                             \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_emit_dart_text(const char *name,          \
                                                    const char *value) {       \
    FILE *out = greatest_math_report_stream();                                 \
    const char *parts[5];                                                      \
    unsigned char modes[5];                                                    \
    if (name == NULL || value == NULL) {                                       \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    parts[0] = "<DartMeasurement name=\"";                                     \
    modes[0] = (unsigned char)GREATEST_RPT_RAW;                                \
    parts[1] = name;                                                           \
    modes[1] = (unsigned char)GREATEST_RPT_XML;                                \
    parts[2] = "\" type=\"text/string\">";                                     \
    modes[2] = (unsigned char)GREATEST_RPT_RAW;                                \
    parts[3] = value;                                                          \
    modes[3] = (unsigned char)GREATEST_RPT_XML;                                \
    parts[4] = "</DartMeasurement>\n";                                         \
    modes[4] = (unsigned char)GREATEST_RPT_RAW;                                \
    return greatest_report_emit_parts(out, parts, modes, 5U);                  \
  }                                                                            \
  NO_DISCARD static greatest_err_t greatest_report_emit_ctest_summary(void) {  \
    greatest_err_t rc = greatest_emit_dart_int(                                \
        "Assertions", (greatest_i64_t)greatest_info.assertions);               \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    rc = greatest_emit_dart_int(                                               \
        "OomTotalAllocs", (greatest_i64_t)greatest_info.oom.total_allocs);     \
    if (rc != GREATEST_ERR_SUCCESS) {                                          \
      return rc;                                                               \
    }                                                                          \
    return greatest_emit_dart_int(                                             \
        "OomPeakLiveBytes", (greatest_i64_t)greatest_info.oom.peak_bytes);     \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_seed(unsigned long seed) {            \
    greatest_info.cli_seed = seed;                                             \
    greatest_info.has_cli_seed = 1U;                                           \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_get_seed(unsigned long *out_seed) {       \
    if (out_seed == NULL) {                                                    \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_seed =                                                                \
        greatest_info.has_cli_seed != 0U ? greatest_info.cli_seed : 0UL;       \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_set_repeat(unsigned int count) {          \
    if (count == 0U) {                                                         \
      return GREATEST_ERR_BOUNDS;                                              \
    }                                                                          \
    greatest_info.repeat_count = count;                                        \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_get_repeat(unsigned int *out_count) {     \
    if (out_count == NULL) {                                                   \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_count = greatest_info.repeat_count;                                   \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_wall_time_ms(unsigned long *out_ms) {     \
    if (out_ms == NULL) {                                                      \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    *out_ms = 0UL;                                                             \
    GREATEST_RAW_WALL_MS(out_ms);                                              \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_swap_run_info(                            \
      greatest_run_info *next_info, greatest_run_info **out_prev) {            \
    greatest_run_info *prev = NULL;                                            \
    if (next_info == NULL || out_prev == NULL) {                               \
      return GREATEST_ERR_NULL_ARG;                                            \
    }                                                                          \
    prev = greatest_active_context_slot != NULL ? greatest_active_context_slot \
                                                : &greatest_root_context_slot; \
    if (prev != &greatest_info) {                                              \
      GREATEST_RAW_MEMCPY(prev, sizeof(*prev), &greatest_info,                 \
                          sizeof(greatest_info));                              \
    }                                                                          \
    if (next_info != &greatest_info) {                                         \
      GREATEST_RAW_MEMCPY(&greatest_info, sizeof(greatest_info), next_info,    \
                          sizeof(*next_info));                                 \
    }                                                                          \
    greatest_active_context_slot = next_info;                                  \
    *out_prev = prev;                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }

/** @brief Internal implementation chunk 33 for GREATEST_MAIN_DEFS. */
#define GREATEST_MAIN_DEFS_33_()                                               \
  NO_DISCARD greatest_err_t greatest_lock_acquire(void) {                      \
    unsigned long spins = 0UL;                                                 \
    for (spins = 0UL; spins < (unsigned long)GREATEST_LOCK_MAX_SPINS;          \
         spins++) {                                                            \
      long prev = 1L;                                                          \
      GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 1L, prev);                 \
      if (prev == 0L) {                                                        \
        return GREATEST_ERR_SUCCESS;                                           \
      }                                                                        \
    }                                                                          \
    return GREATEST_ERR_BAD_STATE;                                             \
  }                                                                            \
  NO_DISCARD greatest_err_t greatest_lock_release(void) {                      \
    long prev = 0L;                                                            \
    GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 0L, prev);                   \
    if (prev == 0L) {                                                          \
      return GREATEST_ERR_BAD_STATE;                                           \
    }                                                                          \
    return GREATEST_ERR_SUCCESS;                                               \
  }                                                                            \
  greatest_type_info greatest_type_info_string = {                             \
      greatest_string_equal_cb,                                                \
      greatest_string_printf_cb,                                               \
  };                                                                           \
  greatest_type_info greatest_type_info_memory = {                             \
      greatest_memory_equal_cb,                                                \
      greatest_memory_printf_cb,                                               \
  };                                                                           \
  greatest_run_info greatest_info

/** @brief Include greatest runner definitions in the main test file. */
#define GREATEST_MAIN_DEFS()                                                   \
  GREATEST_MAIN_DEFS_1_()                                                      \
  GREATEST_MAIN_DEFS_2_()                                                      \
  GREATEST_MAIN_DEFS_3_()                                                      \
  GREATEST_MAIN_DEFS_4_()                                                      \
  GREATEST_MAIN_DEFS_5_()                                                      \
  GREATEST_MAIN_DEFS_6_()                                                      \
  GREATEST_MAIN_DEFS_7_()                                                      \
  GREATEST_MAIN_DEFS_8_()                                                      \
  GREATEST_MAIN_DEFS_9_()                                                      \
  GREATEST_MAIN_DEFS_10_()                                                     \
  GREATEST_MAIN_DEFS_11_()                                                     \
  GREATEST_MAIN_DEFS_12_()                                                     \
  GREATEST_MAIN_DEFS_13_()                                                     \
  GREATEST_MAIN_DEFS_14_()                                                     \
  GREATEST_MAIN_DEFS_15_()                                                     \
  GREATEST_MAIN_DEFS_16_()                                                     \
  GREATEST_MAIN_DEFS_17_()                                                     \
  GREATEST_MAIN_DEFS_18_()                                                     \
  GREATEST_MAIN_DEFS_19_()                                                     \
  GREATEST_MAIN_DEFS_20_()                                                     \
  GREATEST_MAIN_DEFS_21_()                                                     \
  GREATEST_MAIN_DEFS_22_()                                                     \
  GREATEST_MAIN_DEFS_23_()                                                     \
  GREATEST_MAIN_DEFS_24_()                                                     \
  GREATEST_MAIN_DEFS_25_()                                                     \
  GREATEST_MAIN_DEFS_26_()                                                     \
  GREATEST_MAIN_DEFS_27_()                                                     \
  GREATEST_MAIN_DEFS_28_()                                                     \
  GREATEST_MAIN_DEFS_29_()                                                     \
  GREATEST_MAIN_DEFS_30_()                                                     \
  GREATEST_MAIN_DEFS_31_()                                                     \
  GREATEST_MAIN_DEFS_32_()                                                     \
  GREATEST_MAIN_DEFS_33_()

#endif /* GREATEST_IMPLEMENTATION */

#if defined(_MSC_VER) && _MSC_VER >= 1400 && defined(_DEBUG)
/** @brief Disable modal CRT assertion/error dialogs in debug MSVC CRT builds.
 */
#define GREATEST_DISABLE_CRT_DIALOGS()                                         \
  do {                                                                         \
    _CrtSetReportMode(_CRT_ASSERT, 0);                                         \
    _CrtSetReportMode(_CRT_ERROR, 0);                                          \
    _CrtSetReportMode(_CRT_WARN, 0);                                           \
  } while (GREATEST_WHILE_0)
#else
/** @brief No-op CRT dialog macro when not using debug MSVC CRT. */
#define GREATEST_DISABLE_CRT_DIALOGS()                                         \
  do {                                                                         \
  } while (GREATEST_WHILE_0)
#endif

/** @brief Handle command-line arguments, etc. */
#define GREATEST_MAIN_BEGIN()                                                  \
  do {                                                                         \
    greatest_err_t greatest_opt_rc = GREATEST_ERR_SUCCESS;                     \
    GREATEST_DISABLE_CRT_DIALOGS();                                            \
    GREATEST_INIT();                                                           \
    greatest_opt_rc = greatest_apply_env();                                    \
    if (greatest_opt_rc == GREATEST_ERR_SUCCESS) {                             \
      greatest_opt_rc = greatest_parse_options(argc, argv);                    \
    }                                                                          \
    if (greatest_opt_rc != GREATEST_ERR_SUCCESS) {                             \
      GREATEST_FPRINTF(GREATEST_STDERR,                                        \
                       "greatest_parse_options failed: " GREATEST_INT_FMT      \
                       "\n",                                                   \
                       (int)greatest_opt_rc);                                  \
      GREATEST_EXIT(EXIT_FAILURE);                                             \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/** @brief Report results, exit with exit status based on results. */
#define GREATEST_MAIN_END()                                                    \
  return ((greatest_print_report() == GREATEST_ERR_SUCCESS &&                  \
           greatest_all_passed(&greatest_info.all_passed) ==                   \
               GREATEST_ERR_SUCCESS &&                                         \
           greatest_info.all_passed)                                           \
              ? EXIT_SUCCESS                                                   \
              : EXIT_FAILURE)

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
/** @brief Shorthand alias for GREATEST_RUN_TEST_WITH_SUFFIX. */
#define RUN_TEST_WITH_SUFFIX GREATEST_RUN_TEST_WITH_SUFFIX
/** @brief Shorthand alias for GREATEST_RUN_TABLE. */
#define RUN_TABLE GREATEST_RUN_TABLE
/** @brief Shorthand alias for GREATEST_RUN_SUITE. */
#define RUN_SUITE GREATEST_RUN_SUITE
/** @brief Shorthand alias for GREATEST_RUN_OOM_TEST. */
#define RUN_OOM_TEST GREATEST_RUN_OOM_TEST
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
/** @brief Shorthand alias for GREATEST_SET_SUITE_SETUP_CB. */
#define SET_SUITE_SETUP GREATEST_SET_SUITE_SETUP_CB
/** @brief Shorthand alias for GREATEST_SET_SUITE_TEARDOWN_CB. */
#define SET_SUITE_TEARDOWN GREATEST_SET_SUITE_TEARDOWN_CB
/** @brief Shorthand alias for GREATEST_DEFER. */
#define DEFER GREATEST_DEFER
/** @brief Shorthand alias for GREATEST_DEFER_FREE. */
#define DEFER_FREE GREATEST_DEFER_FREE
/** @brief Shorthand alias for GREATEST_DEFER_CB. */
#define DEFER_CB GREATEST_DEFER_CB
/** @brief Shorthand alias for GREATEST_SETUP_CB. */
#define SETUP_CB GREATEST_SETUP_CB
/** @brief Shorthand alias for GREATEST_SETUP_CB_ARG. */
#define SETUP_CB_ARG GREATEST_SETUP_CB_ARG
/** @brief Shorthand alias for GREATEST_TEARDOWN_CB. */
#define TEARDOWN_CB GREATEST_TEARDOWN_CB
/** @brief Shorthand alias for GREATEST_TEARDOWN_CB_ARG. */
#define TEARDOWN_CB_ARG GREATEST_TEARDOWN_CB_ARG
/** @brief Shorthand alias for GREATEST_SUITE_SETUP_CB. */
#define SUITE_SETUP_CB GREATEST_SUITE_SETUP_CB
/** @brief Shorthand alias for GREATEST_SUITE_SETUP_CB_ARG. */
#define SUITE_SETUP_CB_ARG GREATEST_SUITE_SETUP_CB_ARG
/** @brief Shorthand alias for GREATEST_SUITE_TEARDOWN_CB. */
#define SUITE_TEARDOWN_CB GREATEST_SUITE_TEARDOWN_CB
/** @brief Shorthand alias for GREATEST_SUITE_TEARDOWN_CB_ARG. */
#define SUITE_TEARDOWN_CB_ARG GREATEST_SUITE_TEARDOWN_CB_ARG
/** @brief Shorthand alias for GREATEST_ENUM_STR_CB. */
#define ENUM_STR_CB GREATEST_ENUM_STR_CB
/** @brief Shorthand alias for GREATEST_EQUAL_CB. */
#define EQUAL_CB GREATEST_EQUAL_CB
/** @brief Shorthand alias for GREATEST_EQUAL_CB_UDATA. */
#define EQUAL_CB_UDATA GREATEST_EQUAL_CB_UDATA
/** @brief Shorthand alias for GREATEST_PRINTF_CB. */
#define PRINTF_CB GREATEST_PRINTF_CB
/** @brief Shorthand alias for GREATEST_PRINTF_CB_UDATA. */
#define PRINTF_CB_UDATA GREATEST_PRINTF_CB_UDATA
/** @brief Shorthand alias for GREATEST_SUITE_TRY. */
#define SUITE_TRY GREATEST_SUITE_TRY
/** @brief Shorthand alias for GREATEST_SUITE_FAIL. */
#define SUITE_FAIL GREATEST_SUITE_FAIL
/** @brief Shorthand alias for GREATEST_CB_TRY. */
#define CB_TRY GREATEST_CB_TRY
/** @brief Shorthand alias for GREATEST_TRY. */
#define TRY GREATEST_TRY
/** @brief Shorthand alias for GREATEST_GET_REPORT. */
#define GET_REPORT GREATEST_GET_REPORT
/** @brief Shorthand alias for GREATEST_ALL_PASSED. */
#define ALL_PASSED GREATEST_ALL_PASSED
/** @brief Shorthand alias for GREATEST_GET_VERBOSITY. */
#define GET_VERBOSITY GREATEST_GET_VERBOSITY
/** @brief Shorthand alias for GREATEST_SET_SUITE_FILTER. */
#define SET_SUITE_FILTER GREATEST_SET_SUITE_FILTER
/** @brief Shorthand alias for GREATEST_SET_TEST_FILTER. */
#define SET_TEST_FILTER GREATEST_SET_TEST_FILTER
/** @brief Shorthand alias for GREATEST_SET_TEST_EXCLUDE. */
#define SET_TEST_EXCLUDE GREATEST_SET_TEST_EXCLUDE
/** @brief Shorthand alias for GREATEST_SET_GTEST_FILTER. */
#define SET_GTEST_FILTER GREATEST_SET_GTEST_FILTER
/** @brief Shorthand alias for GREATEST_SET_EXACT_NAME_MATCH. */
#define SET_EXACT_NAME_MATCH GREATEST_SET_EXACT_NAME_MATCH
/** @brief Shorthand alias for GREATEST_STOP_AT_FIRST_FAIL. */
#define STOP_AT_FIRST_FAIL GREATEST_STOP_AT_FIRST_FAIL
/** @brief Shorthand alias for GREATEST_ENABLE_ABORT_ON_FAIL. */
#define ENABLE_ABORT_ON_FAIL GREATEST_ENABLE_ABORT_ON_FAIL
/** @brief Shorthand alias for GREATEST_SET_LIST_ONLY. */
#define SET_LIST_ONLY GREATEST_SET_LIST_ONLY
/** @brief Shorthand alias for GREATEST_SET_VERBOSITY. */
#define SET_VERBOSITY GREATEST_SET_VERBOSITY
/** @brief Shorthand alias for GREATEST_SET_FLAG. */
#define SET_FLAG GREATEST_SET_FLAG
/** @brief Shorthand alias for GREATEST_SET_TEST_SUFFIX. */
#define SET_TEST_SUFFIX GREATEST_SET_TEST_SUFFIX
/** @brief Shorthand alias for GREATEST_SET_UPDATE_SNAPSHOTS. */
#define SET_UPDATE_SNAPSHOTS GREATEST_SET_UPDATE_SNAPSHOTS
/** @brief Shorthand alias for GREATEST_SET_OUTPUT_FORMAT. */
#define SET_OUTPUT_FORMAT GREATEST_SET_OUTPUT_FORMAT
/** @brief Shorthand alias for GREATEST_OPEN_REPORT_FILE. */
#define OPEN_REPORT_FILE GREATEST_OPEN_REPORT_FILE
/** @brief Shorthand alias for GREATEST_CLOSE_REPORT_FILE. */
#define CLOSE_REPORT_FILE GREATEST_CLOSE_REPORT_FILE
/** @brief Shorthand alias for GREATEST_APPLY_ENV. */
#define APPLY_ENV GREATEST_APPLY_ENV
/** @brief Shorthand alias for GREATEST_OOM_RESET. */
#define OOM_RESET GREATEST_OOM_RESET
/** @brief Shorthand alias for GREATEST_OOM_FAIL_AFTER. */
#define OOM_FAIL_AFTER GREATEST_OOM_FAIL_AFTER
/** @brief Shorthand alias for GREATEST_OOM_FAIL_EVERY. */
#define OOM_FAIL_EVERY GREATEST_OOM_FAIL_EVERY
/** @brief Shorthand alias for GREATEST_OOM_SET_MAX_SINGLE. */
#define OOM_SET_MAX_SINGLE GREATEST_OOM_SET_MAX_SINGLE
/** @brief Shorthand alias for GREATEST_OOM_SET_BUDGET. */
#define OOM_SET_BUDGET GREATEST_OOM_SET_BUDGET
/** @brief Shorthand alias for GREATEST_OOM_GET_ALLOCATOR. */
#define OOM_GET_ALLOCATOR GREATEST_OOM_GET_ALLOCATOR
/** @brief Shorthand alias for GREATEST_OOM_ALLOC. */
#define OOM_ALLOC GREATEST_OOM_ALLOC
/** @brief Shorthand alias for GREATEST_OOM_CALLOC. */
#define OOM_CALLOC GREATEST_OOM_CALLOC
/** @brief Shorthand alias for GREATEST_OOM_REALLOC. */
#define OOM_REALLOC GREATEST_OOM_REALLOC
/** @brief Shorthand alias for GREATEST_OOM_FREE. */
#define OOM_FREE GREATEST_OOM_FREE
/** @brief Shorthand alias for GREATEST_SPY_INIT. */
#define SPY_INIT GREATEST_SPY_INIT
/** @brief Shorthand alias for GREATEST_SPY_CLEAR. */
#define SPY_CLEAR GREATEST_SPY_CLEAR
/** @brief Shorthand alias for GREATEST_SPY_RECORD. */
#define SPY_RECORD GREATEST_SPY_RECORD
/** @brief Shorthand alias for GREATEST_VCLOCK_INIT. */
#define VCLOCK_INIT GREATEST_VCLOCK_INIT
/** @brief Shorthand alias for GREATEST_VCLOCK_ADVANCE_MS. */
#define VCLOCK_ADVANCE_MS GREATEST_VCLOCK_ADVANCE_MS
/** @brief Shorthand alias for GREATEST_VCLOCK_ADVANCE_US. */
#define VCLOCK_ADVANCE_US GREATEST_VCLOCK_ADVANCE_US
/** @brief Shorthand alias for GREATEST_VCLOCK_NOW_MS. */
#define VCLOCK_NOW_MS GREATEST_VCLOCK_NOW_MS
/** @brief Shorthand alias for GREATEST_MOCK_STREAM_INIT. */
#define MOCK_STREAM_INIT GREATEST_MOCK_STREAM_INIT
/** @brief Shorthand alias for GREATEST_MOCK_STREAM_SET_CHUNKING. */
#define MOCK_STREAM_SET_CHUNKING GREATEST_MOCK_STREAM_SET_CHUNKING
/** @brief Shorthand alias for GREATEST_MOCK_STREAM_INJECT_FAULT. */
#define MOCK_STREAM_INJECT_FAULT GREATEST_MOCK_STREAM_INJECT_FAULT
/** @brief Shorthand alias for GREATEST_MOCK_STREAM_READ. */
#define MOCK_STREAM_READ GREATEST_MOCK_STREAM_READ
/** @brief Shorthand alias for GREATEST_MOCK_STREAM_WRITE. */
#define MOCK_STREAM_WRITE GREATEST_MOCK_STREAM_WRITE
/** @brief Shorthand alias for GREATEST_EMIT_DART_INT. */
#define EMIT_DART_INT GREATEST_EMIT_DART_INT
/** @brief Shorthand alias for GREATEST_EMIT_DART_FLOAT. */
#define EMIT_DART_FLOAT GREATEST_EMIT_DART_FLOAT
/** @brief Shorthand alias for GREATEST_EMIT_DART_TEXT. */
#define EMIT_DART_TEXT GREATEST_EMIT_DART_TEXT
/** @brief Shorthand alias for GREATEST_SCOPED_TRACE_BEGIN. */
#define SCOPED_TRACE_BEGIN GREATEST_SCOPED_TRACE_BEGIN
/** @brief Shorthand alias for GREATEST_SCOPED_TRACE_END. */
#define SCOPED_TRACE_END GREATEST_SCOPED_TRACE_END
/** @brief Shorthand alias for GREATEST_SKIP_IF. */
#define SKIP_IF GREATEST_SKIP_IF
/** @brief Shorthand alias for GREATEST_EXPECT. */
#define EXPECT GREATEST_EXPECT
/** @brief Shorthand alias for GREATEST_EXPECTm. */
#define EXPECTm GREATEST_EXPECTm
/** @brief Shorthand alias for GREATEST_EXPECT_FALSE. */
#define EXPECT_FALSE GREATEST_EXPECT_FALSE
/** @brief Shorthand alias for GREATEST_EXPECT_FALSEm. */
#define EXPECT_FALSEm GREATEST_EXPECT_FALSEm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ. */
#define EXPECT_EQ GREATEST_EXPECT_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_EQm. */
#define EXPECT_EQm GREATEST_EXPECT_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_NEQ. */
#define EXPECT_NEQ GREATEST_EXPECT_NEQ
/** @brief Shorthand alias for GREATEST_EXPECT_NEQm. */
#define EXPECT_NEQm GREATEST_EXPECT_NEQm
/** @brief Shorthand alias for GREATEST_EXPECT_GT. */
#define EXPECT_GT GREATEST_EXPECT_GT
/** @brief Shorthand alias for GREATEST_EXPECT_GTm. */
#define EXPECT_GTm GREATEST_EXPECT_GTm
/** @brief Shorthand alias for GREATEST_EXPECT_GTE. */
#define EXPECT_GTE GREATEST_EXPECT_GTE
/** @brief Shorthand alias for GREATEST_EXPECT_GTEm. */
#define EXPECT_GTEm GREATEST_EXPECT_GTEm
/** @brief Shorthand alias for GREATEST_EXPECT_LT. */
#define EXPECT_LT GREATEST_EXPECT_LT
/** @brief Shorthand alias for GREATEST_EXPECT_LTm. */
#define EXPECT_LTm GREATEST_EXPECT_LTm
/** @brief Shorthand alias for GREATEST_EXPECT_LTE. */
#define EXPECT_LTE GREATEST_EXPECT_LTE
/** @brief Shorthand alias for GREATEST_EXPECT_LTEm. */
#define EXPECT_LTEm GREATEST_EXPECT_LTEm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_FMT. */
#define EXPECT_EQ_FMT GREATEST_EXPECT_EQ_FMT
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_FMTm. */
#define EXPECT_EQ_FMTm GREATEST_EXPECT_EQ_FMTm
/** @brief Shorthand alias for GREATEST_EXPECT_IN_RANGE. */
#define EXPECT_IN_RANGE GREATEST_EXPECT_IN_RANGE
/** @brief Shorthand alias for GREATEST_EXPECT_IN_RANGEm. */
#define EXPECT_IN_RANGEm GREATEST_EXPECT_IN_RANGEm
/** @brief Shorthand alias for GREATEST_EXPECT_EQUAL_T. */
#define EXPECT_EQUAL_T GREATEST_EXPECT_EQUAL_T
/** @brief Shorthand alias for GREATEST_EXPECT_EQUAL_Tm. */
#define EXPECT_EQUAL_Tm GREATEST_EXPECT_EQUAL_Tm
/** @brief Shorthand alias for GREATEST_EXPECT_STR_EQ. */
#define EXPECT_STR_EQ GREATEST_EXPECT_STR_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_STR_EQm. */
#define EXPECT_STR_EQm GREATEST_EXPECT_STR_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_STRN_EQ. */
#define EXPECT_STRN_EQ GREATEST_EXPECT_STRN_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_STRN_EQm. */
#define EXPECT_STRN_EQm GREATEST_EXPECT_STRN_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_MEM_EQ. */
#define EXPECT_MEM_EQ GREATEST_EXPECT_MEM_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_MEM_EQm. */
#define EXPECT_MEM_EQm GREATEST_EXPECT_MEM_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_ENUM_EQ. */
#define EXPECT_ENUM_EQ GREATEST_EXPECT_ENUM_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_ENUM_EQm. */
#define EXPECT_ENUM_EQm GREATEST_EXPECT_ENUM_EQm
/** @brief Shorthand alias for GREATEST_CHECK_CALL. */
#define CHECK_CALL GREATEST_CHECK_CALL
/** @brief Shorthand alias for GREATEST_SHUFFLE_TESTS. */
#define SHUFFLE_TESTS GREATEST_SHUFFLE_TESTS
/** @brief Shorthand alias for GREATEST_SHUFFLE_SUITES. */
#define SHUFFLE_SUITES GREATEST_SHUFFLE_SUITES
/** @brief Shorthand alias for GREATEST_TRACK_ALLOC. */
#define TRACK_ALLOC GREATEST_TRACK_ALLOC
/** @brief Shorthand alias for GREATEST_TRACK_CALLOC. */
#define TRACK_CALLOC GREATEST_TRACK_CALLOC
/** @brief Shorthand alias for GREATEST_TRACK_REALLOC. */
#define TRACK_REALLOC GREATEST_TRACK_REALLOC
/** @brief Shorthand alias for GREATEST_TRACK_FREE. */
#define TRACK_FREE GREATEST_TRACK_FREE
/** @brief Shorthand alias for GREATEST_ASSERT_NO_LEAKS. */
#define ASSERT_NO_LEAKS GREATEST_ASSERT_NO_LEAKS
/** @brief Shorthand alias for GREATEST_ASSERT_NO_LEAKSm. */
#define ASSERT_NO_LEAKSm GREATEST_ASSERT_NO_LEAKSm
/** @brief Shorthand alias for GREATEST_ASSERT_MAX_ALLOCS. */
#define ASSERT_MAX_ALLOCS GREATEST_ASSERT_MAX_ALLOCS
/** @brief Shorthand alias for GREATEST_ASSERT_MAX_ALLOCSm. */
#define ASSERT_MAX_ALLOCSm GREATEST_ASSERT_MAX_ALLOCSm
/** @brief Shorthand alias for GREATEST_ASSERT_ZERO_ALLOCS. */
#define ASSERT_ZERO_ALLOCS GREATEST_ASSERT_ZERO_ALLOCS
/** @brief Shorthand alias for GREATEST_ASSERT_MAX_PEAK_BYTES. */
#define ASSERT_MAX_PEAK_BYTES GREATEST_ASSERT_MAX_PEAK_BYTES
/** @brief Shorthand alias for GREATEST_ASSERT_MAX_PEAK_BYTESm. */
#define ASSERT_MAX_PEAK_BYTESm GREATEST_ASSERT_MAX_PEAK_BYTESm
/** @brief Shorthand alias for GREATEST_ASSERT_OOM_SWEEP. */
#define ASSERT_OOM_SWEEP GREATEST_ASSERT_OOM_SWEEP
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_INT. */
#define ASSERT_EQ_INT GREATEST_ASSERT_EQ_INT
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_INTm. */
#define ASSERT_EQ_INTm GREATEST_ASSERT_EQ_INTm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_UINT. */
#define ASSERT_EQ_UINT GREATEST_ASSERT_EQ_UINT
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_UINTm. */
#define ASSERT_EQ_UINTm GREATEST_ASSERT_EQ_UINTm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_LONG. */
#define ASSERT_EQ_LONG GREATEST_ASSERT_EQ_LONG
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_LONGm. */
#define ASSERT_EQ_LONGm GREATEST_ASSERT_EQ_LONGm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_ULONG. */
#define ASSERT_EQ_ULONG GREATEST_ASSERT_EQ_ULONG
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_ULONGm. */
#define ASSERT_EQ_ULONGm GREATEST_ASSERT_EQ_ULONGm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_I64. */
#define ASSERT_EQ_I64 GREATEST_ASSERT_EQ_I64
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_I64m. */
#define ASSERT_EQ_I64m GREATEST_ASSERT_EQ_I64m
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_U64. */
#define ASSERT_EQ_U64 GREATEST_ASSERT_EQ_U64
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_U64m. */
#define ASSERT_EQ_U64m GREATEST_ASSERT_EQ_U64m
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_SIZE. */
#define ASSERT_EQ_SIZE GREATEST_ASSERT_EQ_SIZE
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_SIZEm. */
#define ASSERT_EQ_SIZEm GREATEST_ASSERT_EQ_SIZEm
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_PTR. */
#define ASSERT_EQ_PTR GREATEST_ASSERT_EQ_PTR
/** @brief Shorthand alias for GREATEST_ASSERT_EQ_PTRm. */
#define ASSERT_EQ_PTRm GREATEST_ASSERT_EQ_PTRm
/** @brief Shorthand alias for GREATEST_ASSERT_NULL. */
#define ASSERT_NULL GREATEST_ASSERT_NULL
/** @brief Shorthand alias for GREATEST_ASSERT_NULLm. */
#define ASSERT_NULLm GREATEST_ASSERT_NULLm
/** @brief Shorthand alias for GREATEST_ASSERT_NOT_NULL. */
#define ASSERT_NOT_NULL GREATEST_ASSERT_NOT_NULL
/** @brief Shorthand alias for GREATEST_ASSERT_NOT_NULLm. */
#define ASSERT_NOT_NULLm GREATEST_ASSERT_NOT_NULLm
/** @brief Shorthand alias for GREATEST_ASSERT_OK. */
#define ASSERT_OK GREATEST_ASSERT_OK
/** @brief Shorthand alias for GREATEST_ASSERT_OKm. */
#define ASSERT_OKm GREATEST_ASSERT_OKm
/** @brief Shorthand alias for GREATEST_ASSERT_FINITE. */
#define ASSERT_FINITE GREATEST_ASSERT_FINITE
/** @brief Shorthand alias for GREATEST_ASSERT_FINITEm. */
#define ASSERT_FINITEm GREATEST_ASSERT_FINITEm
/** @brief Shorthand alias for GREATEST_ASSERT_NAN. */
#define ASSERT_NAN GREATEST_ASSERT_NAN
/** @brief Shorthand alias for GREATEST_ASSERT_NANm. */
#define ASSERT_NANm GREATEST_ASSERT_NANm
/** @brief Shorthand alias for GREATEST_ASSERT_RECT_IN_RANGE. */
#define ASSERT_RECT_IN_RANGE GREATEST_ASSERT_RECT_IN_RANGE
/** @brief Shorthand alias for GREATEST_ASSERT_RECT_IN_RANGEm. */
#define ASSERT_RECT_IN_RANGEm GREATEST_ASSERT_RECT_IN_RANGEm
/** @brief Shorthand alias for GREATEST_ASSERT_SPAN_EQ. */
#define ASSERT_SPAN_EQ GREATEST_ASSERT_SPAN_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_SPAN_EQm. */
#define ASSERT_SPAN_EQm GREATEST_ASSERT_SPAN_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_SPAN_CASE_EQ. */
#define ASSERT_SPAN_CASE_EQ GREATEST_ASSERT_SPAN_CASE_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_SPAN_CASE_EQm. */
#define ASSERT_SPAN_CASE_EQm GREATEST_ASSERT_SPAN_CASE_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_STR_SPAN_EQ. */
#define ASSERT_STR_SPAN_EQ GREATEST_ASSERT_STR_SPAN_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_STR_SPAN_EQm. */
#define ASSERT_STR_SPAN_EQm GREATEST_ASSERT_STR_SPAN_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_STRCASE_EQ. */
#define ASSERT_STRCASE_EQ GREATEST_ASSERT_STRCASE_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_STRCASE_EQm. */
#define ASSERT_STRCASE_EQm GREATEST_ASSERT_STRCASE_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_STR_CONTAINS. */
#define ASSERT_STR_CONTAINS GREATEST_ASSERT_STR_CONTAINS
/** @brief Shorthand alias for GREATEST_ASSERT_STR_CONTAINSm. */
#define ASSERT_STR_CONTAINSm GREATEST_ASSERT_STR_CONTAINSm
/** @brief Shorthand alias for GREATEST_ASSERT_STR_PREFIX. */
#define ASSERT_STR_PREFIX GREATEST_ASSERT_STR_PREFIX
/** @brief Shorthand alias for GREATEST_ASSERT_STR_PREFIXm. */
#define ASSERT_STR_PREFIXm GREATEST_ASSERT_STR_PREFIXm
/** @brief Shorthand alias for GREATEST_ASSERT_STR_SUFFIX. */
#define ASSERT_STR_SUFFIX GREATEST_ASSERT_STR_SUFFIX
/** @brief Shorthand alias for GREATEST_ASSERT_STR_SUFFIXm. */
#define ASSERT_STR_SUFFIXm GREATEST_ASSERT_STR_SUFFIXm
/** @brief Shorthand alias for GREATEST_ASSERT_TEXT_EQ. */
#define ASSERT_TEXT_EQ GREATEST_ASSERT_TEXT_EQ
/** @brief Shorthand alias for GREATEST_ASSERT_TEXT_EQm. */
#define ASSERT_TEXT_EQm GREATEST_ASSERT_TEXT_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_INT. */
#define EXPECT_EQ_INT GREATEST_EXPECT_EQ_INT
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_INTm. */
#define EXPECT_EQ_INTm GREATEST_EXPECT_EQ_INTm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_UINT. */
#define EXPECT_EQ_UINT GREATEST_EXPECT_EQ_UINT
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_UINTm. */
#define EXPECT_EQ_UINTm GREATEST_EXPECT_EQ_UINTm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_LONG. */
#define EXPECT_EQ_LONG GREATEST_EXPECT_EQ_LONG
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_LONGm. */
#define EXPECT_EQ_LONGm GREATEST_EXPECT_EQ_LONGm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_ULONG. */
#define EXPECT_EQ_ULONG GREATEST_EXPECT_EQ_ULONG
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_ULONGm. */
#define EXPECT_EQ_ULONGm GREATEST_EXPECT_EQ_ULONGm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_I64. */
#define EXPECT_EQ_I64 GREATEST_EXPECT_EQ_I64
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_I64m. */
#define EXPECT_EQ_I64m GREATEST_EXPECT_EQ_I64m
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_U64. */
#define EXPECT_EQ_U64 GREATEST_EXPECT_EQ_U64
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_U64m. */
#define EXPECT_EQ_U64m GREATEST_EXPECT_EQ_U64m
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_SIZE. */
#define EXPECT_EQ_SIZE GREATEST_EXPECT_EQ_SIZE
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_SIZEm. */
#define EXPECT_EQ_SIZEm GREATEST_EXPECT_EQ_SIZEm
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_PTR. */
#define EXPECT_EQ_PTR GREATEST_EXPECT_EQ_PTR
/** @brief Shorthand alias for GREATEST_EXPECT_EQ_PTRm. */
#define EXPECT_EQ_PTRm GREATEST_EXPECT_EQ_PTRm
/** @brief Shorthand alias for GREATEST_EXPECT_NULL. */
#define EXPECT_NULL GREATEST_EXPECT_NULL
/** @brief Shorthand alias for GREATEST_EXPECT_NULLm. */
#define EXPECT_NULLm GREATEST_EXPECT_NULLm
/** @brief Shorthand alias for GREATEST_EXPECT_NOT_NULL. */
#define EXPECT_NOT_NULL GREATEST_EXPECT_NOT_NULL
/** @brief Shorthand alias for GREATEST_EXPECT_NOT_NULLm. */
#define EXPECT_NOT_NULLm GREATEST_EXPECT_NOT_NULLm
/** @brief Shorthand alias for GREATEST_EXPECT_OK. */
#define EXPECT_OK GREATEST_EXPECT_OK
/** @brief Shorthand alias for GREATEST_EXPECT_OKm. */
#define EXPECT_OKm GREATEST_EXPECT_OKm
/** @brief Shorthand alias for GREATEST_EXPECT_FINITE. */
#define EXPECT_FINITE GREATEST_EXPECT_FINITE
/** @brief Shorthand alias for GREATEST_EXPECT_FINITEm. */
#define EXPECT_FINITEm GREATEST_EXPECT_FINITEm
/** @brief Shorthand alias for GREATEST_EXPECT_NAN. */
#define EXPECT_NAN GREATEST_EXPECT_NAN
/** @brief Shorthand alias for GREATEST_EXPECT_NANm. */
#define EXPECT_NANm GREATEST_EXPECT_NANm
/** @brief Shorthand alias for GREATEST_EXPECT_RECT_IN_RANGE. */
#define EXPECT_RECT_IN_RANGE GREATEST_EXPECT_RECT_IN_RANGE
/** @brief Shorthand alias for GREATEST_EXPECT_RECT_IN_RANGEm. */
#define EXPECT_RECT_IN_RANGEm GREATEST_EXPECT_RECT_IN_RANGEm
/** @brief Shorthand alias for GREATEST_EXPECT_SPAN_EQ. */
#define EXPECT_SPAN_EQ GREATEST_EXPECT_SPAN_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_SPAN_EQm. */
#define EXPECT_SPAN_EQm GREATEST_EXPECT_SPAN_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_SPAN_CASE_EQ. */
#define EXPECT_SPAN_CASE_EQ GREATEST_EXPECT_SPAN_CASE_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_SPAN_CASE_EQm. */
#define EXPECT_SPAN_CASE_EQm GREATEST_EXPECT_SPAN_CASE_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_STR_SPAN_EQ. */
#define EXPECT_STR_SPAN_EQ GREATEST_EXPECT_STR_SPAN_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_STR_SPAN_EQm. */
#define EXPECT_STR_SPAN_EQm GREATEST_EXPECT_STR_SPAN_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_STRCASE_EQ. */
#define EXPECT_STRCASE_EQ GREATEST_EXPECT_STRCASE_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_STRCASE_EQm. */
#define EXPECT_STRCASE_EQm GREATEST_EXPECT_STRCASE_EQm
/** @brief Shorthand alias for GREATEST_EXPECT_STR_CONTAINS. */
#define EXPECT_STR_CONTAINS GREATEST_EXPECT_STR_CONTAINS
/** @brief Shorthand alias for GREATEST_EXPECT_STR_CONTAINSm. */
#define EXPECT_STR_CONTAINSm GREATEST_EXPECT_STR_CONTAINSm
/** @brief Shorthand alias for GREATEST_EXPECT_STR_PREFIX. */
#define EXPECT_STR_PREFIX GREATEST_EXPECT_STR_PREFIX
/** @brief Shorthand alias for GREATEST_EXPECT_STR_PREFIXm. */
#define EXPECT_STR_PREFIXm GREATEST_EXPECT_STR_PREFIXm
/** @brief Shorthand alias for GREATEST_EXPECT_STR_SUFFIX. */
#define EXPECT_STR_SUFFIX GREATEST_EXPECT_STR_SUFFIX
/** @brief Shorthand alias for GREATEST_EXPECT_STR_SUFFIXm. */
#define EXPECT_STR_SUFFIXm GREATEST_EXPECT_STR_SUFFIXm
/** @brief Shorthand alias for GREATEST_EXPECT_TEXT_EQ. */
#define EXPECT_TEXT_EQ GREATEST_EXPECT_TEXT_EQ
/** @brief Shorthand alias for GREATEST_EXPECT_TEXT_EQm. */
#define EXPECT_TEXT_EQm GREATEST_EXPECT_TEXT_EQm
/** @brief Shorthand alias for GREATEST_ASSERT_SPY_SEQ. */
#define ASSERT_SPY_SEQ GREATEST_ASSERT_SPY_SEQ
/** @brief Shorthand alias for GREATEST_ASSERT_SPY_SEQm. */
#define ASSERT_SPY_SEQm GREATEST_ASSERT_SPY_SEQm
/** @brief Shorthand alias for GREATEST_ASSERT_SPY_CSV. */
#define ASSERT_SPY_CSV GREATEST_ASSERT_SPY_CSV
/** @brief Shorthand alias for GREATEST_ASSERT_SPY_CSVm. */
#define ASSERT_SPY_CSVm GREATEST_ASSERT_SPY_CSVm
/** @brief Shorthand alias for GREATEST_EXPECT_SPY_SEQ. */
#define EXPECT_SPY_SEQ GREATEST_EXPECT_SPY_SEQ
/** @brief Shorthand alias for GREATEST_EXPECT_SPY_SEQm. */
#define EXPECT_SPY_SEQm GREATEST_EXPECT_SPY_SEQm
/** @brief Shorthand alias for GREATEST_EXPECT_SPY_CSV. */
#define EXPECT_SPY_CSV GREATEST_EXPECT_SPY_CSV
/** @brief Shorthand alias for GREATEST_EXPECT_SPY_CSVm. */
#define EXPECT_SPY_CSVm GREATEST_EXPECT_SPY_CSVm
/** @brief Shorthand alias for GREATEST_ASSERT_COMPLETED_WITHIN_MS. */
#define ASSERT_COMPLETED_WITHIN_MS GREATEST_ASSERT_COMPLETED_WITHIN_MS
/** @brief Shorthand alias for GREATEST_ASSERT_COMPLETED_WITHIN_MSm. */
#define ASSERT_COMPLETED_WITHIN_MSm GREATEST_ASSERT_COMPLETED_WITHIN_MSm
/** @brief Shorthand alias for GREATEST_EXPECT_COMPLETED_WITHIN_MS. */
#define EXPECT_COMPLETED_WITHIN_MS GREATEST_EXPECT_COMPLETED_WITHIN_MS
/** @brief Shorthand alias for GREATEST_EXPECT_COMPLETED_WITHIN_MSm. */
#define EXPECT_COMPLETED_WITHIN_MSm GREATEST_EXPECT_COMPLETED_WITHIN_MSm

#if GREATEST_USE_SNAPSHOTS
/** @brief Shorthand alias for GREATEST_ASSERT_SNAPSHOT_TEXT. */
#define ASSERT_SNAPSHOT_TEXT GREATEST_ASSERT_SNAPSHOT_TEXT
/** @brief Shorthand alias for GREATEST_ASSERT_SNAPSHOT_TEXTm. */
#define ASSERT_SNAPSHOT_TEXTm GREATEST_ASSERT_SNAPSHOT_TEXTm
/** @brief Shorthand alias for GREATEST_ASSERT_SNAPSHOT_BIN. */
#define ASSERT_SNAPSHOT_BIN GREATEST_ASSERT_SNAPSHOT_BIN
/** @brief Shorthand alias for GREATEST_ASSERT_SNAPSHOT_BINm. */
#define ASSERT_SNAPSHOT_BINm GREATEST_ASSERT_SNAPSHOT_BINm
/** @brief Shorthand alias for GREATEST_EXPECT_SNAPSHOT_TEXT. */
#define EXPECT_SNAPSHOT_TEXT GREATEST_EXPECT_SNAPSHOT_TEXT
/** @brief Shorthand alias for GREATEST_EXPECT_SNAPSHOT_TEXTm. */
#define EXPECT_SNAPSHOT_TEXTm GREATEST_EXPECT_SNAPSHOT_TEXTm
/** @brief Shorthand alias for GREATEST_EXPECT_SNAPSHOT_BIN. */
#define EXPECT_SNAPSHOT_BIN GREATEST_EXPECT_SNAPSHOT_BIN
/** @brief Shorthand alias for GREATEST_EXPECT_SNAPSHOT_BINm. */
#define EXPECT_SNAPSHOT_BINm GREATEST_EXPECT_SNAPSHOT_BINm
#endif /* GREATEST_USE_SNAPSHOTS */

#if GREATEST_USE_DISPLAY
/** @brief Shorthand alias for GREATEST_ASSERT_PIXELS_NEAR. */
#define ASSERT_PIXELS_NEAR GREATEST_ASSERT_PIXELS_NEAR
/** @brief Shorthand alias for GREATEST_ASSERT_PIXELS_NEARm. */
#define ASSERT_PIXELS_NEARm GREATEST_ASSERT_PIXELS_NEARm
/** @brief Shorthand alias for GREATEST_EXPECT_PIXELS_NEAR. */
#define EXPECT_PIXELS_NEAR GREATEST_EXPECT_PIXELS_NEAR
/** @brief Shorthand alias for GREATEST_EXPECT_PIXELS_NEARm. */
#define EXPECT_PIXELS_NEARm GREATEST_EXPECT_PIXELS_NEARm
#endif /* GREATEST_USE_DISPLAY */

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
