/*
 * Copyright (c) 2011-2021 Scott Vokes <vokes.s@gmail.com>
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

/**
 * @file 01_prologue.h
 * @brief Standard includes, NO_DISCARD, and portable format/integer macros.
 */

#ifndef GREATEST_INTERNAL_01_PROLOGUE_H
/** @brief Internal include guard for 01_prologue.h. */
#define GREATEST_INTERNAL_01_PROLOGUE_H

/* GREATEST_AMALGAMATE_BEGIN */
/* clang-format off */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

/** @brief Set to 1 to enable setjmp/longjmp assertion macros. */
#ifndef GREATEST_USE_LONGJMP
/** @brief Default configuration disabling setjmp/longjmp unless requested. */
#define GREATEST_USE_LONGJMP 0
#endif

#if GREATEST_USE_LONGJMP
#include <setjmp.h>
#endif

/** @brief Set to 0 to disable all use of time.h / clock(). */
#ifndef GREATEST_USE_TIME
#if defined(__EMSCRIPTEN__)
/** @brief Disable clock() timing by default on Emscripten targets. */
#define GREATEST_USE_TIME 0
#else
/** @brief Enable clock() timing by default on standard targets. */
#define GREATEST_USE_TIME 1
#endif
#endif

#if GREATEST_USE_TIME
#include <time.h>
#endif

#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#include <intrin.h>
#endif
/* clang-format on */

#ifndef NO_DISCARD
#if (defined(__cplusplus) && __cplusplus >= 201703L) ||                        \
    (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L) ||                          \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD [[nodiscard]]
#elif defined(__clang__) || defined(__GNUC__)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD __attribute__((warn_unused_result))
#elif defined(_MSC_VER)
#if defined(_Check_return_)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD _Check_return_
#elif defined(__checkReturn)
/** @brief Compiler attribute requiring callers to inspect return values. */
#define NO_DISCARD __checkReturn
#else
/** @brief Fallback no-op attribute on pre-SAL MSVC toolchains. */
#define NO_DISCARD
#endif
#else
/** @brief Fallback no-op attribute when nodiscard is unsupported. */
#define NO_DISCARD
#endif
#endif /* NO_DISCARD */

/** @brief Major version number of greatest. */
#define GREATEST_VERSION_MAJOR 1
/** @brief Minor version number of greatest. */
#define GREATEST_VERSION_MINOR 5
/** @brief Patch version number of greatest. */
#define GREATEST_VERSION_PATCH 0

/** @brief Detect 16-bit/32-bit MS-DOS targets. */
#ifndef GREATEST_IS_MSDOS
#if defined(__DOS__) || defined(MSDOS) || defined(_MSDOS) ||                   \
    (defined(__WATCOMC__) && (defined(__I86__) || defined(_M_I86)))
/** @brief Active target is MS-DOS. */
#define GREATEST_IS_MSDOS 1
#else
/** @brief Active target is not MS-DOS. */
#define GREATEST_IS_MSDOS 0
#endif
#endif
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Internal sentinel typedef for standalone header validity. */
typedef int greatest_internal_prologue_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_01_PROLOGUE_H */
