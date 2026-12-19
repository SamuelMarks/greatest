# `AGENTS.md` — Agent Testing, OOM-Mocking & Contributor Playbook

This document defines the exact patterns, idioms, and constraints AI coding agents must follow when:
1. **Using `greatest.h` in downstream C/C++ projects** (unit testing, OOM fault-sweep mocking, partial-I/O stream simulation, virtual-clock timing, call-sequence spies, golden snapshots, RGBA pixel diffing, and achieving 100% line/branch coverage).
2. **Modifying `greatest.h` itself** (modular headers under `include/greatest/`, `cmake/amalgamate.cmake`, strict ISO C90 compliance, and multi-compiler verification).

---

## Part I: Testing & OOM-Mocking Downstream Projects with `greatest.h`

### 1. Non-Negotiable C89 & `NO_DISCARD` Rules in Test Suites

- **Strict ISO C90 (ANSI C89):**
  - Use `/* ... */` and `/** ... */` comments exclusively—**never** `//` comments.
  - Declare **all** local variables at the top of their block scope and initialize every variable (`= 0`, `= NULL`, `= GREATEST_ERR_SUCCESS`) so MSVC `/RTC1` / `/RTCu` never trips.
  - Wrap every file's `#include` block in a **single** `/* clang-format off */` ... `/* clang-format on */` pair (maximum one pair per file).
- **Zero `(void)` Discards & Universal `NO_DISCARD`:**
  - Every non-void, non-math function in `greatest.h` is annotated `NO_DISCARD` (`[[nodiscard]]` / `__attribute__((warn_unused_result))` / `_Check_return_`) and returns `greatest_err_t` (or `greatest_test_res` for `TEST` functions).
  - **Never** cast calls to `(void)`. Always capture `greatest_err_t rc = greatest_*();` and assert `ASSERT_OK(rc);` inside tests, or percolate `if (rc != GREATEST_ERR_SUCCESS) { return rc; }` inside callbacks and `SUITE` functions.
- **Zero-Extra-Line Macro Mode vs. Under-the-Hood `greatest_err_t` Percolation:**
  - `SUITE(my_suite)` has `void` signature matching upstream (`SUITE(my_suite) { RUN_TEST(my_test); }`—no trailing `return GREATEST_ERR_SUCCESS;` required); under the hood, internal `greatest_err_t` errors percolate automatically via `greatest_info.suite_err` (and `SUITE_TRY(expr)` / `SUITE_FAIL(err)`) through `greatest_run_suite()`.
  - Zero-return callback macros `SETUP_CB(fn)` / `SETUP_CB_ARG(fn, arg)`, `TEARDOWN_CB*`, `SUITE_SETUP_CB*`, `SUITE_TEARDOWN_CB*`, `DEFER_CB(fn, ptr)` (plus 1-line `DEFER_FREE(ptr)`), `ENUM_STR_CB(fn, val)`, `EQUAL_CB(fn, exp, got)` / `EQUAL_CB_UDATA(...)`, and `PRINTF_CB(fn, val)` / `PRINTF_CB_UDATA(...)` match upstream line counts while generating `NO_DISCARD static greatest_err_t` callbacks under the hood (raw `greatest_err_t` callbacks also remain directly supported).
  - 1-line runner and in-test macros (`GET_REPORT(&rep)`, `ALL_PASSED()`, `GET_VERBOSITY()`, `SET_*`, `TRY(expr)`, `OOM_*`, `SPY_*`, `VCLOCK_*`, `MOCK_STREAM_*`, `EMIT_DART_*`) check and percolate `greatest_err_t` automatically without manual `rc` boilerplate.

---

### 2. CMake & Runner Wiring Boilerplate

Always consume `greatest` via `FetchContent_MakeAvailable` (never `FetchContent_Populate`), tracking `master`:

```cmake
include(FetchContent)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY https://github.com/SamuelMarks/greatest.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(greatest)

add_executable(project_tests tests/test_main.c tests/test_http.c)
target_link_libraries(project_tests PRIVATE greatest::greatest)
```

