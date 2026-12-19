/**
 * @file 07_macros_expect.h
 * @brief Non-fatal GREATEST_EXPECT* assertion macros.
 */

#ifndef GREATEST_INTERNAL_07_MACROS_EXPECT_H
/** @brief Internal include guard for 07_macros_expect.h. */
#define GREATEST_INTERNAL_07_MACROS_EXPECT_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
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
      GREATEST_FPRINTF(GREATEST_STDOUT, FMT, EXP);                             \
      GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ");                       \
      GREATEST_FPRINTF(GREATEST_STDOUT, FMT, GOT);                             \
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
    greatest_memory_cmp_env greatest_exp_env;                                  \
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
      GREATEST_FPRINTF(GREATEST_STDOUT,                                        \
                       "\nExpected: " FMT "\n     Got: " FMT "\n",             \
                       (CAST_T)greatest_t_exp, (CAST_T)greatest_t_got);        \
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
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_07_MACROS_EXPECT_H */
