# Native CMake header amalgamator for greatest.h.
#
# Usage:
#   Regenerate greatest.h:
#     cmake -P cmake/amalgamate.cmake
#
#   Verify greatest.h is in sync with include/greatest/*.h (CI / CTest / pre-commit):
#     cmake -DGREATEST_AMALGAMATE_CHECK=ON -P cmake/amalgamate.cmake
#
#   Custom output path (optional):
#     cmake -DGREATEST_AMALGAMATE_OUTPUT=greatest.h -P cmake/amalgamate.cmake

cmake_minimum_required(VERSION 3.15...4.0)

get_filename_component(GREATEST_CMAKE_DIR "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
get_filename_component(GREATEST_REPO_ROOT "${GREATEST_CMAKE_DIR}/.." ABSOLUTE)
set(GREATEST_INC_DIR "${GREATEST_REPO_ROOT}/include/greatest")

if (NOT DEFINED GREATEST_AMALGAMATE_OUTPUT OR "${GREATEST_AMALGAMATE_OUTPUT}" STREQUAL "")
    set(GREATEST_OUT_PATH "${GREATEST_REPO_ROOT}/greatest.h")
elseif (IS_ABSOLUTE "${GREATEST_AMALGAMATE_OUTPUT}")
    set(GREATEST_OUT_PATH "${GREATEST_AMALGAMATE_OUTPUT}")
else ()
    set(GREATEST_OUT_PATH "${GREATEST_REPO_ROOT}/${GREATEST_AMALGAMATE_OUTPUT}")
endif ()

set(GREATEST_BEGIN_MARKER "/* GREATEST_AMALGAMATE_BEGIN */")
set(GREATEST_END_MARKER "/* GREATEST_AMALGAMATE_END */")

set(GREATEST_PROLOGUE_MODULE "01_prologue.h")
set(GREATEST_PRE_IMPL_MODULES
    "02_config.h"
    "03_types.h"
    "04_api.h"
    "05_macros_core.h"
    "06_macros_assert.h"
    "07_macros_expect.h"
)
set(GREATEST_IMPL_MODULES
    "08_impl_core.h"
    "09_impl_oom.h"
    "10_impl_diffs.h"
    "11_impl_mocks.h"
    "12_impl_reporters.h"
    "13_impl_reporters_json_ci.h"
)
set(GREATEST_POST_IMPL_MODULES
    "14_epilogue.h"
)

set(GREATEST_FILE_HEADER [=[/*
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
 * @file greatest.h
 * @brief A C89 testing, mocking, and OOM fault-injection system in 1 header.
 */

#ifndef GREATEST_H
/** @brief Header include guard for greatest.h. */
#define GREATEST_H
]=])

# Split arbitrary C text into safe list items (preserving ';', '\', '[', ']', and empty lines).
function(greatest_split_lines text out_var)
    set(BS_TOK "__GREATEST_BSLASH_TOK__")
    set(SC_TOK "__GREATEST_SEMI_TOK__")
    set(LB_TOK "__GREATEST_LBRACK_TOK__")
    set(RB_TOK "__GREATEST_RBRACK_TOK__")
    set(LN_TOK "__GREATEST_LINE_TOK__")
    string(FIND "${text}" "${BS_TOK}" _p1)
    string(FIND "${text}" "${SC_TOK}" _p2)
    string(FIND "${text}" "${LB_TOK}" _p3)
    string(FIND "${text}" "${RB_TOK}" _p4)
    string(FIND "${text}" "${LN_TOK}" _p5)
    if (NOT _p1 EQUAL -1 OR NOT _p2 EQUAL -1 OR NOT _p3 EQUAL -1 OR NOT _p4 EQUAL -1 OR NOT _p5 EQUAL -1)
        message(FATAL_ERROR "Internal sentinel collision while splitting lines")
    endif ()
    string(REPLACE [[\]] "${BS_TOK}" _safe "${text}")
    string(REPLACE ";" "${SC_TOK}" _safe "${_safe}")
    string(REPLACE "[" "${LB_TOK}" _safe "${_safe}")
    string(REPLACE "]" "${RB_TOK}" _safe "${_safe}")
    string(REPLACE "\n" ";${LN_TOK}" _safe "${LN_TOK}${_safe}")
    set(${out_var} "${_safe}" PARENT_SCOPE)
endfunction()

# Decode a single encoded line item back to raw C text.
macro(greatest_decode_line encoded_item out_line_var)
    string(SUBSTRING "${encoded_item}" 21 -1 ${out_line_var})
    string(REPLACE "__GREATEST_RBRACK_TOK__" "]" ${out_line_var} "${${out_line_var}}")
    string(REPLACE "__GREATEST_LBRACK_TOK__" "[" ${out_line_var} "${${out_line_var}}")
    string(REPLACE "__GREATEST_SEMI_TOK__" ";" ${out_line_var} "${${out_line_var}}")
    string(REPLACE "__GREATEST_BSLASH_TOK__" [[\]] ${out_line_var} "${${out_line_var}}")
endmacro()

# Lexically scan C89 source:
# - Rejects C99 '//' comments outside string/char literals and /* ... */ comments
# - Rejects unterminated /* ... */ block comments
# - Produces:
#   1) out_no_comments_var: /* ... */ stripped (preserving line count), literals intact
#   2) out_sanitized_var:   /* ... */ stripped AND string/char literal contents blanked
function(greatest_scan_c89_source code source_label out_no_comments_var out_sanitized_var)
    greatest_split_lines("${code}" _encoded_lines)
    set(_in_block FALSE)
    set(_in_str FALSE)
    set(_in_chr FALSE)
    set(_no_comments "")
    set(_sanitized "")
    set(_line_no 0)
    list(LENGTH _encoded_lines _total_lines)

    foreach (_item IN LISTS _encoded_lines)
        math(EXPR _line_no "${_line_no} + 1")
        greatest_decode_line("${_item}" _line)

        if (_in_block AND NOT _in_str AND NOT _in_chr)
            string(FIND "${_line}" "*/" _end_pos)
            if (_end_pos EQUAL -1)
                if (_line_no LESS _total_lines)
                    string(APPEND _no_comments "\n")
                    string(APPEND _sanitized "\n")
                endif ()
                continue()
            endif ()
        elseif (NOT _in_block AND NOT _in_str AND NOT _in_chr)
            if (NOT _line MATCHES "[/\"']")
                string(APPEND _no_comments "${_line}")
                string(APPEND _sanitized "${_line}")
                if (_line_no LESS _total_lines)
                    string(APPEND _no_comments "\n")
                    string(APPEND _sanitized "\n")
                endif ()
                continue()
            endif ()
        endif ()

        set(_rest "${_line}")
        set(_nc_line "")
        set(_sn_line "")

        while (NOT "${_rest}" STREQUAL "")
            if (_in_block)
                string(FIND "${_rest}" "*/" _end_pos)
                if (_end_pos EQUAL -1)
                    set(_rest "")
                else ()
                    math(EXPR _after "${_end_pos} + 2")
                    string(LENGTH "${_rest}" _rlen)
                    if (_after EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_after} -1 _rest)
                    endif ()
                    set(_in_block FALSE)
                endif ()
            elseif (_in_str)
                string(FIND "${_rest}" "\"" _dq_pos)
                string(FIND "${_rest}" [[\]] _bs_pos)
                string(LENGTH "${_rest}" _rlen)
                if (_dq_pos EQUAL -1 AND _bs_pos EQUAL -1)
                    string(APPEND _nc_line "${_rest}")
                    string(REPEAT " " ${_rlen} _spaces)
                    string(APPEND _sn_line "${_spaces}")
                    set(_rest "")
                elseif (NOT _bs_pos EQUAL -1 AND (_dq_pos EQUAL -1 OR _bs_pos LESS _dq_pos))
                    math(EXPR _pair_end "${_bs_pos} + 2")
                    if (_pair_end GREATER _rlen)
                        set(_pair_end ${_rlen})
                    endif ()
                    string(SUBSTRING "${_rest}" 0 ${_pair_end} _chunk)
                    string(APPEND _nc_line "${_chunk}")
                    string(REPEAT " " ${_pair_end} _spaces)
                    string(APPEND _sn_line "${_spaces}")
                    if (_pair_end EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_pair_end} -1 _rest)
                    endif ()
                else ()
                    math(EXPR _inc_dq "${_dq_pos} + 1")
                    string(SUBSTRING "${_rest}" 0 ${_inc_dq} _chunk)
                    string(APPEND _nc_line "${_chunk}")
                    if (_dq_pos GREATER 0)
                        string(REPEAT " " ${_dq_pos} _spaces)
                        string(APPEND _sn_line "${_spaces}")
                    endif ()
                    string(APPEND _sn_line "\"")
                    if (_inc_dq EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_inc_dq} -1 _rest)
                    endif ()
                    set(_in_str FALSE)
                endif ()
            elseif (_in_chr)
                string(FIND "${_rest}" "'" _sq_pos)
                string(FIND "${_rest}" [[\]] _bs_pos)
                string(LENGTH "${_rest}" _rlen)
                if (_sq_pos EQUAL -1 AND _bs_pos EQUAL -1)
                    string(APPEND _nc_line "${_rest}")
                    string(REPEAT " " ${_rlen} _spaces)
                    string(APPEND _sn_line "${_spaces}")
                    set(_rest "")
                elseif (NOT _bs_pos EQUAL -1 AND (_sq_pos EQUAL -1 OR _bs_pos LESS _sq_pos))
                    math(EXPR _pair_end "${_bs_pos} + 2")
                    if (_pair_end GREATER _rlen)
                        set(_pair_end ${_rlen})
                    endif ()
                    string(SUBSTRING "${_rest}" 0 ${_pair_end} _chunk)
                    string(APPEND _nc_line "${_chunk}")
                    string(REPEAT " " ${_pair_end} _spaces)
                    string(APPEND _sn_line "${_spaces}")
                    if (_pair_end EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_pair_end} -1 _rest)
                    endif ()
                else ()
                    math(EXPR _inc_sq "${_sq_pos} + 1")
                    string(SUBSTRING "${_rest}" 0 ${_inc_sq} _chunk)
                    string(APPEND _nc_line "${_chunk}")
                    if (_sq_pos GREATER 0)
                        string(REPEAT " " ${_sq_pos} _spaces)
                        string(APPEND _sn_line "${_spaces}")
                    endif ()
                    string(APPEND _sn_line "'")
                    if (_inc_sq EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_inc_sq} -1 _rest)
                    endif ()
                    set(_in_chr FALSE)
                endif ()
            else ()
                string(FIND "${_rest}" "/*" _bc_pos)
                string(FIND "${_rest}" "//" _lc_pos)
                string(FIND "${_rest}" "\"" _dq_pos)
                string(FIND "${_rest}" "'" _sq_pos)

                set(_min_pos -1)
                set(_kind "")
                foreach (_cand_pair IN ITEMS
                        "${_bc_pos}:BC"
                        "${_lc_pos}:LC"
                        "${_dq_pos}:DQ"
                        "${_sq_pos}:SQ")
                    string(FIND "${_cand_pair}" ":" _colon)
                    string(SUBSTRING "${_cand_pair}" 0 ${_colon} _cpos)
                    math(EXPR _kstart "${_colon} + 1")
                    string(SUBSTRING "${_cand_pair}" ${_kstart} -1 _ckind)
                    if (NOT _cpos EQUAL -1)
                        if (_min_pos EQUAL -1 OR _cpos LESS _min_pos)
                            set(_min_pos ${_cpos})
                            set(_kind "${_ckind}")
                        endif ()
                    endif ()
                endforeach ()

                if (_min_pos EQUAL -1)
                    string(APPEND _nc_line "${_rest}")
                    string(APPEND _sn_line "${_rest}")
                    set(_rest "")
                else ()
                    if (_min_pos GREATER 0)
                        string(SUBSTRING "${_rest}" 0 ${_min_pos} _prefix)
                        string(APPEND _nc_line "${_prefix}")
                        string(APPEND _sn_line "${_prefix}")
                    endif ()
                    string(LENGTH "${_rest}" _rlen)
                    if ("${_kind}" STREQUAL "LC")
                        message(FATAL_ERROR
                            "C99 '//' comment forbidden in C89 mode (${source_label}:${_line_no})")
                    elseif ("${_kind}" STREQUAL "BC")
                        math(EXPR _next "${_min_pos} + 2")
                        set(_in_block TRUE)
                    elseif ("${_kind}" STREQUAL "DQ")
                        string(APPEND _nc_line "\"")
                        string(APPEND _sn_line "\"")
                        math(EXPR _next "${_min_pos} + 1")
                        set(_in_str TRUE)
                    else ()
                        string(APPEND _nc_line "'")
                        string(APPEND _sn_line "'")
                        math(EXPR _next "${_min_pos} + 1")
                        set(_in_chr TRUE)
                    endif ()
                    if (_next EQUAL _rlen)
                        set(_rest "")
                    else ()
                        string(SUBSTRING "${_rest}" ${_next} -1 _rest)
                    endif ()
                endif ()
            endif ()
        endwhile ()

        string(APPEND _no_comments "${_nc_line}")
        string(APPEND _sanitized "${_sn_line}")
        if (_line_no LESS _total_lines)
            string(APPEND _no_comments "\n")
            string(APPEND _sanitized "\n")
        endif ()
    endforeach ()

    if (_in_block)
        message(FATAL_ERROR "Unterminated block comment in ${source_label}")
    endif ()

    set(${out_no_comments_var} "${_no_comments}" PARENT_SCOPE)
    set(${out_sanitized_var} "${_sanitized}" PARENT_SCOPE)