- **Main runner file (`tests/test_main.c`):** Define `#define GREATEST_IMPLEMENTATION` before `#include "greatest.h"` (or place `GREATEST_MAIN_DEFS();` at file scope), declare external suites with `SUITE_EXTERN(http_suite);`, and use `GREATEST_MAIN_BEGIN()` / `RUN_SUITE(http_suite)` / `GREATEST_MAIN_END()`.
- **Additional suite files (`tests/test_http.c`):** Simply `#include "greatest.h"` (without `GREATEST_IMPLEMENTATION` or `GREATEST_MAIN_DEFS()`) and define `SUITE(http_suite) { RUN_TEST(test_get); }`.

---

### 3. Recipe: Exhaustive OOM Mocking & 100% Error-Unwind Branch Coverage

To achieve **100% branch coverage** on C code that allocates memory, every `if (rc != MY_OK)` / `if (ptr == NULL)` cleanup path must be exercised and verified leak-free. `greatest.h` automates this in two ways:

#### Pattern A — Pluggable `greatest_allocator_t` Vtable Injection (Recommended for Libraries)

Design library APIs to accept an optional allocator vtable (or matching `alloc`/`calloc`/`realloc`/`free` callbacks), bind `greatest_oom_get_allocator(&alloc)`, and run `RUN_OOM_TEST` or `ASSERT_OOM_SWEEP`:

```c
/* clang-format off */
#include <string.h>
#include "greatest.h"
/* clang-format on */

typedef struct orm_query_plan {
  char *sql;
  int *param_types;
} orm_query_plan_t;

/* Library function under test using enum-percolating greatest_allocator_t */
NO_DISCARD static greatest_err_t
orm_plan_create(const greatest_allocator_t *al, const char *sql_text,
                size_t param_count, orm_query_plan_t **out_plan) {
  orm_query_plan_t *plan = NULL;
  void *raw_plan = NULL;
  void *raw_sql = NULL;
  void *raw_params = NULL;
  size_t sql_len = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;

  if (al == NULL || sql_text == NULL || out_plan == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_plan = NULL;
  sql_len = strlen(sql_text) + 1U;

  rc = al->calloc_fn(1U, sizeof(*plan), al->udata, &raw_plan);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  plan = (orm_query_plan_t *)raw_plan;

  rc = al->alloc_fn(sql_len, al->udata, &raw_sql);
  if (rc != GREATEST_ERR_SUCCESS) {
    greatest_err_t f_rc = al->free_fn(plan, al->udata);
    return f_rc != GREATEST_ERR_SUCCESS ? f_rc : rc;
  }
  plan->sql = (char *)raw_sql;
  rc = GREATEST_MEMCPY(plan->sql, sql_len, sql_text, sql_len);
  if (rc != GREATEST_ERR_SUCCESS) {
    greatest_err_t f1 = al->free_fn(plan->sql, al->udata);
    greatest_err_t f2 = al->free_fn(plan, al->udata);
    return f1 != GREATEST_ERR_SUCCESS ? f1 : (f2 != GREATEST_ERR_SUCCESS ? f2 : rc);
  }

  rc = al->calloc_fn(param_count, sizeof(int), al->udata, &raw_params);
  if (rc != GREATEST_ERR_SUCCESS) {
    greatest_err_t f1 = al->free_fn(plan->sql, al->udata);
    greatest_err_t f2 = al->free_fn(plan, al->udata);
    return f1 != GREATEST_ERR_SUCCESS ? f1 : (f2 != GREATEST_ERR_SUCCESS ? f2 : rc);
  }
  plan->param_types = (int *)raw_params;
  *out_plan = plan;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD static greatest_err_t
orm_plan_destroy(const greatest_allocator_t *al, orm_query_plan_t *plan) {
  greatest_err_t rc1 = GREATEST_ERR_SUCCESS;
  greatest_err_t rc2 = GREATEST_ERR_SUCCESS;
  greatest_err_t rc3 = GREATEST_ERR_SUCCESS;
  if (al == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (plan == NULL) {
    return GREATEST_ERR_SUCCESS;
  }
  rc1 = al->free_fn(plan->param_types, al->udata);
  rc2 = al->free_fn(plan->sql, al->udata);
  rc3 = al->free_fn(plan, al->udata);
  if (rc1 != GREATEST_ERR_SUCCESS) {
    return rc1;
  }
  return rc2 != GREATEST_ERR_SUCCESS ? rc2 : rc3;
}

/* Sweep target: runs Pass 0 (OOM off -> discovers N=3 allocs), then fails
 * step 1, step 2, step 3 and asserts 0 leaks and 0 double-frees every pass! */
static greatest_err_t sweep_orm_plan_target(void *udata) {
  greatest_allocator_t al;
  orm_query_plan_t *plan = NULL;
  const char *sql = udata != NULL ? (const char *)udata : "SELECT 1";
  greatest_err_t rc = greatest_oom_get_allocator(&al);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = orm_plan_create(&al, sql, 4U, &plan);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  return orm_plan_destroy(&al, plan);
}

TEST test_orm_plan_oom_and_budgets(void) {
  static char sql_q[] = "SELECT id FROM users WHERE id = ?";
  /* 1. Sticky OOM sweep (fails step k and all subsequent recovery allocs) */
  ASSERT_OOM_SWEEP(sweep_orm_plan_target, sql_q, 1);
  /* 2. Single-shot OOM sweep (fails only step k) */
  ASSERT_OOM_SWEEP(sweep_orm_plan_target, sql_q, 0);
  PASS();
}
```

