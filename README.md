# greatest

[![CI](https://github.com/SamuelMarks/greatest/actions/workflows/ci.yml/badge.svg)](https://github.com/SamuelMarks/greatest/actions/workflows/ci.yml)
[![Doc Coverage](https://img.shields.io/badge/docs-100%25-brightgreen.svg)](#)
[![Test Coverage](https://img.shields.io/badge/coverage-100%25-brightgreen.svg)](#)

A strict **ISO C90 (ANSI C89)**, **100% single-header** unit testing, fault-injection, OOM-mocking, and structured-reporting framework for C and C++.

Originally forked from Scott Vokes's [`silentbicycle/greatest`](https://github.com/silentbicycle/greatest) (v1.5.0, [ISC License](https://opensource.org/licenses/ISC)), this edition preserves the zero-build-step `#include "greatest.h"` ergonomics while adding **universal `NO_DISCARD` error-enum percolation**, **exhaustive `1..N` OOM fault-sweep testing**, **LIFO `DEFER` cleanups**, **non-fatal `EXPECT_*` assertions**, **rich typed/span/text/snapshot/RGBA-heatmap comparators**, **deterministic virtual clocks, chunked fault streams, and call-order spies**, and **13 native zero-allocation test reporters** (Classic, TAP v13, TAP v14, JUnit XML, SonarQube XML, Subunit v1, DejaGnu, TeamCity, GitHub Actions, JSON, CTRF JSON, GoogleTest JSON, and OASIS SARIF v2.1.0, plus CTest/CDash `<DartMeasurement>` emitters)—all verified at **100.0% Doxygen coverage** and **100.0% `gcovr` line, function, and branch coverage**.

---

## Supported Compilers & Targets

| Target Family | Verified Toolchains & Modes |
| :--- | :--- |
| **Windows / MSVC** | MSVC 2005 (`_MSC_VER == 1400`), MSVC 2022, MSVC 2026 (native & Wine); `/W4 /WX -permissive-`; Static (`/MT`, `/MTd`) & Shared (`/MD`, `/MDd`) CRT; `/RTC1`, `/RTCs`, `/RTCu`; `UNICODE` & `ANSI`; **zero `<windows.h>`**; **Safe CRT** (`fprintf_s`, `printf_s`, `memcpy_s`, `fopen_s`) without `_CRT_SECURE_NO_WARNINGS` |
| **16-bit MS-DOS** | OpenWatcom `wcl` (`-mm -zm -zc -zt=128 -w4 -we`, 16 KiB stack, 64 KiB `DGROUP`, FAT16 `8.3` snapshots/reports, QEMU test execution) |
| **POSIX / Unix / macOS** | GCC & Clang (`-std=c90 -Werror -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wconversion -Wsign-conversion -Wcast-align -Wundef -Wpointer-arith -Wcast-qual -Wwrite-strings -Wstrict-prototypes -Wold-style-definition -Wmissing-prototypes -Wmissing-declarations -Wdeclaration-after-statement`), LTO |
| **MinGW / Cygwin / WASM** | MinGW32 / MinGW-w64, Cygwin `-std=c90`, Emscripten WebAssembly (auto-defaults `GREATEST_USE_TIME=0`) |
| **C++ Interop** | C++98 through C++23 (single `extern "C"` wrapper, `[[nodiscard]]` on C++17+ / C23+) |

> [!TIP]
> Building or maintaining tests with an AI coding agent? See [AGENTS.md](file:///Users/samuel/repos/greatest/AGENTS.md) for copy-pasteable C89 recipes covering OOM sweeps, mock streams, virtual clocks, spies, golden snapshots, and 100% branch-coverage fault injection.

---

## How This Fork Differs from Upstream `silentbicycle/greatest` (v1.5.0)

Upstream `silentbicycle/greatest` v1.5.0 is a ~800-line monolithic C89 test runner with a Unix `Makefile`, basic assertions, CLI filtering/shuffling, and external POSIX `awk` scripts (`contrib/entapment`, `contrib/greenest`) for TAP and ANSI color post-processing. This fork retains 100% single-header drop-in distribution ([greatest.h](file:///Users/samuel/repos/greatest/greatest.h)) and the ISC license, while upgrading every API to hardened, zero-warning, enum-percolating C89, amalgamating from modular headers via pure native CMake, embedding 13 zero-allocation CI/IDE/toolchain reporters directly in C89, and adding first-class testing/mocking subsystems for HTTP clients/servers, ORMs, and native/rendered UI + CSS engines.

### 1. Breaking API & Signature Upgrades (Migration Guide from Upstream v1.5.0)

Every non-void, non-math function is annotated with `NO_DISCARD` (`[[nodiscard]]` on C23+/C++17+, `__attribute__((warn_unused_result))` on Clang/GCC, `_Check_return_` on MSVC) and returns `greatest_err_t` (or `greatest_test_res` for `TEST` functions). Computed outputs are returned via validated `out_*` pointers, with **zero `(void)` discards** anywhere in the header or test suites.

| Construct | Upstream `silentbicycle/greatest` v1.5.0 | This Fork (`SamuelMarks/greatest`) |
| :--- | :--- | :--- |
| **Error return policy** | Mix of `void`, `int`, raw pointers, and `(void)` casts | Universal `NO_DISCARD` + `greatest_err_t` under the hood; **zero extra lines in macro mode** |
| **Suite definition** | `SUITE(s) { RUN_TEST(t); }` (`void`) | `SUITE(s) { RUN_TEST(t); }` (`void`, identical line count; `greatest_err_t` percolates via `greatest_info.suite_err` + `SUITE_TRY`) |
| **`greatest_setup_cb` / `greatest_teardown_cb`** | `void cb(void *udata)` | Zero-return `SETUP_CB(fn)` / `SETUP_CB_ARG(fn, arg)` / `TEARDOWN_CB*` / `DEFER_CB` / `DEFER_FREE(ptr)` macros (wrapping `greatest_err_t cb(void *udata)`) |
| **`greatest_equal_cb`** | `int cb(const void *expd, const void *got, void *udata)` | `EQUAL_CB(fn, exp, got)` / `EQUAL_CB_UDATA(...)` macros (wrapping `greatest_err_t cb(..., int *out_equal)`) |
| **`greatest_printf_cb`** | `int cb(const void *t, void *udata)` | `PRINTF_CB(fn, val)` / `PRINTF_CB_UDATA(...)` macros (wrapping `greatest_err_t cb(const void *t, void *udata)`) |
| **`greatest_enum_str_fun`** | `const char *fn(int value)` | `ENUM_STR_CB(fn, val)` macro returning `const char *` (wrapping `greatest_err_t fn(int, const char **out_str)`) |
| **Runner state queries** | `int greatest_all_passed(void)` / `unsigned int greatest_get_verbosity(void)` | `ALL_PASSED()` / `GET_VERBOSITY()` / `GET_REPORT(&rep)` 1-line macros (wrapping `greatest_err_t` APIs) |
| **Runner & mock mutators** | `void greatest_init(void)`, `void greatest_set_*` | 1-line `GREATEST_INIT()`, `SET_*`, `TRY()`, `OOM_*`, `SPY_*`, `VCLOCK_*`, `MOCK_STREAM_*`, `EMIT_DART_*` macros (wrapping `NO_DISCARD greatest_err_t` APIs) |
| **Runner instantiation** | `GREATEST_MAIN_DEFS();` macro only | Either `#define GREATEST_IMPLEMENTATION` before `#include "greatest.h"` **or** `GREATEST_MAIN_DEFS();` (auto-synthesized identically by `cmake/amalgamate.cmake`) |

### 2. Correctness, Safety & Portability Bug Fixes Over Upstream

- **IEEE-754 `NaN` & Negative Tolerance Fix in `ASSERT_IN_RANGE`:** Upstream compared `EXP - GOT > TOL`, which evaluates to `false` when `EXP`, `GOT`, or `TOL` is `NaN`, causing `NaN` results to **silently pass**! Both `ASSERT_IN_RANGE` and `EXPECT_IN_RANGE` now explicitly reject `NaN` (`v != v`) in any operand as well as negative tolerances (`TOL < 0`).
- **Bounded `ASSERT_STRN_EQ` Mismatch Printing:** Upstream's `greatest_string_printf_cb` ignored its `udata` length parameter (`(void)udata;`) and printed `%s`, reading out-of-bounds on non-NUL-terminated buffers when `ASSERT_STRN_EQ` failed. This fork formats `%.*s` bounded to `*size`.
- **MSVC Safe CRT, AppleClang Deprecation-Clean Formatting & Zero Warning Suppressions:** Uses `fprintf_s`, `printf_s`, `sprintf_s`, `memcpy_s`, and `fopen_s` under `#if defined(_MSC_VER)` with pure ISO C89 fallbacks elsewhere (including pure C89 base-10 integer formatting rather than `sprintf`, avoiding macOS SDK `-Werror,-Wdeprecated-declarations` in both C and C++), `GREATEST_WHILE_0` to eliminate MSVC `C4127` (`conditional expression is constant`), and portable format macros (`GREATEST_INT64_FMT` `"%I64d"` vs `"%lld"`/`"%ld"`, `GREATEST_SIZE_FMT` `"%Iu"` vs `"%lu"`). Compiles cleanly with **zero** `_CRT_SECURE_NO_WARNINGS`, **zero** `#pragma warning(disable: ...)`, and **zero** `-Wno-*`.
- **16-Bit MS-DOS & Emscripten Support:** Auto-enables `GREATEST_COMPACT_ASSERT_STRINGS=1`, compact tracking tables, and `GREATEST_USE_DISPLAY=0` on 16-bit OpenWatcom DOS targets to stay well inside the 64 KiB `DGROUP` and 16 KiB stack limits; auto-defaults `GREATEST_USE_TIME=0` on `__EMSCRIPTEN__`.

### 3. Reporting, Build Tooling & Amalgamation Deviations Over Upstream

- **13 Built-In Zero-Allocation Reporters vs. External Unix `awk` Pipelines:**
  Upstream `silentbicycle/greatest` outputs only classic human-readable text and depends on piping `stdout` through external POSIX `awk` scripts (`contrib/entapment` for TAP and `contrib/greenest` for ANSI color)—which cannot run natively on MS-DOS, bare Windows `cmd.exe`, QEMU serial logs, or embedded harnesses, and provides no XML, JSON, SARIF, or IDE protocol support. This fork embeds **13 zero-heap, O(1)-stack C89 streaming reporters** (`Classic` + native `--color`, `TAP v13`, `TAP v14` with YAML diagnostics, `JUnit XML`, `SonarQube Generic Execution XML`, `Subunit v1`, `DejaGnu`, `TeamCity` service messages, `GitHub Actions` workflow commands, custom `JSON`, `CTRF JSON`, `GoogleTest JSON`, and `SARIF v2.1.0`) plus direct `--<fmt>-file <PATH>` (`8.3`-safe) file output and **CTest / CDash `<DartMeasurement>`** telemetry (`--ctest-dart`, `greatest_emit_dart_int`/`float`/`text`) directly inside `greatest.h`.
  *(Formats requiring non-C89 binary framing, OS 128-bit UUID/UTC syscalls, multi-file non-`8.3` directories, or full-run heap buffering prior to root-tag emission—such as Subunit v2 binary, Visual Studio `.trx`, Allure multi-file JSON, and NUnit/CppUnit XML—are intentionally excluded so every reporter streams in O(1) memory on 16-bit MS-DOS.)*
- **Modular Headers + Pure Native CMake Amalgamator vs. Hand-Edited Monolith:**
  Upstream edits a single monolithic `greatest.h` by hand and ships only a `Makefile`. While downstream consumers still drop in the single committed [greatest.h](file:///Users/samuel/repos/greatest/greatest.h) (or consume `greatest::greatest` via `FetchContent_MakeAvailable`), this fork's source of truth is split across 14 modular headers (`include/greatest/01_prologue.h`..`14_epilogue.h`) assembled by a **pure native CMake script** ([amalgamate.cmake](file:///Users/samuel/repos/greatest/cmake/amalgamate.cmake)) with **zero Python or external interpreter dependency**. During amalgamation, CMake auto-synthesizes `#define GREATEST_MAIN_DEFS()` from the `#if defined(GREATEST_IMPLEMENTATION)` body and mechanically verifies zero `//` comments, zero `(void)` discards, zero `#include <windows.h>`, and single `extern "C"` / `clang-format off` guards.

### 4. Feature Matrix: Upstream v1.5.0 vs. This Fork

| Capability | Upstream v1.5.0 | This Fork |
| :--- | :---: | :---: |
| Single-header C89 drop-in (`greatest.h`) | Yes (hand-edited monolith) | **Yes** (amalgamated from `include/greatest/01..14` via pure native CMake `cmake/amalgamate.cmake`) |
| CMake `INTERFACE` package (`FetchContent_MakeAvailable`) | No (`Makefile` only) | **Yes** (`greatest::greatest` + matrix toggles for CRT, UNICODE/ANSI, LTO, `/RTC*`, DOS) |
| Doc & line/function/branch test coverage | Partial | **100.0% Doxygen / 100.0% Line, Function & Branch (`gcovr`)** |
| First-class OOM allocator, leak/double-free tracker & vtable | No | **Yes** (`TRACK_ALLOC`/`CALLOC`/`REALLOC`/`FREE`, `greatest_allocator_t`, `ASSERT_NO_LEAKS`) |
| Exhaustive `1..N` OOM fault-sweep runner | No | **Yes** (`RUN_OOM_TEST`, `ASSERT_OOM_SWEEP`, `greatest_run_oom_sweep`) |
| Heap allocation & peak-byte budget assertions | No | **Yes** (`ASSERT_ZERO_ALLOCS`, `ASSERT_MAX_ALLOCS`, `ASSERT_MAX_PEAK_BYTES`) |
| Per-test LIFO `DEFER` cleanup stack | No | **Yes** (`DEFER(cb, udata)` runs LIFO on `PASS`/`FAIL`/`SKIP`/`longjmp`) |
| Non-fatal `EXPECT_*` assertions | No | **Yes** (full `EXPECT_*` mirror of all `ASSERT_*` macros) |
| Suite-level setup/teardown hooks | No | **Yes** (`SET_SUITE_SETUP`, `SET_SUITE_TEARDOWN`) |
| `CHECK_CALL` failure call-stack breadcrumbs & scoped traces | No | **Yes** (automatic helper trace unwinding + `SCOPED_TRACE_BEGIN`/`END`) |
| Conditional runtime skip guard | No | **Yes** (`SKIP_IF(cond, reason)`) |
| Single-evaluation typed assertions (`INT`..`U64`, `SIZE`, `PTR`, `OK`) | No (`ASSERT_EQ_FMT` double-evals) | **Yes** (`ASSERT_EQ_INT`, `UINT`, `LONG`, `ULONG`, `I64`, `U64`, `SIZE`, `PTR`, `NULL`, `NOT_NULL`, `OK`) |
| Pure C89 `ASSERT_FINITE`, `ASSERT_NAN` & 2D `ASSERT_RECT_IN_RANGE` | No | **Yes** (zero `<math.h>` / `-lm` dependency) |
| Non-NUL string spans (`ptr, len`) & case/substring assertions | No | **Yes** (`ASSERT_SPAN_EQ`, `ASSERT_SPAN_CASE_EQ`, `ASSERT_STR_SPAN_EQ`, `ASSERT_STRCASE_EQ`, `CONTAINS`/`PREFIX`/`SUFFIX`) |
| O(1)-stack `Line L, Col C` caret multi-line text diff | No | **Yes** (`ASSERT_TEXT_EQ` with visible `\r` / `\t` markers) |
| Streaming `8.3`-safe golden file snapshots (`-u`) | No | **Yes** (`ASSERT_SNAPSHOT_TEXT`, `ASSERT_SNAPSHOT_BIN`, 64-byte stack chunks) |
| RGBA8888 pixel tolerance + dirty bbox + `16x8` ASCII heatmap | No | **Yes** (`ASSERT_PIXELS_NEAR`, `#if GREATEST_USE_DISPLAY`) |
| Strict-C89 parametric table runner (no C99 `__VA_ARGS__` needed) | Manual loop | **Yes** (`RUN_TABLE`, `RUN_TEST_WITH_SUFFIX`) |
| Deterministic virtual clock, chunked fault stream & call spy | No | **Yes** (`greatest_vclock_t`, `greatest_mock_stream_t`, `greatest_spy_t` + `ASSERT_SPY_CSV`) |
| Built-in CI/IDE/toolchain reporters (`greatest_output_fmt_t`) | Classic text only (+ external Unix `awk` scripts) | **Yes** (13 native zero-alloc C89 formats: Classic + `--color`, TAP v13/v14, JUnit, SonarQube, Subunit v1, DejaGnu, TeamCity, GitHub Actions, JSON, CTRF, GoogleTest JSON, SARIF v2.1.0 + `--<fmt>-file`) |
| CTest / CDash `<DartMeasurement>` telemetry | No | **Yes** (`--ctest-dart`, `greatest_set_ctest_dart`, `greatest_emit_dart_int`/`float`/`text`) |
| CLI shuffle seed (`-S`) & repeat count (`-R`) | Hardcoded seed | **Yes** (`-S <seed>` + `[seed: N]` on failure, `-R <count>`) |
| No-`<windows.h>` wall-clock timer & runner spinlock / context swap | No | **Yes** (`greatest_wall_time_ms`, `ASSERT_COMPLETED_WITHIN_MS`, `greatest_swap_run_info`, `greatest_lock_acquire`/`release`) |

---

## Quick Start & Integration

### 1. Drop-In Single Header (Strict ISO C89)

Copy [greatest.h](file:///Users/samuel/repos/greatest/greatest.h) into your include path. Instantiate the runner definitions in **exactly one** C/C++ translation unit using either `GREATEST_MAIN_DEFS();` or `#define GREATEST_IMPLEMENTATION` before `#include "greatest.h"`:

```c
/* clang-format off */
#include <stdlib.h>
#include "greatest.h"
/* clang-format on */

TEST layout_and_parse_example(void) {
  char *buf = (char *)malloc(32U);
  greatest_rect_t exp_box;
  greatest_rect_t got_box;

  ASSERT_NOT_NULL(buf);
  DEFER_FREE(buf);

  exp_box.x = 10.0;
  exp_box.y = 20.0;
  exp_box.w = 100.0;
  exp_box.h = 40.0;
  got_box = exp_box;
  got_box.w = 100.25;

  ASSERT_EQ_INT(4, 2 + 2);
  ASSERT_SPAN_CASE_EQ("Content-Type", 12U, "content-type: text/html", 12U);
  EXPECT_STR_PREFIX("https://example.com/v1", "https://");
  ASSERT_RECT_IN_RANGE(exp_box, got_box, 0.5);
  PASS();
}

SUITE(core_suite) { RUN_TEST(layout_and_parse_example); }

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(core_suite);
  GREATEST_MAIN_END();
}
```

For multi-file test suites, `#include "greatest.h"` (without `GREATEST_MAIN_DEFS()` / `GREATEST_IMPLEMENTATION`) in each suite `.c` file, declare external suites with `SUITE_EXTERN(other_suite);` in `main.c`, and invoke `RUN_SUITE(other_suite);`.

### 2. CMake Integration (`FetchContent_MakeAvailable`)

`greatest` exports a side-effect-free `INTERFACE` target (`greatest::greatest`) requiring zero build steps or Python tooling for downstream consumers:

```cmake
include(FetchContent)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY https://github.com/SamuelMarks/greatest.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(greatest)

add_executable(my_tests tests/main.c)
target_link_libraries(my_tests PRIVATE greatest::greatest)
```

When building `greatest` itself as a top-level CMake project (`PROJECT_IS_TOP_LEVEL`), the following matrix options are supported:

| CMake Option | Values | Description |
| :--- | :--- | :--- |
| `GREATEST_CRT_LINKAGE` / `GREATEST_USE_STATIC_CRT` | `Static` (`/MT`, `/MTd`), `Shared` (`/MD`, `/MDd`) | Selects MSVC C runtime linkage |
| `GREATEST_CHARSET` / `GREATEST_USE_UNICODE` | `UNICODE` (`-DUNICODE -D_UNICODE`), `ANSI` (`-D_MBCS`) | Selects character set macros |
| `GREATEST_THREADING` / `GREATEST_MULTI_THREADED` | `Multi` (`GREATEST_MULTI_THREADED=1`), `Single` (`GREATEST_SINGLE_THREADED=1`) | Enables atomic spinlocks vs zero-overhead single-threaded mode |
| `GREATEST_ENABLE_LTO` | `ON` / `OFF` | Enables interprocedural Link-Time Optimization |
| `GREATEST_MSVC_RTC` | `RTC1`, `RTCs`, `RTCu`, `OFF` | Configures MSVC debug stack-frame & uninitialized-variable runtime checks |
| `GREATEST_COVERAGE` | `ON` / `OFF` | Enables `--coverage` (`-fprofile-arcs -ftest-coverage`) instrumentation |

---

## Complete Assertion & Non-Fatal `EXPECT_*` Reference

Every `ASSERT*` macro has:
1. A custom-message form ending in `m` taking `MSG` as its first argument (e.g., `ASSERT_EQ_INTm("bad status", 200, code)`).
2. A **non-fatal `EXPECT*` counterpart** (and `EXPECT*m`) that records the failure, prints an immediate `EXPECT FAIL` diagnostic, increments `greatest_info.current_test_failures`, and **continues executing the current test** (marking the test `FAIL` at teardown).

### Core Boolean, Relational, Enum & Custom-Type Assertions

| Fatal Macro | Non-Fatal Counterpart | Behavior |
| :--- | :--- | :--- |
| `ASSERT(COND)` | `EXPECT(COND)` | Passes when `COND` is non-zero |
| `ASSERT_FALSE(COND)` | `EXPECT_FALSE(COND)` | Passes when `COND` is zero |
| `ASSERT_EQ(EXP, GOT)` / `ASSERT_NEQ(EXP, GOT)` | `EXPECT_EQ` / `EXPECT_NEQ` | Relational `==` / `!=` comparison |
| `ASSERT_GT` / `ASSERT_GTE` / `ASSERT_LT` / `ASSERT_LTE` | `EXPECT_GT` / `GTE` / `LT` / `LTE` | Relational `>`, `>=`, `<`, `<=` comparisons |
| `ASSERT_EQ_FMT(EXP, GOT, FMT)` | `EXPECT_EQ_FMT(EXP, GOT, FMT)` | Compares `EXP == GOT`; prints `FMT` on mismatch (*note: re-evaluates args on failure; prefer `ASSERT_EQ_*` below*) |
| `ASSERT_ENUM_EQ(EXP, GOT, ENUM_STR)` | `EXPECT_ENUM_EQ(EXP, GOT, ENUM_STR)` | Compares enum ints; formats names via `greatest_enum_str_fun` |
| `ASSERT_EQUAL_T(EXP, GOT, TYPE_INFO, UDATA)` | `EXPECT_EQUAL_T(...)` | Compares & prints arbitrary structs via `greatest_type_info *` |
| `ASSERT_OR_LONGJMP(COND)` | *(fatal only, `#if GREATEST_USE_LONGJMP`)* | `longjmp`s out of nested helpers on failure (still drains `DEFER`!) |

### Single-Evaluation Typed Value Assertions

Each argument is evaluated **strictly once** into a C89 local variable and formatted on mismatch with platform-safe specifiers:

| Fatal Macro | Non-Fatal Counterpart | Storage Type & Format |
| :--- | :--- | :--- |
| `ASSERT_EQ_INT(EXP, GOT)` | `EXPECT_EQ_INT(EXP, GOT)` | `int` (`%d`) |
| `ASSERT_EQ_UINT(EXP, GOT)` | `EXPECT_EQ_UINT(EXP, GOT)` | `unsigned int` (`%u`) |
| `ASSERT_EQ_LONG(EXP, GOT)` | `EXPECT_EQ_LONG(EXP, GOT)` | `long` (`%ld`) |
| `ASSERT_EQ_ULONG(EXP, GOT)` | `EXPECT_EQ_ULONG(EXP, GOT)` | `unsigned long` (`%lu`) |
| `ASSERT_EQ_I64(EXP, GOT)` | `EXPECT_EQ_I64(EXP, GOT)` | `greatest_i64_t` (`%I64d` on MSVC, `%lld` / `%ld` elsewhere) |
| `ASSERT_EQ_U64(EXP, GOT)` | `EXPECT_EQ_U64(EXP, GOT)` | `greatest_u64_t` (`%I64u` on MSVC, `%llu` / `%lu` elsewhere) |
| `ASSERT_EQ_SIZE(EXP, GOT)` | `EXPECT_EQ_SIZE(EXP, GOT)` | `size_t` (`%Iu` on MSVC, `%lu` via `greatest_size_fmt_t` elsewhere) |
| `ASSERT_EQ_PTR(EXP, GOT)` | `EXPECT_EQ_PTR(EXP, GOT)` | `const void *` (`%p`) |
| `ASSERT_NULL(PTR)` / `ASSERT_NOT_NULL(PTR)` | `EXPECT_NULL` / `EXPECT_NOT_NULL` | Checks `PTR == NULL` / `PTR != NULL` |
| `ASSERT_OK(RC)` | `EXPECT_OK(RC)` | Checks `(int)(RC) == 0` (`GREATEST_ERR_SUCCESS` or any `0`-success enum) |

### IEEE-754 `NaN`-Safe Floating-Point & 2D Box Geometry (Zero `-lm` Dependency)

- `ASSERT_IN_RANGE(EXP, GOT, TOL)` / `EXPECT_IN_RANGE(EXP, GOT, TOL)`: Fails if any operand is `NaN`, if `TOL < 0`, or if `|EXP - GOT| > TOL`.
- `ASSERT_FINITE(VAL)` / `EXPECT_FINITE(VAL)`: Pure IEEE-754 arithmetic check rejecting `NaN`, `+Inf`, and `-Inf` without `<math.h>`.
- `ASSERT_NAN(VAL)` / `EXPECT_NAN(VAL)`: Passes if and only if `VAL` is IEEE-754 `NaN`.
- `ASSERT_RECT_IN_RANGE(EXP_RECT, GOT_RECT, TOL)` / `EXPECT_RECT_IN_RANGE(...)`: Single-evaluates two `greatest_rect_t { GREATEST_FLOAT x, y, w, h; }` structs by value and compares all 4 coordinates within `+/- TOL`.

### Strings, Non-NUL Spans, Multi-Line Caret Diffs & Memory Hexdumps

- `ASSERT_STR_EQ(EXP, GOT)` / `ASSERT_STRN_EQ(EXP, GOT, SIZE)`: Null-terminated and prefix-bounded C string comparisons (safe with `NULL` pointers).
- `ASSERT_STRCASE_EQ(EXP, GOT)`: ASCII case-insensitive C string equality.
- `ASSERT_STR_CONTAINS(HAYSTACK, NEEDLE)` / `ASSERT_STR_PREFIX(...)` / `ASSERT_STR_SUFFIX(...)`: Substring, prefix, and suffix assertions.
- `ASSERT_SPAN_EQ(EXP_P, EXP_L, GOT_P, GOT_L)` / `ASSERT_SPAN_CASE_EQ(...)`: Compares non-NUL-terminated slices (HTTP headers, lexer tokens, CSS spans) and prints escaped `\n`, `\r`, `\t`, `\xHH` output with `[len=N]`.
- `ASSERT_STR_SPAN_EQ(EXP_STR, GOT_P, GOT_L)`: Compares a null-terminated expected C string against a non-NUL `(ptr, len)` span.
- `ASSERT_TEXT_EQ(EXP, GOT)`: Zero-allocation, O(1)-stack (< 48 bytes) multi-line comparator that pinpoints the first divergence with `Line L, Col C`, renders `\r` and `\t` visibly for CRLF debugging, and prints a `^` column caret.
- `ASSERT_MEM_EQ(EXP, GOT, SIZE)`: Raw byte comparison printing a 16-byte-wide ASCII + hex diff dump highlighting mismatched rows (`X`) and bytes (`<`).

### Streaming `8.3` Golden Snapshots & RGBA8888 Framebuffer Heatmaps

- `ASSERT_SNAPSHOT_TEXT(PATH, STR)` & `ASSERT_SNAPSHOT_BIN(PATH, DATA, LEN)` (`#if GREATEST_USE_SNAPSHOTS`):
  Streams files in **64-byte stack chunks** (zero heap usage, FAT16 `8.3` filename compatible, using `fopen_s` on MSVC). Pass `-u` or `--update-snapshots` on the CLI (or call `greatest_set_update_snapshots(1)`) to create/update golden files.
- `ASSERT_PIXELS_NEAR(&EXP_IMG, &GOT_IMG, MAX_CHANNEL_DELTA, MAX_BAD_PIXELS)` (`#if GREATEST_USE_DISPLAY`, disabled automatically on headless MS-DOS):
  Compares two `greatest_image_view_t { const unsigned char *rgba; unsigned int width, height, stride; }` views. When more than `MAX_BAD_PIXELS` exceed `MAX_CHANNEL_DELTA`, prints the dirty bounding box `(min_x,min_y)..(max_x,max_y)`, maximum channel delta, and a `16x8` ASCII error-intensity heatmap (` .:-=+*#%@`).
- `ASSERT_COMPLETED_WITHIN_MS(MAX_MS, STMT)`: Measures `STMT` via `greatest_wall_time_ms()` (Win32 `QueryPerformanceCounter` without `<windows.h>`, or `clock()` elsewhere) and fails if elapsed time exceeds `MAX_MS`.

---

## First-Class OOM Mocking, Leak Tracking & Exhaustive Fault Sweeps

`greatest.h` includes a deterministic fault-injecting heap tracker (`greatest_oom_info_t`, sized to `32` live slots on 16-bit MS-DOS and `128` on 32/64-bit targets, overridable via `GREATEST_OOM_TRACK_SLOTS`) and an enum-percolating allocator vtable (`greatest_allocator_t`).

### Exhaustive `1..N` OOM Sweep Example

`greatest_run_oom_sweep()` (exposed via `RUN_OOM_TEST(cb, udata, sticky)` and `ASSERT_OOM_SWEEP(cb, udata, sticky)`) executes:
1. **Pass `0` (OOM disabled):** Runs `cb(udata)`, requires `GREATEST_ERR_SUCCESS`, records baseline allocation count `N`, and verifies zero leaks and zero invalid frees.
2. **Passes `1 .. N` (dynamically extending if recovery paths allocate):** Injects OOM at allocation `k` (either `sticky = 1` failing all subsequent allocations, or `sticky = 0` single-shot), requires `cb(udata)` to return either `GREATEST_ERR_OUT_OF_MEMORY` or `GREATEST_ERR_SUCCESS`, and enforces **zero leaked blocks and zero double/untracked frees** on every single unwind branch!

```c
static greatest_err_t build_packet_pair(void *udata) {
  greatest_allocator_t alloc;
  void *hdr = NULL;
  void *body = NULL;
  size_t body_sz = udata != NULL ? *(const size_t *)udata : 64U;
  greatest_err_t rc = greatest_oom_get_allocator(&alloc);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = alloc.alloc_fn(16U, alloc.udata, &hdr);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = alloc.calloc_fn(body_sz, 1U, alloc.udata, &body);
  if (rc != GREATEST_ERR_SUCCESS) {
    greatest_err_t free_rc = alloc.free_fn(hdr, alloc.udata);
    return free_rc != GREATEST_ERR_SUCCESS ? free_rc : rc;
  }
  rc = alloc.free_fn(body, alloc.udata);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  return alloc.free_fn(hdr, alloc.udata);
}

TEST oom_resilience_and_budgets(void) {
  size_t payload_len = 128U;
  void *tmp = NULL;
  OOM_RESET();

  /* Sweep all 1..N allocation failure points in both sticky and transient modes */
  ASSERT_OOM_SWEEP(build_packet_pair, &payload_len, 1);
  ASSERT_OOM_SWEEP(build_packet_pair, &payload_len, 0);

  /* Direct 1-line tracked allocation macros & heap budget assertions */
  OOM_RESET();
  ASSERT_MAX_ALLOCS(1UL, { OOM_ALLOC(64U, &tmp); });
  ASSERT_MAX_PEAK_BYTES(64U, { OOM_FREE(tmp); });
  ASSERT_ZERO_ALLOCS({ payload_len += 1U; });
  ASSERT_NO_LEAKS();
  PASS();
}
```

Targeted fault rules can also be armed manually via `greatest_oom_fail_after(call_index, sticky)`, `greatest_oom_fail_every(period)`, `greatest_oom_set_max_single(max_bytes)`, `greatest_oom_set_budget(max_live_bytes)`, `greatest_oom_get_stats(&allocs, &frees, &live, &peak)`, and `greatest_oom_check_leaks()`.

---

## Lifecycle Hooks, Parametric C89 Tables & Mocking Primitives

### Fixtures, LIFO `DEFER`, Breadcrumbs & `SKIP_IF`

- **Suite-level hooks:** `SET_SUITE_SETUP(cb, udata)` and `SET_SUITE_TEARDOWN(cb, udata)` run once per suite (`greatest_suite_lifecycle_cb` returning `greatest_err_t`).
- **Per-test hooks:** `SET_SETUP(cb, udata)` and `SET_TEARDOWN(cb, udata)` run around each test (`greatest_setup_cb` / `greatest_teardown_cb` returning `greatest_err_t`).
- **Per-test LIFO `DEFER(cb, udata)`:** Pushes up to `GREATEST_MAX_DEFERS` (`16` on 16-bit DOS, `32` elsewhere) cleanup callbacks drained in reverse order at test end—even after early-return `ASSERT*`, `SKIP()`, or `ASSERT_OR_LONGJMP()`.
- **`CHECK_CALL(subtest_fn())` & `SCOPED_TRACE_BEGIN(label)` / `SCOPED_TRACE_END()`:** Unwinding `CHECK_CALL` failures automatically push `file:line` call-stack breadcrumbs printed beneath the `FAIL` banner.
- **`SKIP_IF(cond, reason)`:** Dynamically skips tests when an optional OS/driver capability is absent.

### Strict-C89 Parametric Tables (`RUN_TABLE`)

Run table-driven struct arrays in pure ISO C89 without C99 variadic macros (`test_name_case_suffix` supports `-t` filtering and shuffling):

```c
typedef struct http_status_case {
  const char *name;
  int status;
  int is_retryable;
} http_status_case_t;

TEST check_retryable_status(const http_status_case_t *row) {
  int got = (row->status == 429 || row->status == 503);
  ASSERT_EQ_INT(row->is_retryable, got);
  PASS();
}

SUITE(http_table_suite) {
  static const http_status_case_t rows[3] = {
      {"ok_200", 200, 0},
      {"rate_limit_429", 429, 1},
      {"unavailable_503", 503, 1}};
  RUN_TABLE(rows, 3U, name, check_retryable_status);
}
```

### Virtual Monotonic Clock, Chunked Fault Stream & Call-Sequence Spy Ring

- **`greatest_vclock_t`:** Nanosecond-precision virtual monotonic clock (`greatest_vclock_init`, `greatest_vclock_advance_ms`, `greatest_vclock_advance_us`, `greatest_vclock_now_ms`, `greatest_vclock_cmp`) for testing retry backoffs, idle evictions, and animation frames in `0 ms` wall time.
- **`greatest_mock_stream_t`:** Zero-allocation in-memory duplex stream (`greatest_mock_stream_init`, `greatest_mock_stream_set_chunking`, `greatest_mock_stream_inject_fault`, `greatest_mock_stream_read`, `greatest_mock_stream_write`, `greatest_mock_stream_remaining`) for testing 1-byte/N-byte partial TCP reads/writes and deterministic `GREATEST_ERR_IO` mid-stream resets.
- **`greatest_spy_t`:** Fixed-ring call-sequence recorder (`greatest_spy_init`, `greatest_spy_clear`, `greatest_spy_record`, `ASSERT_SPY_SEQ`, `ASSERT_SPY_CSV(&spy, "BEGIN,INSERT,COMMIT")`) for verifying middleware, SQL transaction, and UI widget lifecycle ordering with zero heap allocations.

---

## CLI Options, Native Structured Reporters & Threading

```text
Usage: (test_runner) [-hlfavexu] [-s SUITE] [-t TEST] [-x EXCLUDE] [-S SEED] [-R COUNT]
  -h, --help  print this Help
  -l          List suites and tests, then exit (dry run)
  -f          Stop runner after first failure
  -a          Abort on first failure (implies -f)
  -v          Verbose output (-vv enables PRNG LCG debug diagnostics)
  -s SUITE    only run suites containing substring SUITE
  -t TEST     only run tests containing substring TEST
  -e          only run exact name match for -s or -t
  -x EXCLUDE  exclude tests containing substring EXCLUDE
  -u          Update golden snapshot files instead of comparing
  -S SEED     override shuffle PRNG seed
  -R COUNT    set repeat iteration count (1..65535)
  --color     enable ANSI color output
  --ctest-dart  emit CTest/CDash <DartMeasurement> summary tags
  --tap       emit streaming TAP v13 report
  --tap14 [--tap14-file PATH]         emit TAP v14 report (YAML diagnostics)
  --junit [--junit-file PATH]         emit JUnit XML report
  --sonarqube [--sonarqube-file PATH] emit SonarQube Generic Execution XML
  --subunit [--subunit-file PATH]     emit Subunit v1 streaming text
  --dejagnu [--dejagnu-file PATH]     emit DejaGnu toolchain summary
  --teamcity                          emit TeamCity / CLion service messages
  --github                            emit GitHub Actions workflow commands
  --json [--json-file PATH]           emit streaming JSON report
  --ctrf [--ctrf-file PATH]           emit CTRF JSON report
  --gtest-json [--gtest-json-file PATH] emit GoogleTest-compatible JSON
  --sarif [--sarif-file PATH]         emit SARIF v2.1.0 JSON
This program contains tests written using Google Test compatible flags:
  --gtest_list_tests, --gtest_filter=PAT, --gtest_output=xml|json[:PATH]
  Env: GREATEST_OUTPUT, GREATEST_OUTPUT_FILE, GREATEST_COLOR, NO_COLOR,
       GREATEST_FILTER, GREATEST_SEED, GREATEST_REPEAT
```

All arguments after `--` are ignored by `greatest_parse_options()`.

### Zero-Config IDE & CI Recognition (CLion, VS Code, Visual Studio / MSVC, GitHub Actions)

`GREATEST_MAIN_BEGIN()` calls `greatest_apply_env()` automatically before `greatest_parse_options(argc, argv)` (using Safe CRT `getenv_s` on MSVC and `getenv` on ANSI C89 with zero heap allocation), while explicit CLI flags always take precedence:

- **JetBrains CLion & TeamCity:** Automatically switches to `GREATEST_OUTPUT_TEAMCITY` (`##teamcity[...]`) whenever `TEAMCITY_VERSION` or `TEAMCITY_PROCESS_FLOW_ID` is present in the environment (or when `GREATEST_OUTPUT=teamcity` / `clion` is set).
- **VS Code (*C++ TestMate* / *CMake Tools*) & Visual Studio (*Test Explorer* / *Test Adapter for Google Test*):** Natively supports `--gtest_list_tests` (`Suite.\n  test\n`), `--gtest_filter=Suite.Test` (wildcards `*` and `-Exclude`), `--gtest_output=xml[:PATH]` / `json[:PATH]`, `--gtest_color`, `--gtest_repeat`, `--gtest_random_seed`, `--gtest_break_on_failure`, plus `GTEST_OUTPUT`, `GTEST_FILTER`, `GTEST_COLOR`, `GTEST_REPEAT`, and `GTEST_RANDOM_SEED`.
- **Visual Studio Output / Error List Click-to-Source:** Under `_MSC_VER`, failure, `EXPECT_*`, breadcrumb trace, and OOM leak diagnostics format source locations as `file.c(line)` (`GREATEST_FILE_LINE_FMT`) so double-clicking jumps directly to the failing line.
- **Explicit Environment Overrides:** Set `GREATEST_OUTPUT` (`classic`, `tap`, `tap14`, `junit`, `sonarqube`, `subunit`, `dejagnu`, `teamcity`, `github`, `json`, `ctrf`, `gtest-json`, `sarif`, or `auto` which inspects TeamCity and `GITHUB_ACTIONS=true`), `GREATEST_OUTPUT_FILE`, `GREATEST_COLOR` / `CLICOLOR_FORCE` / `NO_COLOR`, `GREATEST_FILTER`, `GREATEST_SEED`, `GREATEST_REPEAT`, `GREATEST_UPDATE_SNAPSHOTS`, and `GREATEST_CTEST_DART` / `DART_TEST_FROM_DART`.

### Built-In Zero-Allocation C89 Reporting Formats (`greatest_output_fmt_t`)

Every reporter streams directly to `stdout` (or a file via `--<fmt>-file <path>` / `greatest_open_report_file(path, fmt)`) in **O(1) stack memory with zero heap allocations**, making all 13 formats compatible with 16-bit OpenWatcom MS-DOS (64 KiB `DGROUP`, FAT16 `8.3` report filenames), Windows MSVC (`fopen_s` / `fprintf_s`), Linux, and macOS:

| `greatest_output_fmt_t` | CLI Flags | Ecosystem & Wire Format |
| :--- | :--- | :--- |
| `GREATEST_OUTPUT_CLASSIC` | *(default)*, `--color`, `--ctest-dart` | Classic dot/verbose summary with optional ANSI colors and CDash `<DartMeasurement>` metrics |
| `GREATEST_OUTPUT_TAP` | `--tap` | TAP v13 (`TAP version 13`, `ok` / `not ok`, `# SKIP`, `1..N`) for `prove`, Meson, Automake |
| `GREATEST_OUTPUT_TAP14` | `--tap14`, `--tap14-file PATH` | TAP v14 (`TAP version 14`) with `# Subtest:` headers and indented YAML (`---` / `...`) failure diagnostics |
| `GREATEST_OUTPUT_JUNIT` | `--junit`, `--junit-file PATH` | JUnit `<testsuites>/<testsuite>/<testcase>` XML for Jenkins, GitLab CI, CircleCI, Azure Pipelines |
| `GREATEST_OUTPUT_SONARQUBE` | `--sonarqube`, `--sonarqube-file PATH` | SonarQube Generic Test Execution `<testExecutions version="1">` XML for `sonar-cfamily` |
| `GREATEST_OUTPUT_SUBUNIT` | `--subunit`, `--subunit-file PATH` | Subunit v1 streaming protocol (`test:`, `success:`, `failure: ... [ ... ]`, `skip:`) for `libsubunit` / `testr` |
| `GREATEST_OUTPUT_DEJAGNU` | `--dejagnu`, `--dejagnu-file PATH` | GNU Toolchain (`PASS:`, `FAIL:`, `UNSUPPORTED:` + `# of expected passes`) for GCC/GDB/Binutils/Newlib rigs |
| `GREATEST_OUTPUT_TEAMCITY` | `--teamcity` | JetBrains `##teamcity[...]` service messages (`|`-escaped) for live test trees in CLion, ReSharper C++, TeamCity |
| `GREATEST_OUTPUT_GITHUB` | `--github` | GitHub Actions `::group::`, `::error file=...,line=...,title=...::`, and `::notice` PR annotations (`%`-escaped) |
| `GREATEST_OUTPUT_JSON` | `--json`, `--json-file PATH` | Compact RFC 8259 streaming `{"tests":[...],"summary":{...}}` JSON |
| `GREATEST_OUTPUT_CTRF` | `--ctrf`, `--ctrf-file PATH` | Common Test Report Format (`"reportFormat":"CTRF"`, `results.tool`, `results.tests[]`, `results.summary`) |
| `GREATEST_OUTPUT_GTEST_JSON` | `--gtest-json`, `--gtest-json-file PATH` | GoogleTest `AllTests`/`testsuites` JSON for VS Code C++ TestMate, CLion, and Qt Creator importers |
| `GREATEST_OUTPUT_SARIF` | `--sarif`, `--sarif-file PATH` | OASIS SARIF v2.1.0 JSON mapping failed/skipped tests to `artifactLocation.uri` & `region.startLine` |

### CTest / CDash `<DartMeasurement>` Metrics

Enable automatic summary `<DartMeasurement>` tags (`Assertions`, `OomTotalAllocs`, `OomPeakLiveBytes`) via `--ctest-dart` or `greatest_set_ctest_dart(1)`, or emit custom per-test telemetry inline in pure C89:

```c
TEST bench_parser_throughput(void) {
  EMIT_DART_INT("ParsedRequests", 4096);
  EMIT_DART_FLOAT("ThroughputMBps", 812.5);
  EMIT_DART_TEXT("SimdBackend", "portable-c89");
  PASS();
}
```

### Embedded / Library Mode & Multi-Threaded Context Swapping

- **Without CLI Runner (`example_no_runner.c`):** Call `greatest_init()`, configure filters/formatters (`greatest_set_output_format`, `greatest_set_report_stream`, `greatest_open_report_file`, `greatest_set_ctest_dart`, `greatest_set_verbosity`, `greatest_set_color`), emit optional telemetry (`greatest_emit_dart_int` / `greatest_emit_dart_float` / `greatest_emit_dart_text`), execute suites/tests, and inspect `greatest_print_report()` + `greatest_get_report(&report)`.
- **Off-Stack Context Isolation & Locking:** Allocate isolated runner contexts on the heap via `greatest_alloc_run_info(&ctx)` / `greatest_free_run_info(ctx)`, swap active contexts via `greatest_swap_run_info(ctx, &prev)`, and serialize concurrent runner operations without `<windows.h>` using `greatest_lock_acquire()` / `greatest_lock_release()`.

---

## Compile-Time Configuration Macros

Define any of the following macros **before** `#include "greatest.h"` to customize behavior:

| Macro | Default | Purpose |
| :--- | :--- | :--- |
| `GREATEST_IMPLEMENTATION` | *(undefined)* | Instantiates all `greatest` function & global definitions in the current TU |
| `GREATEST_USE_ABBREVS` | `1` | Exposes unprefixed aliases (`TEST`, `SUITE`, `ASSERT_EQ_INT`, `EXPECT_*`, `DEFER`, etc.) |
| `GREATEST_USE_TIME` | `0` on Emscripten, `1` elsewhere | Enables `<time.h>` / `clock()` elapsed timers |
| `GREATEST_USE_LONGJMP` | `0` | Enables `<setjmp.h>` and `ASSERT_OR_LONGJMP` / `FAIL_WITH_LONGJMP` |
| `GREATEST_USE_DISPLAY` | `0` on MS-DOS, `1` elsewhere | Enables `ASSERT_PIXELS_NEAR` / `EXPECT_PIXELS_NEAR` RGBA8888 macros |
| `GREATEST_USE_SNAPSHOTS` | `1` | Enables `ASSERT_SNAPSHOT_TEXT` / `ASSERT_SNAPSHOT_BIN` macros |
| `GREATEST_COMPACT_ASSERT_STRINGS` | `1` on 16-bit Watcom DOS, `0` elsewhere | Passes `NULL` instead of `#EXP` string literals to conserve 16-bit `DGROUP` |
| `GREATEST_SINGLE_THREADED` | `0` (`1` when `GREATEST_THREADING=Single`) | Replaces atomic spinlock intrinsics with non-atomic single-threaded exchange |
| `GREATEST_FLOAT` / `GREATEST_FLOAT_FMT` | `double` / `"%g"` | Floating-point type and `printf` format used by float/rect assertions |
| `GREATEST_TESTNAME_BUF_SIZE` | `128` | Byte capacity of `greatest_info.name_buf` |
| `GREATEST_OOM_TRACK_SLOTS` | `32` (DOS) / `128` (32/64-bit) | Maximum simultaneously live allocations tracked by `greatest_oom_*` |
| `GREATEST_OOM_MAX_SWEEP_STEPS` | `512UL` (DOS) / `4096UL` | Iteration safety ceiling for `greatest_run_oom_sweep()` |
| `GREATEST_MAX_DEFERS` | `16` (DOS) / `32` | Per-test LIFO `DEFER` callback capacity |
| `GREATEST_MAX_TRACE_DEPTH` | `8` | `CHECK_CALL` / `SCOPED_TRACE` failure breadcrumb stack capacity |
| `GREATEST_SPY_MAX_EVENTS` | `32` (DOS) / `64` | `greatest_spy_t` event ring capacity |
| `GREATEST_STDOUT` / `GREATEST_STDERR` | `stdout` / `stderr` | Default output and diagnostic `FILE *` streams |
| `GREATEST_FPRINTF` / `GREATEST_PRINTF` / `GREATEST_FFLUSH` | Safe CRT on MSVC, C89 stdio elsewhere | Overridable formatted output and stream flush hooks |
| `GREATEST_MALLOC` / `GREATEST_REALLOC` / `GREATEST_FREE` | `malloc` / `realloc` / `free` | Overridable underlying heap primitives |
| `GREATEST_FOPEN_READ` / `GREATEST_FOPEN_WRITE` / `GREATEST_FREAD` / `GREATEST_FWRITE` / `GREATEST_FERROR` / `GREATEST_FCLOSE` | `fopen_s` on MSVC, `fopen`/`fread`/... elsewhere | Overridable binary file I/O hooks for snapshots and report files |
| `GREATEST_CLOCK` / `GREATEST_EXIT` / `GREATEST_ABORT` | `clock()` / `exit()` / `abort()` | Overridable clock and termination hooks for deterministic harness self-testing |

---

## Modular Header Architecture & Contributor Workflow

While downstream projects consume the standalone committed [greatest.h](file:///Users/samuel/repos/greatest/greatest.h) directly, maintainers edit the single-responsibility modular headers under `include/greatest/` (`01_prologue.h` through `14_epilogue.h`) and regenerate `greatest.h` via pure native CMake in [amalgamate.cmake](file:///Users/samuel/repos/greatest/cmake/amalgamate.cmake):

```sh
cmake -P cmake/amalgamate.cmake
fd -eh -ec -x clang-format -i --style=LLVM
cmake -DGREATEST_AMALGAMATE_CHECK=ON -P cmake/amalgamate.cmake
python3 scripts/update_shields.py
```

Legacy Unix pipeline helpers (`contrib/greenest` and `contrib/entapment`) remain included in `contrib/` alongside all 13 native built-in C89 reporters.

## License

Released under the [ISC License](https://opensource.org/licenses/ISC). Copyright (c) 2011-2021 Scott Vokes `<vokes.s@gmail.com>` and contributors.
