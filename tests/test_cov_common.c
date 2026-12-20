/**
 * @file test_cov_common.c
 * @brief Shared greatest.h implementation unit and mock CRT/stdio fault hooks
 * for the modular coverage test binaries.
 */

/* clang-format off */
/** @brief Instantiate full greatest implementation in this shared unit. */
#define GREATEST_IMPLEMENTATION
#include "test_cov_common.h"
/* clang-format on */

/** @brief Non-zero while capturing simulated runner output off-console. */
int g_capture_output = 0;
/** @brief Countdown until mock_fprintf returns -1 (0 = disabled). */
int g_mock_fprintf_fail_countdown = 0;
/** @brief Countdown until mock_fflush returns -1 (0 = disabled). */
int g_mock_fflush_fail_countdown = 0;
/** @brief Capture buffer storing recent mock_fprintf output. */
char g_capture_buf[2048];
/** @brief Current write offset in g_capture_buf. */
size_t g_capture_len = 0;

/** @brief Non-zero when g_mock_exit_jmp is armed to intercept exit(). */
int g_intercept_exit = 0;
/** @brief Last exit status code captured by mock_exit(). */
int g_last_exit_code = -999;
/** @brief Jump buffer restored by mock_exit(). */
jmp_buf g_mock_exit_jmp;

/** @brief Non-zero when g_mock_abort_jmp is armed to intercept abort(). */
int g_intercept_abort = 0;
/** @brief Count of intercepted abort() invocations. */
int g_abort_count = 0;
/** @brief Jump buffer restored by mock_abort(). */
jmp_buf g_mock_abort_jmp;

/** @brief Countdown until mock_clock() returns (clock_t)-1 (0 = disabled). */
int g_mock_clock_fail_countdown = 0;
/** @brief Monotonic simulated tick counter for mock_clock(). */
clock_t g_mock_clock_ticks = 100;

/** @brief Countdown until mock_malloc() returns NULL (0 = disabled). */
int g_mock_oom_countdown = 0;
/** @brief Total mock_malloc() calls observed. */
unsigned int g_malloc_calls = 0;
/** @brief Total mock_free() calls observed. */
unsigned int g_free_calls = 0;

/** @brief Counter tracking setup callback invocations. */
unsigned int g_setup_hits = 0;
/** @brief Counter tracking teardown callback invocations. */
unsigned int g_teardown_hits = 0;
/** @brief Counter tracking dummy suite callback invocations. */
unsigned int g_suite_hits = 0;
/** @brief Countdown controlling custom print_cb failure injection. */
int g_custom_print_fail_on = 0;
/** @brief Countdown until mock_fopen_write() sets *out_fp = NULL (0 = off). */
int g_mock_fopen_fail_countdown = 0;
/** @brief Non-zero to force mock_fread() to return 0 and arm ferror. */
int g_mock_fread_fail = 0;
/** @brief Countdown until mock_fwrite() returns 0 (0 = disabled). */
int g_mock_fwrite_fail_countdown = 0;
/** @brief Non-zero to force mock_ferror() to return 1. */
int g_mock_ferror_flag = 0;
/** @brief Countdown until mock_fclose() returns EOF (0 = disabled). */
int g_mock_fclose_fail_countdown = 0;

int mock_fprintf(FILE *stream, const char *fmt, ...) {
  va_list ap;
  int rc = 0;
  if (g_mock_fprintf_fail_countdown > 0) {
    g_mock_fprintf_fail_countdown--;
    if (g_mock_fprintf_fail_countdown == 0) {
      return -1;
    }
  }
  va_start(ap, fmt);
  if (g_capture_output) {
    static char tmp[2048];
    size_t avail = 0;
    size_t copy_len = 0;
#if defined(_MSC_VER) && _MSC_VER >= 1400
    rc = _vsnprintf_s(tmp, sizeof(tmp), _TRUNCATE, fmt, ap);
    if (rc < 0) {
      tmp[sizeof(tmp) - 1] = '\0';
      rc = (int)strlen(tmp);
    }
#else
    /* Format strings in greatest.h are short bounded diagnostic chunks. */
    rc = vsprintf(tmp, fmt, ap);
#endif
    if (rc > 0 && g_capture_len + 1U < sizeof(g_capture_buf)) {
      greatest_err_t cp_rc = GREATEST_ERR_SUCCESS;
      avail = sizeof(g_capture_buf) - g_capture_len - 1U;
      copy_len = (size_t)rc < avail ? (size_t)rc : avail;
      cp_rc = GREATEST_MEMCPY(&g_capture_buf[g_capture_len], avail + 1U, tmp,
                              copy_len);
      if (cp_rc != GREATEST_ERR_SUCCESS) {
        va_end(ap);
        return -1;
      }
      g_capture_len += copy_len;
      g_capture_buf[g_capture_len] = '\0';
    }
  } else {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    rc = vfprintf_s(stream, fmt, ap);
#else
    rc = vfprintf(stream, fmt, ap);
#endif
  }
  va_end(ap);
  return rc;
}

int mock_fflush(FILE *stream) {
  if (g_mock_fflush_fail_countdown > 0) {
    g_mock_fflush_fail_countdown--;
    if (g_mock_fflush_fail_countdown == 0) {
      return -1;
    }
  }
  if (g_capture_output) {
    return 0;
  }
  return fflush(stream);
}

MOCK_NORETURN void mock_exit(int code) {
  g_last_exit_code = code;
  if (g_intercept_exit) {
    longjmp(g_mock_exit_jmp, 1);
  }
  exit(code);
}