#### Pattern B — Macro-Hooked `malloc` / `free` Bridges & Heap Budgets

When testing C modules that use compile-time `MYLIB_MALLOC(sz)` / `MYLIB_FREE(p)` macros instead of an allocator struct, bridge them to `TRACK_ALLOC` / `TRACK_FREE`:

```c
static void *oom_bridge_malloc(size_t sz) {
  void *p = NULL;
  greatest_err_t rc = TRACK_ALLOC(sz, &p);
  return rc == GREATEST_ERR_SUCCESS ? p : NULL;
}

static void oom_bridge_free(void *p) {
  greatest_err_t rc = TRACK_FREE(p);
  /* Double-frees record into greatest_info.oom.invalid_frees and fail
   * greatest_oom_check_leaks() / ASSERT_NO_LEAKS() automatically! */
  if (rc != GREATEST_ERR_SUCCESS) {
    return;
  }
}
```

- **Targeted OOM & Ceiling Rules:**
  - `greatest_oom_reset()` — clears rules, active slots, and counters before manual fault tests.
  - `greatest_oom_fail_after(k, sticky)` — fails the `k`-th (1-based) allocation.
  - `greatest_oom_fail_every(period)` — fails every `period`-th allocation.
  - `greatest_oom_set_max_single(bytes)` — fails any single request `> bytes`.
  - `greatest_oom_set_budget(bytes)` — enforces a total live heap ceiling (ideal for verifying embedded / MS-DOS memory footprints).
  - `ASSERT_ZERO_ALLOCS(stmt)` / `ASSERT_MAX_ALLOCS(max_n, stmt)` / `ASSERT_MAX_PEAK_BYTES(max_bytes, stmt)` / `ASSERT_NO_LEAKS()`.

---

### 4. Recipe: LIFO `DEFER`, Non-Fatal `EXPECT_*` & Failure Breadcrumbs

1. **Always register test cleanups immediately via `DEFER(cb, resource)`:**
   If a fatal `ASSERT_*` fails halfway through a test, `greatest_test_post()` drains registered `DEFER` callbacks in **reverse (LIFO)** order before `teardown`, preventing cascading leaks across tests.
2. **Use `EXPECT_*` when checking multiple independent fields of a response/layout:**
   For example, inspect HTTP status, `Content-Type`, `Content-Length`, and body together with `EXPECT_EQ_INT`, `EXPECT_SPAN_CASE_EQ`, and `EXPECT_TEXT_EQ` so one test run reports all broken fields at once, while using fatal `ASSERT_NOT_NULL(resp)` on preconditions that cannot safely be dereferenced.
3. **Wrap reusable assertion sub-functions in `CHECK_CALL(...)` and loops in `SCOPED_TRACE_BEGIN` / `SCOPED_TRACE_END`:**
   ```c
   TEST assert_valid_header_helper(const char *raw, size_t len) {
     ASSERT_NOT_NULL(raw);
     ASSERT_GT(len, 0U);
     PASS();
   }

   TEST test_header_batch(void) {
     SCOPED_TRACE_BEGIN("batch_item_0");
     CHECK_CALL(assert_valid_header_helper("Host: localhost", 15U));
     SCOPED_TRACE_END();
     PASS();
   }
   ```

---

### 5. Domain-Specific Testing Recipes

#### A. HTTP Clients, HTTP Servers & Wire Protocols (`greatest_mock_stream_t` + `greatest_vclock_t` + Spans)

