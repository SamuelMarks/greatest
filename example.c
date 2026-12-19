/**
 * @file example.c
 * @brief Example test suite demonstrating greatest features.
 */

/* clang-format off */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */

/** @brief Declare a suite compiled separately in example_suite.c. */
SUITE_EXTERN(other_suite);

/** @brief Declare the local primary suite. */
SUITE(suite);

/** @brief Sample enumeration used to demonstrate ASSERT_ENUM_EQ. */
enum foo_t {
  /** @brief First sample enum constant. */
  FOO_1 = 0,
  /** @brief Second sample enum constant. */
  FOO_2 = 1,
  /** @brief Third sample enum constant. */
  FOO_3 = 2
};

/** @brief Forward declaration of enum-to-string formatter for enum foo_t. */
static greatest_enum_str_fun foo_str;

/**
 * @brief Test against random ints to demonstrate pass, skip, and fail outcomes.
 * @return greatest_test_res status.
 */
TEST example_test_case(void) {
  int r = 0;
  ASSERT(r == 0);

  r = rand() % 10;
  if (r == 1) {
    SKIP();
  }
  ASSERT(r >= 1);
  PASS();
}

/**
 * @brief Demonstrate an intentional equality assertion failure.
 * @return greatest_test_res status.
 */
TEST expect_equal(void) {
  int i = 9;
  ASSERT_EQ(10, i);
  PASS();
}

/**
 * @brief Demonstrate a passing inequality assertion.
 * @return greatest_test_res status.
 */
TEST expect_not_equal(void) {
  int i = 9;
  ASSERT_NEQ(10, i);
  PASS();
}

/**
 * @brief Demonstrate an intentional string equality failure.
 * @return greatest_test_res status.
 */
TEST expect_str_equal(void) {
  const char *foo1 = "foo1";
  ASSERT_STR_EQ("foo2", foo1);
  PASS();
}

/**
 * @brief Demonstrate a passing bounded string prefix assertion with message.
 * @return greatest_test_res status.
 */
TEST expect_strn_equal(void) {
  const char *foo1 = "foo1";
  ASSERT_STRN_EQ("foo2", foo1, 3);
  PASSm("custom PASSm message");
}

/** @brief A boxed int type, used to show type-specific equality tests. */
typedef struct boxed_int {
  /** @brief Boxed integer value. */
  int i;
} boxed_int;

/**
 * @brief Callback used to check whether two boxed_ints are equal.
 * @param exp Pointer to expected boxed_int.
 * @param got Pointer to actual boxed_int.
 * @param udata Optional user closure (must be NULL).
 * @param out_equal Output pointer receiving non-zero if equal, 0 otherwise.
 * @return GREATEST_ERR_SUCCESS on success, or error code on invalid args.
 */
