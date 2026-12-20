/**
 * @file 13_impl_reporters_json_ci.h
 * @brief TeamCity, GitHub Actions, JSON, CTRF, GoogleTest JSON, SARIF v2.1.0,
 * CTest DartMeasurement, wall-clock, context-swap, and spinlock definitions.
 */

#ifndef GREATEST_INTERNAL_13_IMPL_REPORTERS_JSON_CI_H
/** @brief Internal include guard for 13_impl_reporters_json_ci.h. */
#define GREATEST_INTERNAL_13_IMPL_REPORTERS_JSON_CI_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/** @brief Backing storage for the default root runner context during swaps. */
static greatest_run_info greatest_root_context_slot;
/** @brief Currently bound external runner context pointer (NULL = root). */
static greatest_run_info *greatest_active_context_slot = NULL;
/** @brief Global runner spinlock word (0 = unlocked, 1 = locked). */
static volatile long greatest_runner_lock = 0L;

/**
 * @brief Emit TeamCity, GitHub Actions, flat JSON, CTRF, GoogleTest JSON, or
 * SARIF v2.1.0 per-test record.
 * @param out Destination FILE stream.
 * @param s_name Active suite name.
 * @param msg_s Active test message string.
 * @param file_s Active failure filename string.
 * @param line_str Formatted failure line string.
 * @param sarif_line_str Formatted >=1 line string for SARIF region.startLine.
 * @param effective_res Test result (PASS, FAIL, or SKIP).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_json_or_ci_test(
    FILE *out, const char *s_name, const char *msg_s, const char *file_s,
    const char *line_str, const char *sarif_line_str, int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  greatest_output_fmt_t fmt = g->output_fmt;
  const char *parts[16];
  unsigned char modes[16];
  size_t n = 0U;
  const char *comma = g->json_emitted_tests > 0U ? "," : "";
  if (fmt == GREATEST_OUTPUT_TEAMCITY) {
    parts[n] = "##teamcity[testStarted name='";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_TC;
    parts[n] = "']\n";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "##teamcity[testFailed name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' message='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' details='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "##teamcity[testIgnored name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "' message='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    parts[n] = "##teamcity[testFinished name='";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_TC;
    parts[n] = "']\n";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_GITHUB) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "::error file=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = ",line=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = ",title=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = "::";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "::notice title=";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_PROP;
      parts[n] = " (SKIP)::";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "PASS ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_SARIF) {
    if (effective_res == (int)GREATEST_TEST_RES_PASS) {
      return GREATEST_ERR_SUCCESS;
    }
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] =
          "{\"ruleId\":\"GREATEST_FAIL\",\"level\":\"error\",\"message\":{"
          "\"text\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "/";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ": ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"},\"locations\":[{\"physicalLocation\":{"
                 "\"artifactLocation\":{\"uri\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"},\"region\":{\"startLine\":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = sarif_line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "}}}]}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] =
          "{\"ruleId\":\"GREATEST_SKIP\",\"level\":\"note\",\"message\":{"
          "\"text\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "/";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ": ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"}}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = "{\"name\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    parts[n] = "\",\"classname\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = s_name;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"
                 "\"0s\",\"failures\":[{\"failure\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "\\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"type\":\"\"}]}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"SUPPRESSED\",\"time\":"
                 "\"0s\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "\",\"status\":\"RUN\",\"result\":\"COMPLETED\",\"time\":"
                 "\"0s\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  /* GREATEST_OUTPUT_JSON or GREATEST_OUTPUT_CTRF */
  {
    int is_ctrf = (fmt == GREATEST_OUTPUT_CTRF);
    parts[n] = comma;
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = "{\"suite\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = s_name;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    parts[n] = "\",\"name\":\"";
    modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    parts[n] = g->name_buf;
    modes[n++] = (unsigned char)GREATEST_RPT_JSON;
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = is_ctrf ? "\",\"status\":\"failed\",\"duration\":0,"
                           "\"message\":\""
                         : "\",\"status\":\"FAIL\",\"message\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = is_ctrf ? "\",\"filePath\":\"" : "\",\"file\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"line\":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = "}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = is_ctrf ? "\",\"status\":\"skipped\",\"duration\":0,"
                           "\"message\":\""
                         : "\",\"status\":\"SKIP\",\"message\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = is_ctrf ? "\",\"status\":\"passed\",\"duration\":0}"
                         : "\",\"status\":\"PASS\"}";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    g->json_emitted_tests++;
    return greatest_report_emit_parts(out, parts, modes, n);
  }
}

