/**
 * @file example_shuffle.c
 * @brief Example demonstrating pseudo-random shuffling of suites and tests.
 */

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__) &&           \
    !defined(__WATCOMC__) && !defined(__DOS__) && !defined(MSDOS)
#ifndef _DEFAULT_SOURCE
/** @brief Enable POSIX gettimeofday declarations on Linux glibc. */
#define _DEFAULT_SOURCE 1
#endif
#endif

/* clang-format off */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if !defined(_MSC_VER) && !defined(__MINGW32__) && !defined(__WATCOMC__) &&    \
    !defined(__DOS__) && !defined(MSDOS) && !defined(_WIN32)
#include <sys/time.h>
#endif
#include "greatest.h"
/* clang-format on */

#if defined(__DOS__) || defined(MSDOS)
/** @brief Number of shuffled tests per batch on 16-bit/32-bit DOS targets. */
#define TEST_COUNT 32
#else
/** @brief Number of shuffled tests per batch on standard targets. */
#define TEST_COUNT 1000
#endif

/** @brief Bitset recording which test IDs executed during the current pass. */
static unsigned char test_has_run[(TEST_COUNT / 8) + 1];

/**
 * @brief Query whether test ID has already executed in the current pass.
 * @param id Zero-based test identifier.
 * @param out_has_run Output flag set to 1 if already run, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or error code on invalid args.
 */
