/**
 * @file 12_impl_reporters.h
 * @brief Shared structured escapers and TAP v13/v14, JUnit, SonarQube, Subunit
 * v1, and DejaGnu streaming emitters.
 */

#ifndef GREATEST_INTERNAL_12_IMPL_REPORTERS_H
/** @brief Internal include guard for 12_impl_reporters.h. */
#define GREATEST_INTERNAL_12_IMPL_REPORTERS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/** @brief Token escaping mode for structured streaming emitter. */
enum greatest_rpt_tok_mode {
  /** @brief Raw unescaped string token. */
  GREATEST_RPT_RAW = 0,
  /** @brief XML entity-escaped string (&amp;, &lt;, &gt;, &quot;, &apos;). */
  GREATEST_RPT_XML = 1,
  /** @brief RFC 8259 JSON / YAML 1.2 double-quoted string escape. */
  GREATEST_RPT_JSON = 2,
  /** @brief JetBrains TeamCity service message '|'-escaped string. */
  GREATEST_RPT_TC = 3,
  /** @brief GitHub Actions workflow command property-escaped string. */
  GREATEST_RPT_GH_PROP = 4,
  /** @brief GitHub Actions workflow command data-escaped string. */
  GREATEST_RPT_GH_DATA = 5
};

/**
 * @brief Resolve active structured report output FILE stream.
 * @return Active report_out stream, or GREATEST_STDOUT when unset.
 */
NO_DISCARD static FILE *greatest_math_report_stream(void) {
  return greatest_info.report_out != NULL ? greatest_info.report_out
                                          : GREATEST_STDOUT;
}

/**
 * @brief Format an unsigned int as base-10 ASCII into a stack buffer.
 * @param buf Destination character buffer (>= 16 bytes, non-NULL).
 * @param buf_sz Capacity of buf in bytes.
 * @param val Unsigned integer value to format.
 */
static void greatest_fmt_uint_buf(char *buf, size_t buf_sz, unsigned int val) {
  GREATEST_FMT_UINT_BUF(buf, buf_sz, val);
}

/**
 * @brief Check whether active output format wraps test cases inside a suite
 * block that must be opened and closed.
 * @param fmt Active greatest_output_fmt_t.
 * @return 1 if suite-scoped, 0 otherwise.
 */
NO_DISCARD static int
greatest_math_fmt_uses_suite_block(greatest_output_fmt_t fmt) {
  return (fmt == GREATEST_OUTPUT_JUNIT || fmt == GREATEST_OUTPUT_SONARQUBE ||
          fmt == GREATEST_OUTPUT_TEAMCITY || fmt == GREATEST_OUTPUT_GITHUB ||
          fmt == GREATEST_OUTPUT_GTEST_JSON)
             ? 1
             : 0;
}