endfunction()

# Validate header invariants:
# - No C99 '//' comments
# - Max 1 clang-format off/on pair (matching counts)
# - Exactly 1 extern "C" wrapper
# - Zero #include <windows.h>
# - Zero '(void)expr' discards (while permitting '(void)' parameter lists)
function(greatest_validate_header text label)
    greatest_scan_c89_source("${text}" "${label}" _no_comments _sanitized)

    string(REGEX MATCHALL "/\\*[ \t\r\n]*clang-format[ \t\r\n]+off[ \t\r\n]*\\*/" _cf_off_matches "${text}")
    string(REGEX MATCHALL "/\\*[ \t\r\n]*clang-format[ \t\r\n]+on[ \t\r\n]*\\*/" _cf_on_matches "${text}")
    list(LENGTH _cf_off_matches _cf_off)
    list(LENGTH _cf_on_matches _cf_on)
    if (_cf_off GREATER 1 OR _cf_on GREATER 1 OR NOT _cf_off EQUAL _cf_on)
        message(FATAL_ERROR
            "${label}: expected at most 1 clang-format off/on pair, got off=${_cf_off}, on=${_cf_on}")
    endif ()

    string(REGEX MATCHALL "extern[ \t\r\n]+\"C\"[ \t\r\n]*\\{" _ext_c_matches "${text}")
    list(LENGTH _ext_c_matches _ext_c)
    if (NOT _ext_c EQUAL 1)
        message(FATAL_ERROR
            "${label}: expected exactly 1 extern \"C\" wrapper, got ${_ext_c}")
    endif ()

    string(TOLOWER "${_no_comments}" _nc_lower)
    if (_nc_lower MATCHES "#[ \t]*include[ \t]*<[ \t]*windows\\.h[ \t]*>")
        message(FATAL_ERROR "${label}: forbidden #include <windows.h>")
    endif ()

    set(_void_re "\\([ \t\r\n]*void[ \t\r\n]*\\)[ \t\r\n]*[A-Za-z0-9_(!~*+\"'-]")
    if (_sanitized MATCHES "${_void_re}")
        greatest_split_lines("${_sanitized}" _san_lines)
        set(_ln 0)
        foreach (_sitem IN LISTS _san_lines)
            math(EXPR _ln "${_ln} + 1")
            greatest_decode_line("${_sitem}" _sline)
            if (_sline MATCHES "\\([ \t]*void[ \t]*\\)[ \t]*[A-Za-z0-9_(!~*+\"'-]")
                message(FATAL_ERROR
                    "${label}:${_ln}: forbidden '(void)' discard detected near '${CMAKE_MATCH_0}'")
            endif ()
        endforeach ()
        message(FATAL_ERROR "${label}: forbidden multiline '(void)' discard detected")
    endif ()

    # Reject unparenthesized C23 const-preserving generic macro calls (glibc >= 2.42
    # expands strchr/strrchr/strstr/strpbrk/memchr/bsearch to C11 _Generic under
    # _GNU_SOURCE / _ISOC23_SOURCE; use parenthesized (strchr)(...) instead).
    set(_c23_gen_re "(^|[^A-Za-z0-9_])(strchr|strrchr|strstr|strpbrk|memchr|bsearch)[ \t\r\n]*\\(")
    if (_sanitized MATCHES "${_c23_gen_re}")
        greatest_split_lines("${_sanitized}" _san_lines_gen)
        set(_ln 0)
        foreach (_sitem IN LISTS _san_lines_gen)
            math(EXPR _ln "${_ln} + 1")
            greatest_decode_line("${_sitem}" _sline)
            if (_sline MATCHES "(^|[^A-Za-z0-9_])(strchr|strrchr|strstr|strpbrk|memchr|bsearch)[ \t]*\\(")
                message(FATAL_ERROR
                    "${label}:${_ln}: unparenthesized '${CMAKE_MATCH_2}(' expands to C11 _Generic on glibc >= 2.42; wrap as '(${CMAKE_MATCH_2})('")
            endif ()
        endforeach ()
        message(FATAL_ERROR
            "${label}: unparenthesized C23 generic function call detected; wrap identifier in parentheses")
    endif ()
