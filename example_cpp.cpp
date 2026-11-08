/**
 * @file example_cpp.cpp
 * @brief Example C++ test runner using greatest.
 */

/* clang-format off */
#include <iostream>
#include "greatest.h"
/* clang-format on */
using namespace std;

/** @brief Internal test helper or definition. */
TEST standalone_test(void) {
    FAILm("(expected failure)");
}

/** @brief Internal test helper or definition. */
GREATEST_MAIN_DEFS();

/** @brief Internal test helper or definition. */
int main(int argc, char **argv)
{
    GREATEST_MAIN_BEGIN();
    RUN_TEST(standalone_test);
    GREATEST_MAIN_END();        /* display results */
}
