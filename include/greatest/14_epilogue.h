/**
 * @file 14_epilogue.h
 * @brief Runner entry macros and GREATEST_USE_ABBREVS shorthand aliases.
 */

#ifndef GREATEST_INTERNAL_14_EPILOGUE_H
/** @brief Internal include guard for 14_epilogue.h. */
#define GREATEST_INTERNAL_14_EPILOGUE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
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
    greatest_err_t greatest_opt_rc;                                            \
    GREATEST_DISABLE_CRT_DIALOGS();                                            \
    GREATEST_INIT();                                                           \
    greatest_opt_rc = greatest_parse_options(argc, argv);                      \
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
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_14_EPILOGUE_H */