endfunction()

# Extract amalgamated slice between GREATEST_BEGIN_MARKER and GREATEST_END_MARKER.
function(greatest_extract_slice path out_slice_var)
    file(READ "${path}" _content)
    string(REPLACE "\r\n" "\n" _content "${_content}")
    string(FIND "${_content}" "${GREATEST_BEGIN_MARKER}" _b_idx)
    string(FIND "${_content}" "${GREATEST_END_MARKER}" _e_idx)
    if (_b_idx EQUAL -1 OR _e_idx EQUAL -1 OR _e_idx LESS _b_idx)
        message(FATAL_ERROR "Missing amalgamation markers in ${path}")
    endif ()
    string(LENGTH "${GREATEST_BEGIN_MARKER}" _b_len)
    math(EXPR _inner_start "${_b_idx} + ${_b_len}")
    math(EXPR _inner_len "${_e_idx} - ${_inner_start}")
    string(SUBSTRING "${_content}" ${_inner_start} ${_inner_len} _inner)
    string(STRIP "${_inner}" _inner_stripped)
    set(${out_slice_var} "${_inner_stripped}\n" PARENT_SCOPE)
endfunction()

# Auto-synthesize #define GREATEST_MAIN_DEFS() from GREATEST_IMPLEMENTATION C89 body.
# Splits into compact top-level declaration chunks so legacy C89 preprocessors and
# OpenWatcom C++ (wpp/wpp386) never exceed per-macro token buffer limits.
function(greatest_synthesize_main_defs impl_code out_macro_var)
    greatest_scan_c89_source("${impl_code}" "impl_*.h" _stripped _sanitized)
    greatest_split_lines("${_stripped}" _impl_lines)
    greatest_split_lines("${_sanitized}" _san_lines)

    set(_clean_count 0)
    set(_line_idx 0)
    set(_brace_depth 0)
    set(_paren_depth 0)
    list(LENGTH _impl_lines _num_raw_lines)
    if (_num_raw_lines GREATER 0)
        math(EXPR _last_raw_idx "${_num_raw_lines} - 1")
        foreach (_raw_i RANGE 0 ${_last_raw_idx})
            math(EXPR _line_idx "${_raw_i} + 1")
            list(GET _impl_lines ${_raw_i} _item)
            list(GET _san_lines ${_raw_i} _sitem)
            greatest_decode_line("${_item}" _raw)
            greatest_decode_line("${_sitem}" _sraw)
            string(STRIP "${_raw}" _trimmed)
            if ("${_trimmed}" STREQUAL "")
                continue()
            endif ()
            string(SUBSTRING "${_trimmed}" 0 1 _first_ch)
            if ("${_first_ch}" STREQUAL "#")
                message(FATAL_ERROR
                    "Preprocessor directive '${_trimmed}' at impl line ${_line_idx} "
                    "cannot appear inside GREATEST_IMPLEMENTATION because it breaks "
                    "GREATEST_MAIN_DEFS() synthesis. Wrap platform conditionals in "
                    "02_config.h macros instead.")
            endif ()
            string(REGEX MATCHALL "\\{" _m_lb "${_sraw}")
            string(REGEX MATCHALL "\\}" _m_rb "${_sraw}")
            string(REGEX MATCHALL "\\(" _m_lp "${_sraw}")
            string(REGEX MATCHALL "\\)" _m_rp "${_sraw}")
            list(LENGTH _m_lb _n_lb)
            list(LENGTH _m_rb _n_rb)
            list(LENGTH _m_lp _n_lp)
            list(LENGTH _m_rp _n_rp)
            math(EXPR _brace_depth "${_brace_depth} + ${_n_lb} - ${_n_rb}")
            math(EXPR _paren_depth "${_paren_depth} + ${_n_lp} - ${_n_rp}")

            string(REGEX REPLACE "[ \t\r]+$" "" _rstripped "${_raw}")
            string(STRIP "${_sraw}" _strimmed)
            math(EXPR _clean_count "${_clean_count} + 1")
            set(_clean_line_${_clean_count} "${_rstripped}")
            set(_is_top_end_${_clean_count} FALSE)
            if (_brace_depth EQUAL 0 AND _paren_depth EQUAL 0)
                string(LENGTH "${_strimmed}" _slen)
                if (_slen GREATER 0)
                    math(EXPR _slast_idx "${_slen} - 1")
                    string(SUBSTRING "${_strimmed}" ${_slast_idx} 1 _slast_ch)
                    if ("${_slast_ch}" STREQUAL "}" OR "${_slast_ch}" STREQUAL ";")
                        set(_is_top_end_${_clean_count} TRUE)
                    endif ()
                endif ()
            endif ()
        endforeach ()
    endif ()

    if (_clean_count EQUAL 0)
        message(FATAL_ERROR "Empty implementation body")
    endif ()

    set(_last_line "${_clean_line_${_clean_count}}")
    string(LENGTH "${_last_line}" _last_len)
    if (_last_len GREATER 0)
        math(EXPR _last_ch_idx "${_last_len} - 1")
        string(SUBSTRING "${_last_line}" ${_last_ch_idx} 1 _last_ch)
        if ("${_last_ch}" STREQUAL ";")
            string(SUBSTRING "${_last_line}" 0 ${_last_ch_idx} _clean_line_${_clean_count})
        endif ()
    endif ()

    set(_out "")
    set(_chunk_id 0)
    set(_chunk_start 1)
    set(_chunk_bytes 0)
    foreach (_idx RANGE 1 ${_clean_count})
        string(LENGTH "${_clean_line_${_idx}}" _llen)
        math(EXPR _chunk_bytes "${_chunk_bytes} + ${_llen} + 4")
        set(_flush FALSE)
        if (_idx EQUAL _clean_count)
            set(_flush TRUE)
        elseif (_is_top_end_${_idx} AND _chunk_bytes GREATER_EQUAL 3500)
            set(_flush TRUE)
        endif ()
        if (_flush)
            math(EXPR _chunk_id "${_chunk_id} + 1")
            string(APPEND _out
                "/** @brief Internal implementation chunk ${_chunk_id} for GREATEST_MAIN_DEFS. */\n"
                "#define GREATEST_MAIN_DEFS_${_chunk_id}_() \\\n")
            if (_idx GREATER _chunk_start)
                math(EXPR _chunk_pen "${_idx} - 1")
                foreach (_cidx RANGE ${_chunk_start} ${_chunk_pen})
                    string(APPEND _out "  ${_clean_line_${_cidx}} \\\n")
                endforeach ()
            endif ()
            string(APPEND _out "  ${_clean_line_${_idx}}\n\n")
            math(EXPR _chunk_start "${_idx} + 1")
            set(_chunk_bytes 0)
        endif ()
    endforeach ()

    string(APPEND _out "/** @brief Include greatest runner definitions in the main test file. */\n")
    string(APPEND _out "#define GREATEST_MAIN_DEFS() \\\n")
    if (_chunk_id GREATER 1)
        math(EXPR _pen_chunk "${_chunk_id} - 1")
        foreach (_cid RANGE 1 ${_pen_chunk})
            string(APPEND _out "  GREATEST_MAIN_DEFS_${_cid}_() \\\n")
        endforeach ()
    endif ()
    string(APPEND _out "  GREATEST_MAIN_DEFS_${_chunk_id}_()\n")

    set(${out_macro_var} "${_out}" PARENT_SCOPE)