MOCK_NORETURN void mock_abort(void) {
  g_abort_count++;
  if (g_intercept_abort) {
    longjmp(g_mock_abort_jmp, 1);
  }
  abort();
}

clock_t mock_clock(void) {
  if (g_mock_clock_fail_countdown > 0) {
    g_mock_clock_fail_countdown--;
    if (g_mock_clock_fail_countdown == 0) {
      return ((clock_t)(-1));
    }
  }
  g_mock_clock_ticks += (clock_t)10;
  return g_mock_clock_ticks;
}

void *mock_malloc(size_t sz) {
  g_malloc_calls++;
  if (g_mock_oom_countdown > 0) {
    g_mock_oom_countdown--;
    if (g_mock_oom_countdown == 0) {
      return NULL;
    }
  }
  return malloc(sz);
}

void mock_free(void *ptr) {
  g_free_calls++;
  free(ptr);
}

void mock_fopen_write(FILE **out_fp, const char *path) {
  if (g_mock_fopen_fail_countdown > 0) {
    g_mock_fopen_fail_countdown--;
    if (g_mock_fopen_fail_countdown == 0) {
      *out_fp = NULL;
      return;
    }
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  if (fopen_s(out_fp, path, "wb") != 0) {
    *out_fp = NULL;
  }
#else
#if defined(__WATCOMC__) && GREATEST_IS_MSDOS
  remove(path);
#endif
  *out_fp = fopen(path, "wb");
#endif
}

size_t mock_fread(void *buf, size_t sz, size_t n, FILE *fp) {
  if (g_mock_fread_fail) {
    g_mock_ferror_flag = 1;
    return 0U;
  }
  return fread(buf, sz, n, fp);
}

size_t mock_fwrite(const void *buf, size_t sz, size_t n, FILE *fp) {
  if (g_mock_fwrite_fail_countdown > 0) {
    g_mock_fwrite_fail_countdown--;
    if (g_mock_fwrite_fail_countdown == 0) {
      return 0U;
    }
  }
  return fwrite(buf, sz, n, fp);
}

int mock_ferror(FILE *fp) {
  if (g_mock_ferror_flag != 0) {
    return 1;
  }
  return ferror(fp);
}

int mock_fclose(FILE *fp) {
  int real_rc = fclose(fp);
  if (g_mock_fclose_fail_countdown > 0) {
    g_mock_fclose_fail_countdown--;
    if (g_mock_fclose_fail_countdown == 0) {
      return EOF;
    }
  }
  return real_rc;
}

/** @brief Maximum mocked environment key/value pairs active simultaneously. */
#define MOCK_ENV_MAX_ENTRIES 16

/** @brief Mock environment key/value pair entry. */
typedef struct mock_env_pair {
  /** @brief Environment variable key. */
  const char *name;
  /** @brief Environment variable value. */
  const char *value;
} mock_env_pair_t;

/** @brief Fixed-capacity mock environment table (empty by default). */
static mock_env_pair_t g_mock_env[MOCK_ENV_MAX_ENTRIES];

void mock_env_clear(void) { memset(g_mock_env, 0, sizeof(g_mock_env)); }

void mock_env_set(const char *name, const char *value) {
  size_t i = 0U;
  size_t free_slot = (size_t)MOCK_ENV_MAX_ENTRIES;
  if (name == NULL) {
    return;
  }
  for (i = 0U; i < (size_t)MOCK_ENV_MAX_ENTRIES; i++) {
    if (g_mock_env[i].name != NULL && 0 == strcmp(g_mock_env[i].name, name)) {
      if (value == NULL) {
        g_mock_env[i].name = NULL;
        g_mock_env[i].value = NULL;
      } else {
        g_mock_env[i].value = value;
      }
      return;
    }
    if (g_mock_env[i].name == NULL &&
        free_slot == (size_t)MOCK_ENV_MAX_ENTRIES) {
      free_slot = i;
    }
  }
  if (value != NULL && free_slot < (size_t)MOCK_ENV_MAX_ENTRIES) {
    g_mock_env[free_slot].name = name;
    g_mock_env[free_slot].value = value;
  }
}

void mock_getenv_buf(const char *name, char *buf, size_t buf_sz) {
  size_t i = 0U;
  if (buf == NULL || buf_sz == 0U) {
    return;
  }
  buf[0] = '\0';
  if (name == NULL) {
    return;
  }
  for (i = 0U; i < (size_t)MOCK_ENV_MAX_ENTRIES; i++) {
    if (g_mock_env[i].name != NULL && 0 == strcmp(g_mock_env[i].name, name) &&
        g_mock_env[i].value != NULL) {
      size_t vlen = strlen(g_mock_env[i].value);
      if (vlen > 0U && vlen < buf_sz) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
        if (strcpy_s(buf, buf_sz, g_mock_env[i].value) != 0) {
          buf[0] = '\0';
        }
#else
        memcpy(buf, g_mock_env[i].value, vlen + 1U);
#endif
      }
      return;
    }
  }
}

NO_DISCARD greatest_err_t begin_capture(void) {
  g_capture_len = 0;
  g_capture_buf[0] = '\0';
  g_capture_output = 1;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t end_capture(void) {
  g_capture_output = 0;
  g_mock_fprintf_fail_countdown = 0;
  g_mock_fflush_fail_countdown = 0;
  g_mock_clock_fail_countdown = 0;
  g_mock_oom_countdown = 0;
  g_mock_fopen_fail_countdown = 0;
  g_intercept_exit = 0;
  g_intercept_abort = 0;
  mock_env_clear();
  return GREATEST_ERR_SUCCESS;
}

void sample_suite_cb(void) { g_suite_hits++; }