static greatest_err_t boxed_int_equal_cb(const void *exp, const void *got,
                                         void *udata, int *out_equal) {
  const boxed_int *ei = (const boxed_int *)exp;
  const boxed_int *gi = (const boxed_int *)got;
  if (out_equal == NULL || ei == NULL || gi == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (udata != NULL) {
    return GREATEST_ERR_FAILURE;
  }
  *out_equal = (ei->i == gi->i);
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Callback to print a boxed_int for mismatch diagnostics.
 * @param t Pointer to boxed_int to format.
 * @param udata Optional user closure (must be NULL).
 * @return GREATEST_ERR_SUCCESS on success, or error code on output failure.
 */
static greatest_err_t boxed_int_printf_cb(const void *t, void *udata) {
  const boxed_int *bi = (const boxed_int *)t;
  if (bi == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (udata != NULL) {
    return GREATEST_ERR_FAILURE;
  }
  if (GREATEST_PRINTF("{" GREATEST_INT_FMT "}", bi->i) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

/** @brief Type info callbacks for boxed_int with printing support. */
static greatest_type_info boxed_int_type_info = {
    boxed_int_equal_cb,
    boxed_int_printf_cb,
};

/**
 * @brief Demonstrate custom type assertion with print callback.
 * @return greatest_test_res status.
 */
TEST expect_boxed_int_equal(void) {
  boxed_int a = {3};
  boxed_int b = {3};
  boxed_int c = {4};
  ASSERT_EQUAL_T(&a, &b, &boxed_int_type_info, NULL);
  ASSERT_EQUAL_T(&a, &c, &boxed_int_type_info, NULL);
  PASS();
}

/** @brief Type info callbacks for boxed_int without print callback. */
static greatest_type_info boxed_int_type_info_no_print = {
    boxed_int_equal_cb,
    NULL,
};

/**
 * @brief Demonstrate custom type assertion without print callback.
 * @return greatest_test_res status.
 */
TEST expect_boxed_int_equal_no_print(void) {
  boxed_int a = {3};
  boxed_int b = {3};
  boxed_int c = {4};
  ASSERT_EQUAL_T(&a, &b, &boxed_int_type_info_no_print, NULL);
  ASSERT_EQUAL_T(&a, &c, &boxed_int_type_info_no_print, NULL);
  PASS();
}

/**
 * @brief Demonstrate formatted hexadecimal integer equality failure.
 * @return greatest_test_res status.
 */
TEST expect_int_equal_printing_hex(void) {
  unsigned long a = 0xba5eba11UL;
  unsigned long b = 0xf005ba11UL;
  ASSERT_EQ_FMT(a, b, "0x%08lx");
  PASS();
}

/**
 * @brief Demonstrate floating-point range assertions.
 * @return greatest_test_res status.
 */
TEST expect_floating_point_range(void) {
  ASSERT_IN_RANGEm("in range", -0.00001, -0.000110, 0.00010);
  ASSERT_IN_RANGEm("in range", 0.00001, 0.000110, 0.00010);
  ASSERT_IN_RANGE(0.00001, 0.000110, 0.00010);
  ASSERT_IN_RANGEm("out of range", 0.00001, 0.000111, 0.00010);
  PASS();
}

/** @brief Flag used to confirm that teardown hook is being called. */
static int teardown_was_called = 0;

/**
 * @brief Passing test case verifying teardown execution.
 * @return greatest_test_res status.
 */
TEST teardown_example_PASS(void) {
  teardown_was_called = 0;
  PASS();
}

/**
 * @brief Failing test case verifying teardown execution.
 * @return greatest_test_res status.
 */
TEST teardown_example_FAIL(void) {
  teardown_was_called = 0;
  FAILm("Using FAIL to trigger teardown callback");
}

/**
 * @brief Skipped test case verifying teardown execution.
 * @return greatest_test_res status.
 */
TEST teardown_example_SKIP(void) {
  teardown_was_called = 0;
  SKIPm("Using SKIP to trigger teardown callback");
}

/**
 * @brief Subfunction helper asserting that arg is less than 3.
 * @param arg Integer value to validate.
 * @return greatest_test_res status.
 */
static greatest_test_res less_than_three(int arg) {
  ASSERT(arg < 3);
  PASS();
}

/**
 * @brief Demonstrate subfunction result propagation with CHECK_CALL.
 * @return greatest_test_res status.
 */
TEST example_using_subfunctions(void) {
  CHECK_CALL(less_than_three(1));
  CHECK_CALL(less_than_three(5));
  PASS();
}

/**
 * @brief ANSI C89 parametric test accepting a void * closure pointer.
 * @param closure Pointer to integer argument.
 * @return greatest_test_res status.
 */
TEST parametric_example_c89(void *closure) {
  int arg = *(int *)closure;
  ASSERT(arg > 10);
  PASS();
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
/**
 * @brief C99 variadic parametric test example.
 * @param arg Integer threshold test parameter.
 * @return greatest_test_res status.
 */
TEST parametric_example_c99(int arg) {
  ASSERT(arg > 10);
  PASS();
}
#endif

#if GREATEST_USE_LONGJMP
/**
 * @brief Helper that triggers FAIL_WITH_LONGJMPm when arg is zero.
 * @param arg Non-zero to pass, zero to longjmp fail.
 * @return greatest_test_res status.
 */
static greatest_test_res subfunction_with_FAIL_WITH_LONGJMP(int arg) {
  if (arg == 0) {
    FAIL_WITH_LONGJMPm("zero argument (expected failure)");
  }
  PASS();
}

/**
 * @brief Helper that triggers ASSERT_OR_LONGJMPm when arg is zero.
 * @param arg Non-zero to pass, zero to longjmp fail.
 * @return greatest_test_res status.
 */
static greatest_test_res subfunction_with_ASSERT_OR_LONGJMP(int arg) {
  ASSERT_OR_LONGJMPm("zero argument (expected failure)", arg != 0);
  PASS();
}

/**
 * @brief Test failing via FAIL_WITH_LONGJMP inside a helper.
 * @return greatest_test_res status.
 */
TEST fail_via_FAIL_WITH_LONGJMP(void) {
  CHECK_CALL(subfunction_with_FAIL_WITH_LONGJMP(0));
  PASS();
}

/**
 * @brief Parametric test failing via FAIL_WITH_LONGJMP when arg is zero.
 * @param arg Test parameter.
 * @return greatest_test_res status.
 */
TEST fail_via_FAIL_WITH_LONGJMP_if_0(int arg) {
  CHECK_CALL(subfunction_with_FAIL_WITH_LONGJMP(arg));
  PASS();
}

/**
 * @brief Test failing via ASSERT_OR_LONGJMP inside a helper.
 * @return greatest_test_res status.
 */
TEST fail_via_ASSERT_OR_LONGJMP(void) {
  CHECK_CALL(subfunction_with_ASSERT_OR_LONGJMP(0));
  PASS();
}
#endif

/**
 * @brief Demonstrate raw memory comparison and hexdump diff output.
 * @return greatest_test_res status.
 */
TEST expect_mem_equal(void) {
  char got[56];
  char exp[sizeof(got)];
  size_t i = 0;
  for (i = 0; i < sizeof(got); i++) {
    exp[i] = (char)i;
    got[i] = (char)i;
  }

  got[23] = 'X';
  got[34] = 'X';

  ASSERT_MEM_EQm("expected matching memory", exp, got, sizeof(got));
  PASS();
}

/**
 * @brief Convert enum foo_t integer values to human-readable strings.
 * @param v Integer representation of enum foo_t.
 * @param out_str Output pointer receiving string representation of v.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_NULL_ARG if NULL.
 */
static greatest_err_t foo_str(int v, const char **out_str) {
  if (out_str == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  switch ((enum foo_t)v) {
  case FOO_1:
    *out_str = "FOO_1";
    return GREATEST_ERR_SUCCESS;
  case FOO_2:
    *out_str = "FOO_2";
    return GREATEST_ERR_SUCCESS;
  case FOO_3:
    *out_str = "FOO_3";
    return GREATEST_ERR_SUCCESS;
  }
  *out_str = "unknown";
  return GREATEST_ERR_SUCCESS;
}

/** @brief Counter tracking side effects in ASSERT_ENUM_EQ arguments. */
static int side_effect = 0;

/**
 * @brief Return FOO_2 while incrementing side_effect counter once.
 * @return FOO_2 constant.
 */
static enum foo_t foo_2_with_side_effect(void) {
  side_effect++;
  return FOO_2;
}

/**
 * @brief Demonstrate enum mismatch formatting via foo_str.
 * @return greatest_test_res status.
 */
TEST expect_enum_equal(void) {
  ASSERT_ENUM_EQ(FOO_1, foo_2_with_side_effect(), foo_str);
  PASS();
}

/**
 * @brief Verify ASSERT_ENUM_EQ evaluates its arguments only once on failure.
 * @return greatest_test_res status.
 */
TEST expect_enum_equal_only_evaluates_args_once(void) {
  ASSERT_EQ_FMTm("ASSERT_ENUM_EQ should only evaluate arguments once", 1,
                 side_effect, GREATEST_INT_FMT);
  PASS();
}

/**
 * @brief Pure mathematical helper computing the nth Fibonacci number.
 * @param x Input index.
 * @return Computed Fibonacci number.
 */
static unsigned long calc_fibonacci(unsigned char x) {
  if (x < 2) {
    return 1UL;
  } else {
    return calc_fibonacci((unsigned char)(x - 1)) +
           calc_fibonacci((unsigned char)(x - 2));
  }
}

/**
 * @brief Slow test demonstrating negative test filtering (-x).
 * @return greatest_test_res status.
 */
TEST extra_slow_test(void) {
  unsigned char i;
#if defined(__DOS__) || defined(MSDOS)
  unsigned char limit = 15;
#else
  unsigned char limit = 36;
#endif
  GREATEST_PRINTF(
      "\nThis test can be skipped with a negative test filter...\n");
  for (i = 1; i < limit; i++) {
    GREATEST_PRINTF("fib " GREATEST_UINT_FMT " -> " GREATEST_ULONG_FMT "\n",
                    (unsigned int)i, calc_fibonacci(i));
  }
  PASS();
}

/**
 * @brief Verify nested RUN_TEST calls are rejected without infinite recursion.
 * @return greatest_test_res status.
 */
TEST nested_RUN_TEST(void) {
  GREATEST_PRINTF(
      "This nested RUN_TEST call should not trigger an infinite loop...\n");
  RUN_TEST(nested_RUN_TEST);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_EQ branches.
 * @return greatest_test_res status.
 */
TEST eq_pass_and_fail(void) {
  const int x = 1, y = 2;
  ASSERT_EQ(x, x);
  ASSERT_EQm("y == y", y, y);
  ASSERT_EQ(x, y);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_NEQ branches.
 * @return greatest_test_res status.
 */
TEST neq_pass_and_fail(void) {
  const int x = 1, y = 2;
  ASSERT_NEQm("x != y", x, y);
  ASSERT_NEQ(x, x);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_GT branches.
 * @return greatest_test_res status.
 */
TEST gt_pass_and_fail(void) {
  const int x = 1, y = 2;
  ASSERT_GTm("y > x", y, x);
  ASSERT_GT(x, x);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_GTE branches.
 * @return greatest_test_res status.
 */
TEST gte_pass_and_fail(void) {
  const int x = 1, y = 2, z = 3;
  ASSERT_GTE(z, y);
  ASSERT_GTE(y, x);
  ASSERT_GTE(z, x);
  ASSERT_GTEm("y >= y", y, y);
  ASSERT_GTE(y, z);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_LT branches.
 * @return greatest_test_res status.
 */
TEST lt_pass_and_fail(void) {
  const int x = 1, y = 2;
  ASSERT_LTm("x < y", x, y);
  ASSERT_LT(x, x);
  PASS();
}

/**
 * @brief Exercise passing and failing ASSERT_LTE branches.
 * @return greatest_test_res status.
 */
TEST lte_pass_and_fail(void) {
  const int x = 1, y = 2, z = 3;
  ASSERT_LTE(y, z);
  ASSERT_LTEm("x <= y", x, y);
  ASSERT_LTE(x, x);
  ASSERT_LTE(z, x);
  PASS();
}

/**
 * @brief Setup callback tracing execution before each test.
 * @param arg Optional pointer to teardown status flag.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
static greatest_err_t trace_setup(void *arg) {
  int *flag = (int *)arg;
  if (GREATEST_PRINTF("-- in setup callback\n") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  teardown_was_called = 0;
  if (flag != NULL) {
    *flag = 0;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Teardown callback tracing execution after each test.
 * @param arg Optional pointer to teardown status flag.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
static greatest_err_t trace_teardown(void *arg) {
  int *flag = (int *)arg;
  if (GREATEST_PRINTF("-- in teardown callback\n") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  teardown_was_called = 1;
  if (flag != NULL) {
    *flag = 1;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Query and print verbosity level if verbose mode is enabled.
 * @return GREATEST_ERR_SUCCESS on success, or percolated error code.
 */
static greatest_err_t check_verbosity(void) {
  if (GREATEST_IS_VERBOSE()) {
    unsigned int verbosity = 0;
    greatest_err_t rc;
    rc = greatest_get_verbosity(&verbosity);
    if (rc != GREATEST_ERR_SUCCESS) {
      GREATEST_FPRINTF(stderr,
                       "greatest_get_verbosity failed: " GREATEST_INT_FMT "\n",
                       (int)rc);
      return rc;
    }
    GREATEST_PRINTF("greatest was run with verbosity level: " GREATEST_UINT_FMT
                    "\n",
                    verbosity);
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Test wrapper validating check_verbosity error percolation.
 * @return greatest_test_res status.
 */
TEST test_verbosity_query(void) {
  greatest_err_t rc;
  rc = check_verbosity();
  ASSERT_EQ(GREATEST_ERR_SUCCESS, rc);
  PASS();
}

/**
 * @brief Primary example test suite.
 * @return GREATEST_ERR_SUCCESS on success, or percolated error code.
 */
SUITE(suite) {
  volatile int i = 0;
#if defined(__DOS__) || defined(MSDOS)
  const int rand_iters = 20;
#else
  const int rand_iters = 200;
#endif
  int arg = 0;
  greatest_err_t rc;
  GREATEST_PRINTF("\nThis should have some failures:\n");
  for (i = 0; i < rand_iters; i++) {
    RUN_TEST(example_test_case);
  }
  RUN_TEST(expect_equal);
  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(expect_str_equal);
  GREATEST_PRINTF("\nThis should pass:\n");
  RUN_TEST(expect_not_equal);
  RUN_TEST(expect_strn_equal);
  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(expect_boxed_int_equal);
  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(expect_boxed_int_equal_no_print);

  GREATEST_PRINTF(
      "\nThis should fail, printing the mismatched values in hex.\n");
  RUN_TEST(expect_int_equal_printing_hex);

  GREATEST_PRINTF("\nThis should fail and show floating point values just "
                  "outside the range.\n");
  RUN_TEST(expect_floating_point_range);

  teardown_was_called = -1;

  rc = greatest_set_setup_cb(trace_setup, &teardown_was_called);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_set_teardown_cb(trace_teardown, &teardown_was_called);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }

  RUN_TEST(teardown_example_PASS);
  assert(teardown_was_called);

  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(teardown_example_FAIL);
  assert(teardown_was_called);

  GREATEST_PRINTF("This should be skipped:\n");
  RUN_TEST(teardown_example_SKIP);
  assert(teardown_was_called);

  GREATEST_SET_SETUP_CB(NULL, NULL);
  GREATEST_SET_TEARDOWN_CB(NULL, NULL);

  GREATEST_PRINTF("This should fail, but note the subfunction that failed.\n");
  RUN_TEST(example_using_subfunctions);

  GREATEST_PRINTF("\nThis should fail:\n");
  arg = 10;
  RUN_TEST1(parametric_example_c89, &arg);
  arg = 11;
  RUN_TEST1(parametric_example_c89, &arg);

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TESTp(parametric_example_c99, 10);
  RUN_TESTp(parametric_example_c99, 11);
#endif

#if GREATEST_USE_LONGJMP
  RUN_TEST(fail_via_FAIL_WITH_LONGJMP);
  RUN_TEST1(fail_via_FAIL_WITH_LONGJMP_if_0, 0);
  RUN_TEST(fail_via_ASSERT_OR_LONGJMP);
#endif

#if GREATEST_USE_LONGJMP &&                                                    \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L)
  RUN_TESTp(fail_via_FAIL_WITH_LONGJMP_if_0, 0);
#endif

  RUN_TEST(test_verbosity_query);

  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(expect_mem_equal);

  GREATEST_PRINTF("\nThis should fail:\n");
  RUN_TEST(expect_enum_equal);

  GREATEST_PRINTF("\nThis should NOT fail:\n");
  RUN_TEST(expect_enum_equal_only_evaluates_args_once);

  RUN_TEST(extra_slow_test);
  RUN_TEST(nested_RUN_TEST);

  GREATEST_PRINTF("\nThese next several tests should also fail:\n");
  RUN_TEST(eq_pass_and_fail);
  RUN_TEST(neq_pass_and_fail);
  RUN_TEST(gt_pass_and_fail);
  RUN_TEST(gte_pass_and_fail);
  RUN_TEST(lt_pass_and_fail);
  RUN_TEST(lte_pass_and_fail);
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Standalone failing test executed outside any explicit suite.
 * @return greatest_test_res status.
 */
TEST standalone_test(void) { FAILm("(expected failure)"); }

/** @brief Instantiate greatest runner definitions. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point for example test runner.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return Non-zero exit code due to intentional failure demonstrations.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();

  RUN_TEST(standalone_test);

  RUN_SUITE(suite);
  RUN_SUITE(other_suite);

  RUN_TEST(standalone_test);

  GREATEST_MAIN_END();
}
