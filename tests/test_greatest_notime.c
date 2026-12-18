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
 * @return Constant name string.
 */
static const char *compact_enum_str(int v) {
  return v == (int)COMPACT_A ? "COMPACT_A" : "COMPACT_B";
}

/**
 * @brief Verify all compact assertion macros when GREATEST_USE_TIME is 0.
 * @return greatest_test_res status.
 */
TEST test_notime_compact_assertions(void) {
  const char *s = "abc";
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
  PASS();
}

/** @brief Suite exercising no-time runner reporting. */
SUITE(notime_suite) { RUN_TEST(test_notime_compact_assertions); }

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
