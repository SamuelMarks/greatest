/**
 * @file example_cpp.cpp
 * @brief Example C++ test runner using greatest.
 */

/* clang-format off */
#include <iostream>
#include "greatest.h"
/* clang-format on */

/**
 * @brief Intentional failure test compiled as C++.
 * @return greatest_test_res status.
 */
TEST standalone_test(void) { FAILm("(expected failure)"); }

/** @brief Instantiate greatest runner definitions in C++ mode. */
GREATEST_MAIN_DEFS();

/**
 * @brief Entry point for C++ interoperability example.
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return Non-zero exit code due to expected failure.
 */
int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_TEST(standalone_test);
  GREATEST_MAIN_END();
}