Test chunked / 1-byte TCP segmentation, mid-stream socket resets, non-NUL header slices, and retry backoffs deterministically:

```c
TEST test_http_chunked_wire_and_timeout(void) {
  static const char wire_rx[] = "HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nOK";
  greatest_mock_stream_t stream;
  greatest_vclock_t clk;
  char rx_accum[64];
  unsigned char tx_wire[32];
  size_t total_rx = 0U;
  size_t got = 0U;
  unsigned long elapsed_ms = 0UL;

  /* Force every read() to return at most 3 bytes (partial recv simulation) */
  MOCK_STREAM_INIT(&stream, wire_rx, strlen(wire_rx), tx_wire, sizeof(tx_wire));
  MOCK_STREAM_SET_CHUNKING(&stream, 3U, 4U);

  for (;;) {
    MOCK_STREAM_READ(&stream, &rx_accum[total_rx], sizeof(rx_accum) - total_rx,
                     &got);
    if (got == 0U) {
      break;
    }
    total_rx += got;
  }
  ASSERT_STR_SPAN_EQ(wire_rx, rx_accum, total_rx);
  ASSERT_SPAN_CASE_EQ("content-length", 14U, &rx_accum[17], 14U);

  /* Advance virtual monotonic clock by 1500 ms in 0 ms real time */
  VCLOCK_INIT(&clk, 0UL, 0UL);
  VCLOCK_ADVANCE_MS(&clk, 1500UL);
  VCLOCK_NOW_MS(&clk, &elapsed_ms);
  ASSERT_EQ_ULONG(1500UL, elapsed_ms);
  PASS();
}
```

To test mid-stream `ECONNRESET` / `EIO` handling, call `MOCK_STREAM_INJECT_FAULT(&stream, fail_at_op_1_based, GREATEST_ERR_IO)` before invoking your parser.

#### B. ORM Frameworks & Middleware Pipelines (`greatest_spy_t` + `RUN_TABLE` + `ASSERT_TEXT_EQ`)

- Record hook/SQL execution order into a zero-allocation `greatest_spy_t` and verify in one line per event:
  ```c
  greatest_spy_t spy;
  SPY_INIT(&spy);
  SPY_RECORD(&spy, "BEGIN");
  SPY_RECORD(&spy, "INSERT");
  SPY_RECORD(&spy, "COMMIT");
  ASSERT_SPY_CSV(&spy, "BEGIN,INSERT,COMMIT");
  ```
- Compare generated multi-line SQL migrations or JSON responses with `ASSERT_TEXT_EQ(expected_sql, actual_sql)` for O(1)-stack `Line L, Col C` caret diffs.
- Use `RUN_TABLE(rows, count, name_field, test_fn)` for dialect/type-mapping matrices in pure C89.

#### C. Native & Rendered UI Frameworks + CSS Engines (Rects, `8.3` Snapshots & RGBA Heatmaps)

- **Layout Boxes & Float Sanity:** Use `ASSERT_FINITE(val)` and `ASSERT_RECT_IN_RANGE(exp_rect, got_rect, 0.05)` (rejects `NaN` automatically without `-lm`).
- **Golden Layout / Computed-Style Snapshots:** Use FAT16 `8.3`-compatible filenames (`"CSS_01.TXT"`, `"LAY_01.BIN"`) with `ASSERT_SNAPSHOT_TEXT(path, dumped_tree)` or `ASSERT_SNAPSHOT_BIN(path, bytes, len)`. Regenerate baselines via `./test_bin -u`.
- **Software-Rendered Framebuffer Tolerance (`#if GREATEST_USE_DISPLAY`):**
  Always wrap `ASSERT_PIXELS_NEAR(&exp_view, &got_view, max_channel_delta, max_bad_pixels)` in `#if GREATEST_USE_DISPLAY ... #endif` so the same test suite compiles cleanly on headless 16-bit MS-DOS (`GREATEST_USE_DISPLAY == 0`) while rendering full `16x8` ASCII diff heatmaps on desktop/CI targets.

#### D. CI / IDE Structured Reporters, Environment Auto-Detection & CTest `<DartMeasurement>` Telemetry