static greatest_err_t check_run(unsigned int id, int *out_has_run) {
  size_t offset = id / 8;
  unsigned char bit = (unsigned char)(1U << (id & 0x07));
  if (out_has_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (offset >= sizeof(test_has_run)) {
    return GREATEST_ERR_FAILURE;
  }
  *out_has_run = (0 != (test_has_run[offset] & bit));
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Mark test ID as executed in test_has_run bitset.
 * @param id Zero-based test identifier.
 */
static void set_run(unsigned int id) {
  size_t offset = id / 8;
  unsigned char bit = (unsigned char)(1U << (id & 0x07));
  test_has_run[offset] = (unsigned char)(test_has_run[offset] | bit);
}

/**
 * @brief Clear the executed-test tracking bitset.
 */
static void reset_run(void) {
  memset(test_has_run, 0x00, sizeof(test_has_run));
}

/** @brief Flag enabling per-test progress logging during small shuffle runs. */
static int print_flag = 0;

/**
 * @brief Verify a shuffled test runs at most once, marking its bitset slot.
 * @param id Zero-based test identifier.
 * @return greatest_test_res status.
 */
TEST test_print_check_runs_and_pass(unsigned int id) {
  int already_ran = 0;
  greatest_err_t rc;
  if (print_flag) {
    GREATEST_PRINTF("running test " GREATEST_UINT_FMT "\n", id);
  }
  rc = check_run(id, &already_ran);
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  if (already_ran) {
    GREATEST_FPRINTF(stderr,
                     "Error: Shuffling made test run multiple times!\n");
    FAILm("Shuffling made test run multiple times");
  } else {
    set_run(id);
  }
  PASS();
}

/**
 * @brief Intentional failure test case for shuffle abort/failure validation.
 * @return greatest_test_res status.
 */
TEST just_fail(void) { FAIL(); }

#if defined(_MSC_VER) || defined(__MINGW32__) || defined(__WATCOMC__) ||       \
    defined(__DOS__) || defined(MSDOS) || defined(_WIN32)
/**
 * @brief Generate a time-derived seed using ANSI C89 time() and clock().
 * @param out_seed Output pointer receiving the generated seed.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
static greatest_err_t seed_of_time(unsigned int *out_seed) {
  static unsigned int counter = 1;
  unsigned int t = 0;
  if (out_seed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  t = (unsigned int)((unsigned long)time(NULL) ^ (unsigned long)clock());
  *out_seed = t * counter++;
  return GREATEST_ERR_SUCCESS;
}
#else
/**
 * @brief Generate a time-derived seed using POSIX gettimeofday().
 * @param out_seed Output pointer receiving the generated seed.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on error.
 */
static greatest_err_t seed_of_time(unsigned int *out_seed) {
  static unsigned int counter = 1;
  struct timeval tv;
  if (out_seed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (0 != gettimeofday(&tv, NULL)) {
    return GREATEST_ERR_FAILURE;
  }
  *out_seed = (unsigned int)(~(tv.tv_sec ^ tv.tv_usec) * counter++);
  return GREATEST_ERR_SUCCESS;
}
#endif

/** @brief Scratch buffer holding formatted numeric test suffixes. */
static char suffix_buf[16];

/**
 * @brief Formats and registers a numeric suffix for the next executed test.
 * @param i Suffix index (0 leaves the test unsuffixed).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on error.
 */
static greatest_err_t set_suffix(unsigned int i) {
  if (i > 0) {
    int fmt_rc;
#if defined(_MSC_VER)
    fmt_rc = sprintf_s(suffix_buf, sizeof(suffix_buf), GREATEST_ULONG_FMT,
                       (unsigned long)i);
#else
    fmt_rc = sprintf(suffix_buf, GREATEST_ULONG_FMT, (unsigned long)i);
#endif
    if (fmt_rc < 0) {
      return GREATEST_ERR_FAILURE;
    }
    greatest_set_test_suffix(suffix_buf);
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Helper macro to conditionally suffix and run test X when count > X.
 * @param X Unsigned integer test index literal.
 */
#define COUNT_RUN(X)                                                           \
  do {                                                                         \
    if (count > (X)) {                                                         \
      greatest_err_t sfx_rc = set_suffix(X);                                   \
      if (sfx_rc != GREATEST_ERR_SUCCESS) {                                    \
        GREATEST_FPRINTF(stderr, "set_suffix failed: " GREATEST_INT_FMT "\n",  \
                         (int)sfx_rc);                                         \
        exit(EXIT_FAILURE);                                                    \
      }                                                                        \
      RUN_TEST1(test_print_check_runs_and_pass, (X));                          \
    }                                                                          \
  } while (GREATEST_WHILE_0)

/** @brief Suite exercising small and large shuffled test counts. */
SUITE(suite1) {
  const unsigned int limit = TEST_COUNT;
  volatile unsigned int count;
  const unsigned int small_test_count = 11;
  volatile unsigned int i = 0;

  print_flag = 1;
  for (count = 0; count < small_test_count; count++) {
    SHUFFLE_TESTS(
        (unsigned int)((unsigned long)time(NULL) ^ (unsigned long)clock()) *
            (count + 1U),
        {
          COUNT_RUN(0);
          COUNT_RUN(1);
          COUNT_RUN(2);
          COUNT_RUN(3);
          COUNT_RUN(4);
          COUNT_RUN(5);
          COUNT_RUN(6);
          COUNT_RUN(7);
          COUNT_RUN(8);
          COUNT_RUN(9);
          COUNT_RUN(10);
        });

    for (i = 0; i < count; i++) {
      if (!GREATEST_LIST_ONLY() && greatest_info.test_filter == NULL &&
          greatest_info.suite_filter == NULL &&
          0 == (test_has_run[i / 8] & (unsigned char)(1U << (i & 0x07)))) {
        GREATEST_FPRINTF(
            stderr,
            "Error: Test " GREATEST_UINT_FMT " got lost in the shuffle!\n", i);
        exit(EXIT_FAILURE);
      }
    }
    reset_run();
  }
  print_flag = 0;

  SHUFFLE_TESTS(
      (unsigned int)((unsigned long)time(NULL) ^ (unsigned long)clock()) * 17U,
      {
        for (i = 0; i < limit; i++) {
          greatest_err_t sfx_rc = set_suffix(i);
          if (sfx_rc != GREATEST_ERR_SUCCESS) {
            GREATEST_FPRINTF(stderr,
                             "set_suffix failed: " GREATEST_INT_FMT "\n",
                             (int)sfx_rc);
            exit(EXIT_FAILURE);
          }
          RUN_TEST1(test_print_check_runs_and_pass, i);
        }
      });

  for (i = 0; i < limit; i++) {
    if (!GREATEST_LIST_ONLY() && greatest_info.test_filter == NULL &&
        greatest_info.suite_filter == NULL &&
        0 == (test_has_run[i / 8] & (unsigned char)(1U << (i & 0x07)))) {
      GREATEST_FPRINTF(
          stderr,
          "Error: Test " GREATEST_UINT_FMT " got lost in the shuffle!\n", i);
      exit(EXIT_FAILURE);
    }
  }
}
#undef COUNT_RUN

/**
 * @brief Print suite ID and pass.
 * @param id Numeric suite identifier.
 * @return greatest_test_res status.
 */
TEST just_print_and_pass(unsigned int id) {
  GREATEST_PRINTF("running test from suite " GREATEST_UINT_FMT "\n", id);
  PASS();
}

/** @brief Single-test suite #2 for suite shuffling verification. */
SUITE(suite2) {
  greatest_set_test_suffix("2");
  RUN_TEST1(just_print_and_pass, 2);
}

/** @brief Single-test suite #3 for suite shuffling verification. */
SUITE(suite3) {
  greatest_set_test_suffix("3");
  RUN_TEST1(just_print_and_pass, 3);
}

/** @brief Single-test suite #4 for suite shuffling verification. */
SUITE(suite4) {
  greatest_set_test_suffix("4");
  RUN_TEST1(just_print_and_pass, 4);
}

/** @brief Single-test suite #5 for suite shuffling verification. */
SUITE(suite5) {
  greatest_set_test_suffix("5");
  RUN_TEST1(just_print_and_pass, 5);
}

/** @brief Suite containing an intentional failure. */
SUITE(suite_failure) { RUN_TEST(just_fail); }

/** @brief Suite shuffling both passing and failing tests. */
SUITE(suite_shuffle_pass_and_failure) {
  SHUFFLE_TESTS(
      (unsigned int)((unsigned long)time(NULL) ^ (unsigned long)clock()) * 31U,
      {
        unsigned int idx;
        for (idx = 1; idx <= 5; idx++) {
          greatest_err_t sfx_rc = set_suffix(idx);
          if (sfx_rc != GREATEST_ERR_SUCCESS) {
            GREATEST_FPRINTF(stderr,
                             "set_suffix failed: " GREATEST_INT_FMT "\n",
                             (int)sfx_rc);
            exit(EXIT_FAILURE);
          }
          RUN_TEST1(just_print_and_pass, idx);
        }
        RUN_TEST(just_fail);
      });
}

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point for shuffled suites and tests example.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return Non-zero exit status due to intentional failure suites.
 */
int main(int argc, char **argv) {
  unsigned int suite_seed = 0;
  greatest_err_t rc;
  GREATEST_MAIN_BEGIN();

  assert(sizeof(greatest_info.prng[0].state) >= 4);
  assert(sizeof(greatest_info.prng[0].a) >= 4);
  assert(sizeof(greatest_info.prng[0].c) >= 4);
  assert(sizeof(greatest_info.prng[0].m) >= 4);

  rc = seed_of_time(&suite_seed);
  if (rc != GREATEST_ERR_SUCCESS) {
    GREATEST_FPRINTF(stderr, "seed_of_time failed: " GREATEST_INT_FMT "\n",
                     (int)rc);
    return EXIT_FAILURE;
  }

  SHUFFLE_SUITES(suite_seed, {
    RUN_SUITE(suite1);
    RUN_SUITE(suite2);
    RUN_SUITE(suite3);
    RUN_SUITE(suite4);
    RUN_SUITE(suite5);
    RUN_SUITE(suite_shuffle_pass_and_failure);
    RUN_SUITE(suite_failure);
  });

  GREATEST_MAIN_END();
}
