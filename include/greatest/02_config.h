/**
 * @file 02_config.h
 * @brief Configurable compile-time options, Safe CRT wrappers, and platform
 * hooks.
 */

#ifndef GREATEST_INTERNAL_02_CONFIG_H
/** @brief Internal include guard for 02_config.h. */
#define GREATEST_INTERNAL_02_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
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
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_02_CONFIG_H */