- **13 Zero-Allocation C89 Reporters (`greatest_output_fmt_t`):**
  Select via CLI flags (`--tap`, `--tap14`, `--junit`, `--sonarqube`, `--subunit`, `--dejagnu`, `--teamcity`, `--github`, `--json`, `--ctrf`, `--gtest-json`, `--sarif`, plus `--<fmt>-file <PATH>`), environment variables (`GREATEST_OUTPUT=<fmt>|auto`, `GREATEST_OUTPUT_FILE=<PATH>`, `GTEST_OUTPUT=xml|json[:<PATH>]`, plus automatic `TEAMCITY_VERSION` / `TEAMCITY_PROCESS_FLOW_ID` detection in `greatest_apply_env()`), GoogleTest IDE adapter flags (`--gtest_list_tests`, `--gtest_filter=Suite.Test`, `--gtest_output=xml|json[:<PATH>]`), or programmatically via `greatest_set_output_format(fmt)` / `greatest_open_report_file("CTRF_01.JSN", GREATEST_OUTPUT_CTRF)` (always use uppercase FAT16 `8.3` paths when targeting MS-DOS / QEMU).
- **CTest / CDash Inline Measurements (`--ctest-dart` / `EMIT_DART_*`):**
  ```c
  EMIT_DART_INT("PeakSlots", 12);
  EMIT_DART_FLOAT("FrameTimeMs", 1.25);
  EMIT_DART_TEXT("Renderer", "software-rgba8888");
  ```

---

### 6. Critical Agent Pitfalls to Avoid

1. **Never allocate `greatest_run_info` on the stack:**
   `sizeof(greatest_run_info)` is several KiB and will overflow the 16 KiB MS-DOS stack (`option stack=16384`). Always allocate saved/sub-runner contexts on the heap via `greatest_alloc_run_info(&saved)` and free via `greatest_free_run_info(saved)`.
2. **Keep temporary & golden test filenames strict FAT16 `8.3`:**
   Use uppercase `8.3` names (`"SNAP_01.TXT"`, `"JUNIT01.XML"`, `"REP_01.JSN"`) whenever tests may execute under OpenWatcom MS-DOS / QEMU, and `remove(...)` temporary files on test completion.
3. **Remember `ASSERT_*` and `EXPECT_*` increment `greatest_info.assertions`:**
   When inspecting `greatest_info.assertions` in meta-tests, read it into a local variable *before* executing another `ASSERT_*` macro.
4. **Never `#include <windows.h>`, never define `_CRT_SECURE_NO_WARNINGS`, and never add `-Wno-*` or `#pragma warning(disable: ...)`:**
   Use `#if defined(_MSC_VER)` Safe CRT functions (`sprintf_s`, `_snprintf_s`, `strcpy_s`, `memcpy_s`, `fopen_s`) with standard C89 `#else` fallbacks.

---

## Part II: Maintaining & Extending `greatest.h` Itself

### 1. Modular Source of Truth & Amalgamation Rules