/**
 * @brief Stream an XML-escaped string (&, <, >, ", ') in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_xml_str(FILE *out,
                                                              const char *str) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    const char *esc = NULL;
    char one[2];
    one[0] = '\0';
    one[1] = '\0';
    if (c == (unsigned char)'&') {
      esc = "&amp;";
    } else if (c == (unsigned char)'<') {
      esc = "&lt;";
    } else if (c == (unsigned char)'>') {
      esc = "&gt;";
    } else if (c == (unsigned char)'"') {
      esc = "&quot;";
    } else if (c == (unsigned char)'\'') {
      esc = "&apos;";
    } else if (c >= 0x20U && c <= 0x7eU) {
      one[0] = (char)c;
      esc = one;
    } else {
      one[0] = '?';
      esc = one;
    }
    if (GREATEST_FPRINTF(out, "%s", esc) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream an RFC-8259 JSON / YAML 1.2 double-quoted escaped string in
 * O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_json_str(FILE *out, const char *str) {
  static const char hex_digits[] = "0123456789abcdef";
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    char seq[7];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    seq[3] = '\0';
    seq[4] = '\0';
    seq[5] = '\0';
    seq[6] = '\0';
    if (c == (unsigned char)'"') {
      seq[0] = '\\';
      seq[1] = '"';
    } else if (c == (unsigned char)'\\') {
      seq[0] = '\\';
      seq[1] = '\\';
    } else if (c == (unsigned char)'\n') {
      seq[0] = '\\';
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (c == (unsigned char)'\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else if (c < 0x20U) {
      seq[0] = '\\';
      seq[1] = 'u';
      seq[2] = '0';
      seq[3] = '0';
      seq[4] = hex_digits[(c >> 4) & 0x0fU];
      seq[5] = hex_digits[c & 0x0fU];
    } else {
      seq[0] = (char)c;
    }
    if (GREATEST_FPRINTF(out, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream a JetBrains TeamCity '|'-escaped string in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_tc_str(FILE *out,
                                                             const char *str) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    char seq[3];
    seq[0] = '|';
    seq[1] = '\0';
    seq[2] = '\0';
    if (c == (unsigned char)'\'') {
      seq[1] = '\'';
    } else if (c == (unsigned char)'\n') {
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[1] = 'r';
    } else if (c == (unsigned char)'|') {
      seq[1] = '|';
    } else if (c == (unsigned char)'[') {
      seq[1] = '[';
    } else if (c == (unsigned char)']') {
      seq[1] = ']';
    } else if (c >= 0x20U && c <= 0x7eU) {
      seq[0] = (char)c;
    } else {
      seq[0] = '?';
    }
    if (GREATEST_FPRINTF(out, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream a GitHub Actions workflow-escaped string in O(1) stack memory.
 * @param out Destination FILE stream.
 * @param str Null-terminated C string to escape.
 * @param is_prop Non-zero to also escape ':' (%3A) and ',' (%2C) for
 * properties.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_gh_str(FILE *out, const char *str, int is_prop) {
  size_t i = 0U;
  for (i = 0U; str[i] != '\0'; i++) {
    unsigned char c = (unsigned char)str[i];
    const char *esc = NULL;
    char one[2];
    one[0] = '\0';
    one[1] = '\0';
    if (c == (unsigned char)'%') {
      esc = "%25";
    } else if (c == (unsigned char)'\r') {
      esc = "%0D";
    } else if (c == (unsigned char)'\n') {
      esc = "%0A";
    } else if (is_prop != 0 && c == (unsigned char)':') {
      esc = "%3A";
    } else if (is_prop != 0 && c == (unsigned char)',') {
      esc = "%2C";
    } else if (c >= 0x20U && c <= 0x7eU) {
      one[0] = (char)c;
      esc = one;
    } else {
      one[0] = '?';
      esc = one;
    }
    if (GREATEST_FPRINTF(out, "%s", esc) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Stream an array of tagged string tokens with mode-selected escaping.
 * @param out Destination FILE stream.
 * @param parts Array of null-terminated token strings.
 * @param modes Parallel array of enum greatest_rpt_tok_mode tags.
 * @param count Number of tokens to emit.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_report_emit_parts(FILE *out, const char *const *parts,
                           const unsigned char *modes, size_t count) {
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  for (i = 0U; i < count; i++) {
    unsigned char m = modes[i];
    if (m == (unsigned char)GREATEST_RPT_RAW) {
      if (GREATEST_FPRINTF(out, "%s", parts[i]) < 0) {
        return GREATEST_ERR_FAILURE;
      }
    } else if (m == (unsigned char)GREATEST_RPT_XML) {
      rc = greatest_report_emit_xml_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_JSON) {
      rc = greatest_report_emit_json_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_TC) {
      rc = greatest_report_emit_tc_str(out, parts[i]);
    } else if (m == (unsigned char)GREATEST_RPT_GH_PROP) {
      rc = greatest_report_emit_gh_str(out, parts[i], 1);
    } else {
      rc = greatest_report_emit_gh_str(out, parts[i], 0);
    }
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Emit top-level structured report preamble once per run.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_ensure_header(void) {
  static const char sarif_h1[] =
      "{\"version\":\"2.1.0\",\"runs\":[{\"tool\":{\"driver\":{\"name\":"
      "\"greatest\",\"version\":\"1.5.0\",";
  static const char sarif_h2[] =
      "\"rules\":[{\"id\":\"GREATEST_FAIL\",\"shortDescription\":{\"text\":"
      "\"Assertion "
      "failed\"}},{\"id\":\"GREATEST_SKIP\",\"shortDescription\":"
      "{\"text\":\"Test skipped\"}}]}},\"results\":[";
  FILE *out = greatest_math_report_stream();
  greatest_output_fmt_t fmt = greatest_info.output_fmt;
  const char *hdr1 = NULL;
  const char *hdr2 = "";
  if (greatest_info.report_header_emitted != 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_TAP) {
    hdr1 = "TAP version 13\n";
  } else if (fmt == GREATEST_OUTPUT_TAP14) {
    hdr1 = "TAP version 14\n";
  } else if (fmt == GREATEST_OUTPUT_JUNIT) {
    hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<testsuites>\n";
  } else if (fmt == GREATEST_OUTPUT_SONARQUBE) {
    hdr1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
           "<testExecutions version=\"1\">\n";
  } else if (fmt == GREATEST_OUTPUT_DEJAGNU) {
    hdr1 = "Test Run By greatest\n";
  } else if (fmt == GREATEST_OUTPUT_JSON) {
    hdr1 = "{\"tests\":[";
  } else if (fmt == GREATEST_OUTPUT_CTRF) {
    hdr1 = "{\"reportFormat\":\"CTRF\",\"specVersion\":\"0.0.0\",\"results\":{"
           "\"tool\":{\"name\":\"greatest\",\"version\":\"1.5.0\"},\"tests\":"
           "[";
  } else if (fmt == GREATEST_OUTPUT_GTEST_JSON) {
    hdr1 = "{\"name\":\"AllTests\",\"testsuites\":[";
  } else if (fmt == GREATEST_OUTPUT_SARIF) {
    hdr1 = sarif_h1;
    hdr2 = sarif_h2;
  }
  if (hdr1 != NULL) {
    if (GREATEST_FPRINTF(out, "%s%s", hdr1, hdr2) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  greatest_info.report_header_emitted = 1U;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Emit TAP v13, TAP v14, JUnit, SonarQube, Subunit v1, or DejaGnu
 * per-test record.
 * @param out Destination FILE stream.
 * @param s_name Active suite name.
 * @param msg_s Active test message string.
 * @param file_s Active failure filename string.
 * @param test_num_str Formatted 1-based test index string.
 * @param line_str Formatted failure line string.
 * @param effective_res Test result (PASS, FAIL, or SKIP).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_report_emit_text_or_xml_test(
    FILE *out, const char *s_name, const char *msg_s, const char *file_s,
    const char *test_num_str, const char *line_str, int effective_res) {
  struct greatest_run_info *g = &greatest_info;
  greatest_output_fmt_t fmt = g->output_fmt;
  const char *parts[12];
  unsigned char modes[12];
  size_t n = 0U;
  int pr_rc = 0;
  if (fmt == GREATEST_OUTPUT_TAP || fmt == GREATEST_OUTPUT_TAP14) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      if (fmt == GREATEST_OUTPUT_TAP14) {
        parts[n] = "not ok ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = test_num_str;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = " - ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = g->name_buf;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = "\n  ---\n  message: \"";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = msg_s;
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;
        parts[n] = "\"\n  severity: fail\n  at:\n    file: \"";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = file_s;
        modes[n++] = (unsigned char)GREATEST_RPT_JSON;
        parts[n] = "\"\n    line: ";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = line_str;
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        parts[n] = "\n  ...\n";
        modes[n++] = (unsigned char)GREATEST_RPT_RAW;
        return greatest_report_emit_parts(out, parts, modes, n);
      }
      pr_rc =
          GREATEST_FPRINTF(out, "not ok %s - %s # FAIL %s (%s:%s)\n",
                           test_num_str, g->name_buf, msg_s, file_s, line_str);
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      pr_rc = GREATEST_FPRINTF(out, "ok %s - %s # SKIP %s\n", test_num_str,
                               g->name_buf, msg_s);
    } else {
      pr_rc = GREATEST_FPRINTF(out, "ok %s - %s\n", test_num_str, g->name_buf);
    }
    return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
  }
  if (fmt == GREATEST_OUTPUT_JUNIT || fmt == GREATEST_OUTPUT_SONARQUBE) {
    int is_sonar = (fmt == GREATEST_OUTPUT_SONARQUBE);
    if (is_sonar) {
      parts[n] = "    <testCase name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\" duration=\"0";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "    <testcase classname=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = s_name;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\" name=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = g->name_buf;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
    }
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      parts[n] = "\"><failure message=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = "\">";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = file_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = ":";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = line_str;
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] =
          is_sonar ? "</failure></testCase>\n" : "</failure></testcase>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      parts[n] = "\"><skipped message=\"";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
      parts[n] = msg_s;
      modes[n++] = (unsigned char)GREATEST_RPT_XML;
      parts[n] = is_sonar ? "\"/></testCase>\n" : "\"/></testcase>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    } else {
      parts[n] = "\"/>\n";
      modes[n++] = (unsigned char)GREATEST_RPT_RAW;
    }
    return greatest_report_emit_parts(out, parts, modes, n);
  }
  if (fmt == GREATEST_OUTPUT_SUBUNIT) {
    if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
      pr_rc = GREATEST_FPRINTF(
          out, "test: %s.%s\nfailure: %s.%s [\n%s:%s: %s\n]\n", s_name,
          g->name_buf, s_name, g->name_buf, file_s, line_str, msg_s);
    } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
      pr_rc = GREATEST_FPRINTF(out, "test: %s.%s\nskip: %s.%s [\n%s\n]\n",
                               s_name, g->name_buf, s_name, g->name_buf, msg_s);
    } else {
      pr_rc = GREATEST_FPRINTF(out, "test: %s.%s\nsuccess: %s.%s\n", s_name,
                               g->name_buf, s_name, g->name_buf);
    }
    return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
  }
  /* GREATEST_OUTPUT_DEJAGNU */
  if (effective_res <= (int)GREATEST_TEST_RES_FAIL) {
    pr_rc = GREATEST_FPRINTF(out, "FAIL: %s/%s (%s at %s:%s)\n", s_name,
                             g->name_buf, msg_s, file_s, line_str);
  } else if (effective_res >= (int)GREATEST_TEST_RES_SKIP) {
    pr_rc = GREATEST_FPRINTF(out, "UNSUPPORTED: %s/%s (%s)\n", s_name,
                             g->name_buf, msg_s);
  } else {
    pr_rc = GREATEST_FPRINTF(out, "PASS: %s/%s\n", s_name, g->name_buf);
  }
  return pr_rc < 0 ? GREATEST_ERR_FAILURE : GREATEST_ERR_SUCCESS;
}
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_12_IMPL_REPORTERS_H */
