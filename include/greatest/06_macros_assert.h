/**
 * @file 06_macros_assert.h
 * @brief Fatal GREATEST_ASSERT* assertion macros (standard and 16-bit compact).
 */

#ifndef GREATEST_INTERNAL_06_MACROS_ASSERT_H
/** @brief Internal include guard for 06_macros_assert.h. */
#define GREATEST_INTERNAL_06_MACROS_ASSERT_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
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
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_06_MACROS_ASSERT_H */