endfunction()

# Format C source string with clang-format --style=LLVM if available.
function(greatest_format_llvm code out_formatted_var)
    find_program(GREATEST_CLANG_FORMAT_EXE NAMES clang-format)
    if (NOT GREATEST_CLANG_FORMAT_EXE)
        set(${out_formatted_var} "${code}" PARENT_SCOPE)
        return()
    endif ()

    set(_tmp_base "")
    if (DEFINED CMAKE_CURRENT_BINARY_DIR
            AND NOT "${CMAKE_CURRENT_BINARY_DIR}" STREQUAL ""
            AND IS_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
        set(_tmp_base "${CMAKE_CURRENT_BINARY_DIR}")
    else ()
        foreach (_env_var IN ITEMS TMPDIR TEMP TMP)
            if (NOT "$ENV{${_env_var}}" STREQUAL "" AND IS_DIRECTORY "$ENV{${_env_var}}")
                set(_tmp_base "$ENV{${_env_var}}")
                break()
            endif ()
        endforeach ()
    endif ()
    if ("${_tmp_base}" STREQUAL "")
        if (IS_DIRECTORY "/tmp")
            set(_tmp_base "/tmp")
        else ()
            set(_tmp_base "${GREATEST_REPO_ROOT}")
        endif ()
    endif ()

    string(RANDOM LENGTH 12 ALPHABET "0123456789abcdef" _rnd)
    set(_tmp_file "${_tmp_base}/greatest_amalg_${_rnd}.h")
    file(WRITE "${_tmp_file}" "${code}")

    execute_process(
        COMMAND "${GREATEST_CLANG_FORMAT_EXE}" --style=LLVM --assume-filename=greatest.h
        INPUT_FILE "${_tmp_file}"
        OUTPUT_VARIABLE _formatted
        RESULT_VARIABLE _cf_rc
        ERROR_VARIABLE _cf_err
    )
    file(REMOVE "${_tmp_file}")
    if (NOT _cf_rc EQUAL 0)
        if (GREATEST_AMALGAMATE_CHECK)
            set(${out_formatted_var} "${code}" PARENT_SCOPE)
            return()
        endif ()
        message(FATAL_ERROR "clang-format failed (exit ${_cf_rc}): ${_cf_err}")
    endif ()

    string(REPLACE "\r\n" "\n" _formatted "${_formatted}")
    set(${out_formatted_var} "${_formatted}" PARENT_SCOPE)
endfunction()

# Validate all modular headers first.
set(GREATEST_ALL_MODULES
    ${GREATEST_PROLOGUE_MODULE}
    ${GREATEST_PRE_IMPL_MODULES}
    ${GREATEST_IMPL_MODULES}
    ${GREATEST_POST_IMPL_MODULES}
)
foreach (_mod IN LISTS GREATEST_ALL_MODULES)
    set(_mod_path "${GREATEST_INC_DIR}/${_mod}")
    if (NOT EXISTS "${_mod_path}")
        message(FATAL_ERROR "Missing modular header: ${_mod_path}")
    endif ()
    file(READ "${_mod_path}" _mod_raw)
    string(REPLACE "\r\n" "\n" _mod_raw "${_mod_raw}")
    greatest_validate_header("${_mod_raw}" "${_mod}")
endforeach ()

# Assemble combined header text.
set(GREATEST_COMBINED "${GREATEST_FILE_HEADER}\n")

greatest_extract_slice("${GREATEST_INC_DIR}/${GREATEST_PROLOGUE_MODULE}" _prologue_slice)
string(APPEND GREATEST_COMBINED "${_prologue_slice}\n")
string(APPEND GREATEST_COMBINED "#ifdef __cplusplus\nextern \"C\" {\n#endif /* __cplusplus */\n\n")

foreach (_mod IN LISTS GREATEST_PRE_IMPL_MODULES)
    greatest_extract_slice("${GREATEST_INC_DIR}/${_mod}" _slice)
    string(APPEND GREATEST_COMBINED "${_slice}\n")
endforeach ()

set(GREATEST_IMPL_BODY "")
set(_first_impl TRUE)
foreach (_mod IN LISTS GREATEST_IMPL_MODULES)
    greatest_extract_slice("${GREATEST_INC_DIR}/${_mod}" _slice)
    if (_first_impl)
        set(_first_impl FALSE)
    else ()
        string(APPEND GREATEST_IMPL_BODY "\n")
    endif ()
    string(APPEND GREATEST_IMPL_BODY "${_slice}")
endforeach ()

greatest_synthesize_main_defs("${GREATEST_IMPL_BODY}" GREATEST_MAIN_DEFS_MACRO)

string(APPEND GREATEST_COMBINED "#if defined(GREATEST_IMPLEMENTATION)\n\n")
string(APPEND GREATEST_COMBINED "${GREATEST_IMPL_BODY}\n")
string(APPEND GREATEST_COMBINED
    "/** @brief No-op GREATEST_MAIN_DEFS when GREATEST_IMPLEMENTATION is active. */\n"
    "#define GREATEST_MAIN_DEFS() typedef int greatest_main_defs_unused_t\n\n")
string(APPEND GREATEST_COMBINED "#else\n\n")
string(APPEND GREATEST_COMBINED "${GREATEST_MAIN_DEFS_MACRO}\n")
string(APPEND GREATEST_COMBINED "#endif /* GREATEST_IMPLEMENTATION */\n\n")

foreach (_mod IN LISTS GREATEST_POST_IMPL_MODULES)
    greatest_extract_slice("${GREATEST_INC_DIR}/${_mod}" _slice)
    string(APPEND GREATEST_COMBINED "${_slice}\n")
endforeach ()

string(APPEND GREATEST_COMBINED
    "#ifdef __cplusplus\n}\n#endif /* __cplusplus */\n\n#endif /* GREATEST_H */\n")

greatest_format_llvm("${GREATEST_COMBINED}" GREATEST_FORMATTED)
greatest_validate_header("${GREATEST_FORMATTED}" "greatest.h")

# Normalize clang-format version-dependent line breaks and cast spacing while
# preserving all C tokens, identifiers, literals, and comments.
function(greatest_normalize_format text out_norm_var)
    string(REGEX REPLACE "[ \t]*\\\\\n[ \t]*" " " _norm "${text}")
    string(REGEX REPLACE "[ \t\r\n]+" " " _norm "${_norm}")
    string(REPLACE "( " "(" _norm "${_norm}")
    string(REPLACE " )" ")" _norm "${_norm}")
    string(REPLACE "{ {" "{{" _norm "${_norm}")
    string(REPLACE "} }" "}}" _norm "${_norm}")
    string(REGEX REPLACE " \\) - 1" ")-1" _norm "${_norm}")
    string(REGEX REPLACE "\\) - 1" ")-1" _norm "${_norm}")
    string(REGEX REPLACE "([A-Za-z0-9_:/ ,.\\-])\" \"" "\\1" _norm "${_norm}")
    set(${out_norm_var} "${_norm}" PARENT_SCOPE)
endfunction()

if (GREATEST_AMALGAMATE_CHECK)
    if (NOT EXISTS "${GREATEST_OUT_PATH}")
        message(FATAL_ERROR "ERROR: ${GREATEST_OUT_PATH} does not exist.")
    endif ()
    file(READ "${GREATEST_OUT_PATH}" _actual)
    string(REPLACE "\r\n" "\n" _actual "${_actual}")
    if (NOT "${_actual}" STREQUAL "${GREATEST_FORMATTED}")
        greatest_validate_header("${_actual}" "greatest.h")
        greatest_normalize_format("${_actual}" _actual_norm)
        greatest_normalize_format("${GREATEST_FORMATTED}" _expected_norm)
        if (NOT "${_actual_norm}" STREQUAL "${_expected_norm}")
            message(FATAL_ERROR
                "greatest.h is out of sync with include/greatest/*.h. "
                "Run 'cmake -P cmake/amalgamate.cmake' to regenerate.")
        endif ()
    endif ()
    message(STATUS "Amalgamation check passed: greatest.h is up to date.")
else ()
    file(WRITE "${GREATEST_OUT_PATH}" "${GREATEST_FORMATTED}")
    string(LENGTH "${GREATEST_FORMATTED}" _out_len)
    message(STATUS "Amalgamated ${GREATEST_OUT_PATH} (${_out_len} bytes).")
endif ()
