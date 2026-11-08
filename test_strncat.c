/**
 * @file test_strncat.c
 * @brief Test program verifying bounded string concatenation behavior.
 */

/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Entry point for strncat test.
 * @return 0 on success.
 */
int main(void) {
  char buf[8] = {0};
#if defined(_MSC_VER)
  strcpy_s(buf, sizeof(buf), "abcdef");
#else
  strcpy(buf, "abcdef");
#endif
  buf[6] = '_';
#if defined(_MSC_VER)
  strncat_s(&buf[7], 1, "x", (size_t)-1);
#else
  strncat(&buf[7], "x", 1);
#endif
#if defined(_MSC_VER)
  printf_s("%s\n", buf);
#else
  printf("%s\n", buf);
#endif
  return 0;
}