**Never hand-edit root [greatest.h](file:///Users/samuel/repos/greatest/greatest.h) directly.** Edit the modular headers in `include/greatest/` and run [amalgamate.cmake](file:///Users/samuel/repos/greatest/cmake/amalgamate.cmake):

| Module | Responsibility |
| :--- | :--- |
| [01_prologue.h](file:///Users/samuel/repos/greatest/include/greatest/01_prologue.h) | Guarded C89 `#include`s (`/* clang-format off/on */`), `NO_DISCARD`, `GREATEST_IS_MSDOS` |
| [02_config.h](file:///Users/samuel/repos/greatest/include/greatest/02_config.h) | Compile-time `#ifndef` options, Safe CRT wrappers, format macros, Win32 QPC & lock macros |
| [03_types.h](file:///Users/samuel/repos/greatest/include/greatest/03_types.h) | `greatest_err_t`, `greatest_output_fmt_t`, structs, callback typedefs, `greatest_run_info` |
| [04_api.h](file:///Users/samuel/repos/greatest/include/greatest/04_api.h) | All exported `NO_DISCARD` function declarations with full Doxygen `@brief`/`@param`/`@return` |
| [05_macros_core.h](file:///Users/samuel/repos/greatest/include/greatest/05_macros_core.h) | `SUITE`, `TEST`, `RUN_TEST*`, `RUN_TABLE`, `RUN_OOM_TEST`, `DEFER`, `CHECK_CALL`, `SHUFFLE_*` |
| [06_macros_assert.h](file:///Users/samuel/repos/greatest/include/greatest/06_macros_assert.h) | Fatal `GREATEST_ASSERT*` macros (compact 16-bit & full stringified forms) |
| [07_macros_expect.h](file:///Users/samuel/repos/greatest/include/greatest/07_macros_expect.h) | Non-fatal `GREATEST_EXPECT*` macros (compact 16-bit & full stringified forms) |
| [08_impl_core.h](file:///Users/samuel/repos/greatest/include/greatest/08_impl_core.h) | Core runner, filtering, table-driven CLI parser, PRNG shuffler, defer & trace stacks |
| [09_impl_oom.h](file:///Users/samuel/repos/greatest/include/greatest/09_impl_oom.h) | Tracked OOM allocator, vtable callbacks, leak checker, `greatest_run_oom_sweep` |
| [10_impl_diffs.h](file:///Users/samuel/repos/greatest/include/greatest/10_impl_diffs.h) | Float/rect, escaped spans, text line:col diff, 64B chunked snapshots, RGBA heatmaps |
| [11_impl_mocks.h](file:///Users/samuel/repos/greatest/include/greatest/11_impl_mocks.h) | `greatest_vclock_t`, `greatest_mock_stream_t`, `greatest_spy_t` |
| [12_impl_reporters.h](file:///Users/samuel/repos/greatest/include/greatest/12_impl_reporters.h) | Shared XML/JSON/TC/GH escapers + TAP v13/v14, JUnit, SonarQube, Subunit v1, DejaGnu emitters |
| [13_impl_reporters_json_ci.h](file:///Users/samuel/repos/greatest/include/greatest/13_impl_reporters_json_ci.h) | TeamCity, GitHub, JSON, CTRF, GTest JSON, SARIF, CDash Dart, wall-clock, context swap, spinlocks, globals |
| [14_epilogue.h](file:///Users/samuel/repos/greatest/include/greatest/14_epilogue.h) | `GREATEST_MAIN_BEGIN`/`END` and `GREATEST_USE_ABBREVS` shorthand `#define`s |

**Three Critical Amalgamator Invariants enforced by `cmake/amalgamate.cmake`:**
1. **Zero `#` preprocessor directives inside `08_impl_core.h`..`13_impl_reporters_json_ci.h`:** `cmake/amalgamate.cmake` auto-synthesizes `#define GREATEST_MAIN_DEFS() ...` directly from `08_impl`..`13_impl`. Place all `#if defined(_MSC_VER)` / `#if GREATEST_USE_TIME` / `#if defined(_WIN32)` conditionals in `02_config.h` helper macros.
2. **Last statement of `13_impl_reporters_json_ci.h` must end with `;`** (`greatest_run_info greatest_info;`) so `GREATEST_MAIN_DEFS();` at caller file scope never produces an extra top-level `;` under `-Wpedantic`.
3. **Every string literal must be `<= 509` characters** to satisfy ISO C90 `-Werror=overlength-strings` (split multi-line banners like `greatest_usage` across separate `static const char partN[]` arrays formatted via `"%s%s"`).

### 2. Required Verification Checklist Before Completing Any Change

Run all of the following commands and ensure **100.0% Doc Coverage** and **100.0% `gcovr` Line, Function, and Branch Coverage** (and **NEVER run `git push`**):

```sh
# 1. Amalgamate with native CMake, format with LLVM style, and verify zero drift / zero C89 violations
cmake -P cmake/amalgamate.cmake
fd -eh -ec -x clang-format -i --style=LLVM
cmake -DGREATEST_AMALGAMATE_CHECK=ON -P cmake/amalgamate.cmake

# 2. Build & run GCC Debug + Coverage suite and enforce 100% line & 100% branch coverage
cmake --build build_gcc
ctest --test-dir build_gcc --output-on-failure
gcovr -r . build_gcc --config gcovr.cfg --gcov-ignore-parse-errors=all \
  --print-summary --fail-under-line 100 --fail-under-branch 100

# 3. Build & run Clang C + C++ suite
cmake --build build_clang
ctest --test-dir build_clang --output-on-failure

# 4. Build & run MSVC under Wine (Shared /MDd + Static /MTd + LTO + /RTCs + /RTC1)
sh ~/repos/c-ci/build_msvc_wine.sh

# 5. Refresh and verify 100% Doc Coverage & 100% Test Coverage badges in README.md
python3 scripts/update_shields.py
```
