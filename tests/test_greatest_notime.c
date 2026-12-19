/**
 * @file test_greatest_notime.c
 * @brief Tests greatest.h with GREATEST_USE_TIME=0 and compact assertion
 * strings enabled.
 */

/* clang-format off */
/** @brief Disable <time.h> / clock() instrumentation for this unit. */
#define GREATEST_USE_TIME 0
/** @brief Exercise compact 16-bit assertion string expansion paths. */
#define GREATEST_COMPACT_ASSERT_STRINGS 1
#include "greatest.h"
/* clang-format on */

/** @brief Sample enum for compact ASSERT_ENUM_EQ verification. */
enum compact_enum_t {
  /** @brief First constant. */
  COMPACT_A = 0,
  /** @brief Second constant. */
  COMPACT_B = 1
};

/**
 * @brief Format enum compact_enum_t values as strings.
 * @param v Enum integer value.
 * @param out_str Output pointer receiving constant name string.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
static greatest_err_t compact_enum_str(int v, const char **out_str) {
  if (out_str == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_str = (v == (int)COMPACT_A) ? "COMPACT_A" : "COMPACT_B";
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Unexecuted test referenced via IGNORE_TEST to verify zero warnings.
 * @return greatest_test_res status.
 */
TEST ignored_notime_test(void) { PASS(); }

/**
 * @brief Verify all compact assertion macros when GREATEST_USE_TIME is 0.
 * @return greatest_test_res status.
 */
TEST test_notime_compact_assertions(void) {
  const char *s = "abc";
  volatile double zero_d = 0.0;
  double nan_v = zero_d / zero_d;
  int x_obj = 1;
  greatest_rect_t rect_a;
  greatest_spy_t spy_a;
  const char *spy_exp[1];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  ASSERT(1);
  ASSERT_FALSE(0);
  ASSERT_EQ(7, 7);
  ASSERT_NEQ(7, 8);
  ASSERT_GT(9, 8);
  ASSERT_GTE(9, 9);
  ASSERT_LT(8, 9);
  ASSERT_LTE(8, 8);
  ASSERT_EQ_FMT(12, 12, GREATEST_INT_FMT);
  ASSERT_IN_RANGE(2.0, 2.01, 0.05);
  ASSERT_STR_EQ("abc", s);
  ASSERT_STRN_EQ("abcdef", "abcxyz", 3);
  ASSERT_MEM_EQ("abc", s, 3);
  ASSERT_ENUM_EQ(COMPACT_A, COMPACT_A, compact_enum_str);
  rect_a.x = 1.0;
  rect_a.y = 2.0;
  rect_a.w = 3.0;
  rect_a.h = 4.0;
  ASSERT_EQ_INT(4, 4);
  ASSERT_EQ_UINT(4U, 4U);
  ASSERT_EQ_LONG(4L, 4L);
  ASSERT_EQ_ULONG(4UL, 4UL);
  ASSERT_EQ_I64((greatest_i64_t)4, (greatest_i64_t)4);
  ASSERT_EQ_U64((greatest_u64_t)4, (greatest_u64_t)4);
  ASSERT_EQ_SIZE((size_t)3U, (size_t)3U);
  ASSERT_EQ_PTR(&x_obj, &x_obj);
  ASSERT_NULL(NULL);
  ASSERT_NOT_NULL(&x_obj);
  ASSERT_OK(0);
  ASSERT_FINITE(2.5);
  ASSERT_NAN(nan_v);
  ASSERT_RECT_IN_RANGE(rect_a, rect_a, 0.01);
  ASSERT_SPAN_EQ("abc", 3U, s, 3U);
  ASSERT_SPAN_CASE_EQ("AbC", 3U, s, 3U);
  ASSERT_STR_SPAN_EQ("ab", s, 2U);
  ASSERT_STRCASE_EQ("ABC", s);
  ASSERT_STR_CONTAINS("abcdef", s);
  ASSERT_STR_PREFIX("abcdef", s);
  ASSERT_STR_SUFFIX("zzabc", s);
  ASSERT_TEXT_EQ("l1\nl2", "l1\nl2");
  EXPECT(1);
  EXPECT_FALSE(0);
  EXPECT_EQ(3, 3);
  EXPECT_NEQ(3, 4);
  EXPECT_GT(5, 4);
  EXPECT_GTE(5, 5);
  EXPECT_LT(4, 5);
  EXPECT_LTE(4, 4);
  EXPECT_EQ_FMT(9, 9, GREATEST_INT_FMT);
  EXPECT_IN_RANGE(1.0, 1.01, 0.05);
  EXPECT_STR_EQ("abc", s);
  EXPECT_STRN_EQ("abcdef", "abcxyz", 3);
  EXPECT_MEM_EQ("abc", s, 3);
  EXPECT_ENUM_EQ(COMPACT_A, COMPACT_A, compact_enum_str);
  EXPECT_EQ_INT(4, 4);
  EXPECT_EQ_UINT(4U, 4U);
  EXPECT_EQ_LONG(4L, 4L);
  EXPECT_EQ_ULONG(4UL, 4UL);
  EXPECT_EQ_I64((greatest_i64_t)4, (greatest_i64_t)4);
  EXPECT_EQ_U64((greatest_u64_t)4, (greatest_u64_t)4);
  EXPECT_EQ_SIZE((size_t)3U, (size_t)3U);
  EXPECT_EQ_PTR(&x_obj, &x_obj);
  EXPECT_NULL(NULL);
  EXPECT_NOT_NULL(&x_obj);
  EXPECT_OK(0);
  EXPECT_FINITE(2.5);
  EXPECT_NAN(nan_v);
  EXPECT_RECT_IN_RANGE(rect_a, rect_a, 0.01);
  EXPECT_SPAN_EQ("abc", 3U, s, 3U);
  EXPECT_SPAN_CASE_EQ("AbC", 3U, s, 3U);
  EXPECT_STR_SPAN_EQ("ab", s, 2U);
  EXPECT_STRCASE_EQ("ABC", s);
  EXPECT_STR_CONTAINS("abcdef", s);
  EXPECT_STR_PREFIX("abcdef", s);
  EXPECT_STR_SUFFIX("zzabc", s);
  EXPECT_TEXT_EQ("l1\nl2", "l1\nl2");
  spy_exp[0] = "tick";
  rc = greatest_spy_init(&spy_a);
  ASSERT_OK(rc);
  rc = greatest_spy_record(&spy_a, "tick");
  ASSERT_OK(rc);
  ASSERT_SPY_SEQ(&spy_a, spy_exp, 1U);
  ASSERT_SPY_CSV(&spy_a, "tick");
  EXPECT_SPY_SEQ(&spy_a, spy_exp, 1U);
  EXPECT_SPY_CSV(&spy_a, "tick");
  ASSERT_COMPLETED_WITHIN_MS(1000UL, { x_obj++; });
  EXPECT_COMPLETED_WITHIN_MS(1000UL, { x_obj++; });
  SKIP_IF(0, "not skipped");
  PASS();
}

/**
 * @brief Suite exercising no-time runner reporting.
 * @return GREATEST_ERR_SUCCESS.
 */
SUITE(notime_suite) {
  IGNORE_TEST(ignored_notime_test);
  RUN_TEST(test_notime_compact_assertions);
  return GREATEST_ERR_SUCCESS;
}

/** @brief Instantiate single-header runner definitions with
 * GREATEST_USE_TIME=0. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point for no-time and compact-string test binary.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return 0 on success.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(notime_suite);
  GREATEST_MAIN_END();
}