NO_DISCARD static greatest_err_t
greatest_report_on_suite_pre(const char *suite_name) {
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = greatest_info.output_fmt;
  const char *parts[4];
  unsigned char modes[4];
  size_t n = 0U;
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  greatest_info.current_suite_name = suite_name;
  if (fmt == GREATEST_OUTPUT_TAP) {
    return GREATEST_FPRINTF(out, "# Suite %s\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_TAP14) {
    return GREATEST_FPRINTF(out, "# Subtest: %s\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    return GREATEST_FPRINTF(out, "Running %s ...\n", suite_name) < 0
               ? GREATEST_ERR_FAILURE
               : GREATEST_ERR_SUCCESS;
  }
  if (greatest_math_fmt_uses_suite_block(fmt)) {
    if (fmt == GREATEST_OUTPUT_JUNIT) {
      parts[n] = "  <testsuite name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
      parts[n] = "  <file path=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {
      parts[n] = "##teamcity[testSuiteStarted name='";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_TC;
      parts[n] = "']\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (fmt == GREATEST_OUTPUT_GITHUB) {
      parts[n] = "::group::Suite ";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_GH_DATA;
      parts[n] = "\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      /* GREATEST_OUTPUT_GTEST_JSON */
      parts[n] = greatest_info.report_suite_count > 0U ? ",{\"name\":\""
                                                       : "{\"name\":\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = suite_name;
      modes[n++] = (unsigned char)GREATEST_RPT_JSON;
      parts[n] = "\",\"testsuite\":[";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      greatest_info.json_emitted_tests = 0U;
      greatest_info.report_suite_count++;
    }
    rc = greatest_report_emit_parts(out, parts, modes, n);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    greatest_info.report_suite_open = 1U;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD static greatest_err_t
greatest_report_on_test_result(int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  const char *s_name =
      g->current_suite_name != NULL ? g->current_suite_name : "default";
  const char *msg_s = g->msg != NULL ? g->msg : "";
  const char *file_s = g->fail_file != NULL ? g->fail_file : "?";
  unsigned int test_num = g->tests_run + g->suite.tests_run + 1U;
  unsigned int sarif_line = g->fail_line > 0U ? g->fail_line : 1U;
  char test_num_str[24];
  char line_str[24];
  char sarif_line_str[24];
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (greatest_math_fmt_uses_suite_block(g->output_fmt) &&
      g->report_suite_open == 0U) {
    rc = greatest_report_on_suite_pre(s_name);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
    g->suite.failed++;
  } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
    g->suite.skipped++;
  } else {
    g->suite.passed++;
  }
  greatest_fmt_uint_buf(test_num_str, sizeof(test_num_str), test_num);
  greatest_fmt_uint_buf(line_str, sizeof(line_str), g->fail_line);
  greatest_fmt_uint_buf(sarif_line_str, sizeof(sarif_line_str), sarif_line);
  if ((int)g->output_fmt <= (int)GREATEST_OUTPUT_DEJAGNU) {
    return greatest_report_emit_text_or_xml_test(
        out, s_name, msg_s, file_s, test_num_str, line_str, effective_res);
  }
  return greatest_report_emit_json_or_ci_test(
      out, s_name, msg_s, file_s, line_str, sarif_line_str, effective_res);
}

NO_DISCARD static greatest_err_t greatest_report_on_suite_post(void) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = g->output_fmt;
  if (g->report_suite_open == 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_JUNIT) {
    if (GREATEST_FPRINTF(out, "  </testsuite>\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    if (GREATEST_FPRINTF(out, "  </file>\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_GITHUB) {
    if (GREATEST_FPRINTF(out, "::endgroup::\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  } else if (fmt == GREATEST_OUTPUT_TEAMCITY) {
    const char *parts[3];
    unsigned char modes[3];
    parts[0] = "##teamcity[testSuiteFinished name='";
    modes[0] = (unsigned char)GREATEST_RPT_RAW;
    parts[1] = g->current_suite_name;
    modes[1] = (unsigned char)GREATEST_RPT_TC;
    parts[2] = "']\n";
    modes[2] = (unsigned char)GREATEST_RPT_RAW;
    if (greatest_report_emit_parts(out, parts, modes, 3U) !=
        GREATEST_ERR_SUCCESS) {
      return GREATEST_ERR_FAILURE;
    }
  } else {
    /* GREATEST_OUTPUT_GTEST_JSON */
    unsigned int suite_total =
        g->suite.passed + g->suite.failed + g->suite.skipped;
    if (GREATEST_FPRINTF(
            out,
            "],\"tests\":" GREATEST_UINT_FMT ",\"failures\":" GREATEST_UINT_FMT
            ",\"disabled\":" GREATEST_UINT_FMT ",\"errors\":0,\"time\":\"0s\"}",
            suite_total, g->suite.failed, g->suite.skipped) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    g->json_emitted_tests = 0U;
  }
  g->report_suite_open = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD static greatest_err_t greatest_report_on_finish(void) {
  struct greatest_run_info *g = &greatest_info;
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = g->output_fmt;
  int pr_rc = 0;
  greatest_err_t rc = greatest_report_ensure_header();
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {
    pr_rc = GREATEST_FPRINTF(out, "1.." GREATEST_UINT_FMT "\n", g->tests_run);
  } else if (fmt == GREATEST_OUTPUT_JUNIT) {
    pr_rc = GREATEST_FPRINTF(out, "</testsuites>\n");
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    pr_rc = GREATEST_FPRINTF(out, "</testExecutions>\n");
  } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    pr_rc =
        GREATEST_FPRINTF(out,
                         "\n\t\t=== greatest Summary ===\n\n"
                         "# of expected passes\t\t" GREATEST_UINT_FMT "\n"
                         "# of unexpected failures\t" GREATEST_UINT_FMT "\n"
                         "# of unsupported tests\t\t" GREATEST_UINT_FMT "\n",
                         g->passed, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_GITHUB) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "::notice title=greatest summary::total=" GREATEST_UINT_FMT
        ", passed=" GREATEST_UINT_FMT ", failed=" GREATEST_UINT_FMT
        ", skipped=" GREATEST_UINT_FMT ", assertions=" GREATEST_UINT_FMT "\n",
        g->tests_run, g->passed, g->failed, g->skipped, g->assertions);
  } else if (fmt == GREATEST_OUTPUT_JSON) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"total\":" GREATEST_UINT_FMT ",\"passed\":" GREATEST_UINT_FMT
        ",\"failed\":" GREATEST_UINT_FMT ",\"skipped\":" GREATEST_UINT_FMT
        ",\"assertions\":" GREATEST_UINT_FMT "}\n",
        g->tests_run, g->passed, g->failed, g->skipped, g->assertions);
  } else if (fmt == GREATEST_OUTPUT_CTRF) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"summary\":{\"tests\":" GREATEST_UINT_FMT
        ",\"passed\":" GREATEST_UINT_FMT ",\"failed\":" GREATEST_UINT_FMT
        ",\"skipped\":" GREATEST_UINT_FMT
        ",\"pending\":0,\"other\":0,\"start\":0,\"stop\":0}}}\n",
        g->tests_run, g->passed, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    pr_rc = GREATEST_FPRINTF(
        out,
        "],\"tests\":" GREATEST_UINT_FMT ",\"failures\":" GREATEST_UINT_FMT
        ",\"disabled\":" GREATEST_UINT_FMT ",\"errors\":0,\"time\":\"0s\"}\n",
        g->tests_run, g->failed, g->skipped);
  } else if (fmt == GREATEST_OUTPUT_SARIF) {
    pr_rc = GREATEST_FPRINTF(out, "]}]}\n");
  }
  if (pr_rc < 0) {
    return GREATEST_ERR_FAILURE;
  }
  if (GREATEST_FFLUSH(out) != 0) {
    return GREATEST_ERR_FAILURE;
  }
  if (g->owns_report_out != 0U) {
    FILE *to_close = g->report_out;
    g->report_out = NULL;
    g->owns_report_out = 0U;
    if (GREATEST_FCLOSE(to_close) != 0) {
      return GREATEST_ERR_IO;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_set_output_format(greatest_output_fmt_t fmt) {
  if ((int)fmt < (int)GREATEST_OUTPUT_CLASSIC ||
      (int)fmt > (int)GREATEST_OUTPUT_SARIF) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.output_fmt = fmt;
  greatest_info.report_header_emitted = 0U;
  greatest_info.report_suite_open = 0U;
  greatest_info.json_emitted_tests = 0U;
  greatest_info.report_suite_count = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_report_stream(FILE *fp) {
  if (greatest_info.owns_report_out != 0U) {
    FILE *to_close = greatest_info.report_out;
    greatest_info.report_out = NULL;
    greatest_info.owns_report_out = 0U;
    if (GREATEST_FCLOSE(to_close) != 0) {
      return GREATEST_ERR_IO;
    }
  }
  greatest_info.report_out = fp;
  greatest_info.owns_report_out = 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_open_report_file(const char *path,
                                                    greatest_output_fmt_t fmt) {
  FILE *fp = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (path == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  rc = greatest_set_output_format(fmt);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_set_report_stream(NULL);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  GREATEST_FOPEN_WRITE(&fp, path);
  if (fp == NULL) {
    return GREATEST_ERR_IO;
  }
  greatest_info.report_out = fp;
  greatest_info.owns_report_out = 1U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_close_report_file(void) {
  return greatest_set_report_stream(NULL);
}

NO_DISCARD greatest_err_t greatest_set_color(int enable) {
  if (enable != 0) {
    greatest_info.flags = (unsigned char)(greatest_info.flags |
                                          (unsigned char)GREATEST_FLAG_COLOR);
  } else {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags &
                        (unsigned char)(~GREATEST_FLAG_COLOR));
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_ctest_dart(int enable) {
  if (enable != 0) {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags |
                        (unsigned char)GREATEST_FLAG_CTEST_DART);
  } else {
    greatest_info.flags =
        (unsigned char)(greatest_info.flags &
                        (unsigned char)(~GREATEST_FLAG_CTEST_DART));
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_int(const char *name,
                                                 greatest_i64_t value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[3];
  unsigned char modes[3];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"numeric/integer\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  rc = greatest_report_emit_parts(out, parts, modes, 3U);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF_EXT(out, GREATEST_INT64_FMT "</DartMeasurement>\n",
                           value) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_float(const char *name,
                                                   GREATEST_FLOAT value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[3];
  unsigned char modes[3];
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"numeric/double\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  rc = greatest_report_emit_parts(out, parts, modes, 3U);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF(out, GREATEST_FLOAT_FMT "</DartMeasurement>\n", value) <
      0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_emit_dart_text(const char *name,
                                                  const char *value) {
  FILE *out = greatest_math_report_stream();
  const char *parts[5];
  unsigned char modes[5];
  if (name == NULL || value == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  parts[0] = "<DartMeasurement name=\"";
  modes[0] = (unsigned char)GREATEST_RPT_RAW;
  parts[1] = name;
  modes[1] = (unsigned char)GREATEST_RPT_XML;
  parts[2] = "\" type=\"text/string\">";
  modes[2] = (unsigned char)GREATEST_RPT_RAW;
  parts[3] = value;
  modes[3] = (unsigned char)GREATEST_RPT_XML;
  parts[4] = "</DartMeasurement>\n";
  modes[4] = (unsigned char)GREATEST_RPT_RAW;
  return greatest_report_emit_parts(out, parts, modes, 5U);
}

NO_DISCARD static greatest_err_t greatest_report_emit_ctest_summary(void) {
  greatest_err_t rc = greatest_emit_dart_int(
      "Assertions", (greatest_i64_t)greatest_info.assertions);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  rc = greatest_emit_dart_int("OomTotalAllocs",
                              (greatest_i64_t)greatest_info.oom.total_allocs);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  return greatest_emit_dart_int("OomPeakLiveBytes",
                                (greatest_i64_t)greatest_info.oom.peak_bytes);
}

NO_DISCARD greatest_err_t greatest_set_seed(unsigned long seed) {
  greatest_info.cli_seed = seed;
  greatest_info.has_cli_seed = 1U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_get_seed(unsigned long *out_seed) {
  if (out_seed == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_seed = greatest_info.has_cli_seed != 0U ? greatest_info.cli_seed : 0UL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_set_repeat(unsigned int count) {
  if (count == 0U) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.repeat_count = count;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_get_repeat(unsigned int *out_count) {
  if (out_count == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_count = greatest_info.repeat_count;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_wall_time_ms(unsigned long *out_ms) {
  if (out_ms == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ms = 0UL;
  GREATEST_RAW_WALL_MS(out_ms);
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_swap_run_info(greatest_run_info *next_info,
                                                 greatest_run_info **out_prev) {
  greatest_run_info *prev = NULL;
  if (next_info == NULL || out_prev == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  prev = greatest_active_context_slot != NULL ? greatest_active_context_slot
                                              : &greatest_root_context_slot;
  if (prev != &greatest_info) {
    GREATEST_RAW_MEMCPY(prev, sizeof(*prev), &greatest_info,
                        sizeof(greatest_info));
  }
  if (next_info != &greatest_info) {
    GREATEST_RAW_MEMCPY(&greatest_info, sizeof(greatest_info), next_info,
                        sizeof(*next_info));
  }
  greatest_active_context_slot = next_info;
  *out_prev = prev;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_lock_acquire(void) {
  unsigned long spins = 0UL;
  for (spins = 0UL; spins < (unsigned long)GREATEST_LOCK_MAX_SPINS; spins++) {
    long prev = 1L;
    GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 1L, prev);
    if (prev == 0L) {
      return GREATEST_ERR_SUCCESS;
    }
  }
  return GREATEST_ERR_BAD_STATE;
}

NO_DISCARD greatest_err_t greatest_lock_release(void) {
  long prev = 0L;
  GREATEST_RAW_LOCK_XCHG(&greatest_runner_lock, 0L, prev);
  if (prev == 0L) {
    return GREATEST_ERR_BAD_STATE;
  }
  return GREATEST_ERR_SUCCESS;
}

/** @brief Built-in string comparison and print callbacks. */
greatest_type_info greatest_type_info_string = {
    greatest_string_equal_cb,
    greatest_string_printf_cb,
};

/** @brief Built-in raw memory comparison and hexdump callbacks. */
greatest_type_info greatest_type_info_memory = {
    greatest_memory_equal_cb,
    greatest_memory_printf_cb,
};

/** @brief Global test runner execution state instance. */
greatest_run_info greatest_info;
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_13_IMPL_REPORTERS_JSON_CI_H */
