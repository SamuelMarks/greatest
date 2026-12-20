/**
 * @file 10_impl_diffs.h
 * @brief Span, multi-line text diff, snapshot, and RGBA pixel comparators.
 */

#ifndef GREATEST_INTERNAL_10_IMPL_DIFFS_H
/** @brief Internal include guard for 10_impl_diffs.h. */
#define GREATEST_INTERNAL_10_IMPL_DIFFS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/**
 * @brief Unpack IEEE-754 binary32/binary64 max-exponent and non-zero-mantissa
 * flags directly from memory representation without `<math.h>` or x87 FCOM.
 * @param val Floating-point value to inspect.
 * @param out_is_max_exp Set to 1 when all exponent bits are 1, else 0.
 * @param out_has_mant Set to 1 when any mantissa bit is 1, else 0.
 */
static void greatest_math_ieee_unpack(GREATEST_FLOAT val, int *out_is_max_exp,
                                      int *out_has_mant) {
  const GREATEST_FLOAT one = (GREATEST_FLOAT)1.0;
  const unsigned char *one_b = (const unsigned char *)&one;
  const unsigned char *b = (const unsigned char *)&val;
  unsigned int n = (unsigned int)sizeof(val);
  unsigned int be = (unsigned int)one_b[0] >> 5U;
  unsigned int is_f64 = n >> 3U;
  unsigned int i0 = (1U - be) * (n - 1U);
  unsigned int i1 = (1U - be) * (n - 2U) + be;
  unsigned int b0 = (unsigned int)b[i0];
  unsigned int b1 = (unsigned int)b[i1];
  unsigned int sh1 = 1U + 3U * is_f64;
  unsigned int sh2 = 7U - 3U * is_f64;
  unsigned int exp_max = 0xFFU + 0x700U * is_f64;
  unsigned int b1_mask = 0x7FU - 0x70U * is_f64;
  unsigned int exp_bits = ((b0 & 0x7FU) << sh1) | (b1 >> sh2);
  unsigned int mant_or = b1 & b1_mask;
  unsigned int k = 0U;
  for (k = 2U; k < n; k++) {
    unsigned int ik = (1U - be) * (n - 1U - k) + be * k;
    mant_or |= (unsigned int)b[ik];
  }
  *out_is_max_exp = (exp_bits == exp_max) ? 1 : 0;
  *out_has_mant = (mant_or != 0U) ? 1 : 0;
}

NO_DISCARD int greatest_math_is_nan(GREATEST_FLOAT val) {
  int is_max_exp = 0;
  int has_mant = 0;
  greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);
  return (is_max_exp != 0 && has_mant != 0) ? 1 : 0;
}

NO_DISCARD int greatest_math_is_finite(GREATEST_FLOAT val) {
  int is_max_exp = 0;
  int has_mant = 0;
  greatest_math_ieee_unpack(val, &is_max_exp, &has_mant);
  return is_max_exp == 0 ? 1 : 0;
}

NO_DISCARD int greatest_math_float_near(GREATEST_FLOAT exp_v,
                                        GREATEST_FLOAT got_v,
                                        GREATEST_FLOAT tol) {
  if (greatest_math_is_nan(exp_v) || greatest_math_is_nan(got_v) ||
      greatest_math_is_nan(tol) || tol < (GREATEST_FLOAT)0.0) {
    return 0;
  }
  if ((exp_v > got_v && (exp_v - got_v) > tol) ||
      (exp_v < got_v && (got_v - exp_v) > tol)) {
    return 0;
  }
  return 1;
}

/**
 * @brief Fold an ASCII uppercase character ('A'..'Z') to lowercase.
 * @param ch Unsigned byte value.
 * @return Lowercase ASCII byte, or unchanged byte.
 */
NO_DISCARD static unsigned char greatest_math_ascii_lower(unsigned char ch) {
  if (ch >= (unsigned char)'A' && ch <= (unsigned char)'Z') {
    return (unsigned char)(ch + ((unsigned char)'a' - (unsigned char)'A'));
  }
  return ch;
}

/**
 * @brief Print a non-NUL-terminated byte span with visible C escape sequences.
 * @param ptr Pointer to span bytes (or NULL).
 * @param len Span byte length.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t greatest_print_escaped_span(const char *ptr,
                                                             size_t len) {
  static const char hex_digits[] = "0123456789abcdef";
  size_t i = 0U;
  if (ptr == NULL) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  for (i = 0U; i < len; i++) {
    unsigned char c = (unsigned char)ptr[i];
    char seq[5];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    seq[3] = '\0';
    seq[4] = '\0';
    if (c == (unsigned char)'\n') {
      seq[0] = '\\';
      seq[1] = 'n';
    } else if (c == (unsigned char)'\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (c == (unsigned char)'\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else if (c == (unsigned char)'\\') {
      seq[0] = '\\';
      seq[1] = '\\';
    } else if (c == (unsigned char)'"') {
      seq[0] = '\\';
      seq[1] = '"';
    } else if (c >= 0x20U && c <= 0x7eU) {
      seq[0] = (char)c;
    } else {
      seq[0] = '\\';
      seq[1] = 'x';
      seq[2] = hex_digits[(c >> 4) & 0x0fU];
      seq[3] = hex_digits[c & 0x0fU];
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT, "\" [len=" GREATEST_SIZE_FMT "]",
                           (greatest_size_fmt_t)len) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print a single text line up to '\n' or '\0' with visible '\r' and
 * '\t' markers.
 * @param line_ptr Start of line within a null-terminated string.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_print_text_line(const char *line_ptr) {
  size_t i = 0U;
  while (line_ptr[i] != '\0' && line_ptr[i] != '\n') {
    char seq[3];
    seq[0] = '\0';
    seq[1] = '\0';
    seq[2] = '\0';
    if (line_ptr[i] == '\r') {
      seq[0] = '\\';
      seq[1] = 'r';
    } else if (line_ptr[i] == '\t') {
      seq[0] = '\\';
      seq[1] = 't';
    } else {
      seq[0] = line_ptr[i];
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s", seq) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    i++;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_rect_in_range(
    const greatest_rect_t *exp_r, const greatest_rect_t *got_r,
    GREATEST_FLOAT tol, int *out_eq) {
  int eq = 0;
  if (out_eq == NULL || exp_r == NULL || got_r == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  eq = greatest_math_float_near(exp_r->x, got_r->x, tol) &&
       greatest_math_float_near(exp_r->y, got_r->y, tol) &&
       greatest_math_float_near(exp_r->w, got_r->w, tol) &&
       greatest_math_float_near(exp_r->h, got_r->h, tol);
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected rect: (" GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ") +/- " GREATEST_FLOAT_FMT
                         "\n     Got rect: (" GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ", " GREATEST_FLOAT_FMT
                         ", " GREATEST_FLOAT_FMT ")\n",
                         exp_r->x, exp_r->y, exp_r->w, exp_r->h, tol, got_r->x,
                         got_r->y, got_r->w, got_r->h) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t
greatest_do_assert_span_eq(const char *exp_p, size_t exp_l, const char *got_p,
                           size_t got_l, int ignore_case, int *out_eq) {
  int eq = 1;
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if ((exp_p == NULL && exp_l > 0U) || (got_p == NULL && got_l > 0U)) {
    eq = 0;
  } else if (exp_l != got_l) {
    eq = 0;
  } else {
    for (i = 0U; i < exp_l; i++) {
      unsigned char a = (unsigned char)exp_p[i];
      unsigned char b = (unsigned char)got_p[i];
      if (ignore_case != 0) {
        a = greatest_math_ascii_lower(a);
        b = greatest_math_ascii_lower(b);
      }
      if (a != b) {
        eq = 0;
        break;
      }
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: ") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_print_escaped_span(exp_p, exp_l);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n     Got: ") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_print_escaped_span(got_p, got_l);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_strcase_eq(const char *exp_s,
                                                        const char *got_s,
                                                        int *out_eq) {
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_s == NULL || got_s == NULL) {
    if (exp_s == got_s) {
      *out_eq = 1;
      return GREATEST_ERR_SUCCESS;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",
                         exp_s != NULL ? exp_s : "(null)",
                         got_s != NULL ? got_s : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  return greatest_do_assert_span_eq(exp_s, strlen(exp_s), got_s, strlen(got_s),
                                    1, out_eq);
}

NO_DISCARD greatest_err_t
greatest_do_assert_str_rel(const char *haystack, const char *needle,
                           greatest_str_rel_mode_t mode, int *out_eq) {
  const char *mode_label = NULL;
  int eq = 0;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (mode == GREATEST_STR_REL_CONTAINS) {
    mode_label = "contain";
  } else if (mode == GREATEST_STR_REL_PREFIX) {
    mode_label = "start with";
  } else if (mode == GREATEST_STR_REL_SUFFIX) {
    mode_label = "end with";
  } else {
    return GREATEST_ERR_BOUNDS;
  }
  if (haystack != NULL && needle != NULL) {
    size_t h_len = strlen(haystack);
    size_t n_len = strlen(needle);
    if (mode == GREATEST_STR_REL_CONTAINS) {
      eq = ((strstr)(haystack, needle) != NULL);
    } else if (mode == GREATEST_STR_REL_PREFIX) {
      eq = (n_len <= h_len && memcmp(haystack, needle, n_len) == 0);
    } else {
      eq = (n_len <= h_len &&
            memcmp(&haystack[h_len - n_len], needle, n_len) == 0);
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected string to %s: \"%s\"\n"
                         "     Got: \"%s\"\n",
                         mode_label, needle != NULL ? needle : "(null)",
                         haystack != NULL ? haystack : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_str_contains(const char *haystack,
                                                          const char *needle,
                                                          int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_CONTAINS,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_str_prefix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_PREFIX,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_str_suffix(const char *haystack,
                                                        const char *needle,
                                                        int *out_eq) {
  return greatest_do_assert_str_rel(haystack, needle, GREATEST_STR_REL_SUFFIX,
                                    out_eq);
}

NO_DISCARD greatest_err_t greatest_do_assert_text_eq(const char *exp_s,
                                                     const char *got_s,
                                                     int *out_eq) {
  size_t idx = 0U;
  size_t line_start = 0U;
  unsigned long line_no = 1UL;
  unsigned long col_no = 1UL;
  unsigned long visual_col = 0UL;
  unsigned long sp = 0UL;
  char pad_spaces[36];
  size_t pad_len = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_s == NULL || got_s == NULL) {
    if (exp_s == got_s) {
      *out_eq = 1;
      return GREATEST_ERR_SUCCESS;
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected: %s\n     Got: %s\n",
                         exp_s != NULL ? exp_s : "(null)",
                         got_s != NULL ? got_s : "(null)") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  while (exp_s[idx] != '\0' && exp_s[idx] == got_s[idx]) {
    if (exp_s[idx] == '\n') {
      line_no++;
      col_no = 1UL;
      visual_col = 0UL;
      line_start = idx + 1U;
    } else if (exp_s[idx] == '\r' || exp_s[idx] == '\t') {
      col_no++;
      visual_col += 2UL;
    } else {
      col_no++;
      visual_col += 1UL;
    }
    idx++;
  }
  if (exp_s[idx] == '\0' && got_s[idx] == '\0') {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "\nText mismatch at Line " GREATEST_ULONG_FMT
                       ", Col " GREATEST_ULONG_FMT ":\n  - ",
                       line_no, col_no) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  rc = greatest_print_text_line(&exp_s[line_start]);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n  + ") < 0) {
    return GREATEST_ERR_FAILURE;
  }
  rc = greatest_print_text_line(&got_s[line_start]);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (visual_col > 32UL) {
    visual_col = 32UL;
  }
  for (sp = 0UL; sp < visual_col; sp++) {
    pad_spaces[pad_len++] = ' ';
  }
  pad_spaces[pad_len] = '\0';
  if (GREATEST_FPRINTF(GREATEST_STDOUT, "\n    %s^\n", pad_spaces) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_snapshot(const char *path,
                                               const void *data, size_t len,
                                               int is_text, int *out_match) {
  const unsigned char *bytes = (const unsigned char *)data;
  FILE *fp = NULL;
  unsigned char buf[64];
  size_t offset = 0U;
  size_t file_total = 0U;
  size_t mismatch_pos = 0U;
  int mismatch = 0;
  int has_byte_diff = 0;
  unsigned char exp_byte = 0U;
  unsigned char got_byte = 0U;
  if (path == NULL || out_match == NULL || (data == NULL && len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_match = 0;
  if ((greatest_info.flags & GREATEST_FLAG_UPDATE_SNAPSHOTS) != 0U) {
    GREATEST_FOPEN_WRITE(&fp, path);
    if (fp == NULL) {
      return GREATEST_ERR_IO;
    }
    while (offset < len) {
      size_t chunk = len - offset;
      if (chunk > sizeof(buf)) {
        chunk = sizeof(buf);
      }
      if (GREATEST_FWRITE(&bytes[offset], 1U, chunk, fp) != chunk) {
        GREATEST_FCLOSE(fp);
        return GREATEST_ERR_IO;
      }
      offset += chunk;
    }
    if (GREATEST_FCLOSE(fp) != 0) {
      return GREATEST_ERR_IO;
    }
    *out_match = 1;
    return GREATEST_ERR_SUCCESS;
  }
  GREATEST_FOPEN_READ(&fp, path);
  if (fp == NULL) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nSnapshot missing or unreadable: '%s' (pass -u to update)\n",
            path) < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_SNAPSHOT_MISMATCH;
  }
  for (;;) {
    size_t got_n = GREATEST_FREAD(buf, 1U, sizeof(buf), fp);
    if (got_n > 0U) {
      size_t j = 0U;
      for (j = 0U; j < got_n; j++) {
        if (file_total + j >= len) {
          mismatch = 1;
          mismatch_pos = len;
          break;
        }
        if (buf[j] != bytes[file_total + j]) {
          mismatch = 1;
          mismatch_pos = file_total + j;
          exp_byte = buf[j];
          got_byte = bytes[file_total + j];
          has_byte_diff = 1;
          break;
        }
      }
      file_total += got_n;
      if (mismatch) {
        break;
      }
    }
    if (got_n < sizeof(buf)) {
      if (GREATEST_FERROR(fp) != 0) {
        GREATEST_FCLOSE(fp);
        return GREATEST_ERR_IO;
      }
      break;
    }
  }
  if (GREATEST_FCLOSE(fp) != 0) {
    return GREATEST_ERR_IO;
  }
  if (!mismatch && file_total != len) {
    mismatch = 1;
    mismatch_pos = file_total;
  }
  if (mismatch) {
    const char *kind = is_text != 0 ? "text" : "binary";
    int pr_rc = 0;
    if (has_byte_diff) {
      pr_rc = GREATEST_FPRINTF_EXT(
          GREATEST_STDOUT,
          "\nSnapshot %s mismatch in '%s' at byte " GREATEST_SIZE_FMT
          " (file=0x%02x, got=0x%02x)\n",
          kind, path, (greatest_size_fmt_t)mismatch_pos, (unsigned int)exp_byte,
          (unsigned int)got_byte);
    } else {
      pr_rc = GREATEST_FPRINTF_EXT(
          GREATEST_STDOUT,
          "\nSnapshot %s length mismatch in '%s' at byte " GREATEST_SIZE_FMT
          "\n",
          kind, path, (greatest_size_fmt_t)mismatch_pos);
    }
    if (pr_rc < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_SNAPSHOT_MISMATCH;
  }
  *out_match = 1;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_do_assert_pixels_near(
    const greatest_image_view_t *exp_img, const greatest_image_view_t *got_img,
    unsigned char max_channel_delta, unsigned long max_bad_pixels,
    int *out_eq) {
  static const char ramp[] = " .:-=+*#%@";
  unsigned char heat[128];
  unsigned long bad_pixels = 0UL;
  unsigned int max_delta_seen = 0U;
  unsigned int min_x = 0U;
  unsigned int min_y = 0U;
  unsigned int max_x = 0U;
  unsigned int max_y = 0U;
  unsigned int x = 0U;
  unsigned int y = 0U;
  unsigned int hx = 0U;
  unsigned int hy = 0U;
  if (out_eq == NULL || exp_img == NULL || got_img == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (exp_img->width != got_img->width || exp_img->height != got_img->height) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nImage dimension mismatch: expected " GREATEST_UINT_FMT
            "x" GREATEST_UINT_FMT ", got " GREATEST_UINT_FMT
            "x" GREATEST_UINT_FMT "\n",
            exp_img->width, exp_img->height, got_img->width,
            got_img->height) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    return GREATEST_ERR_SUCCESS;
  }
  if (exp_img->width == 0U || exp_img->height == 0U) {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (exp_img->rgba == NULL || got_img->rgba == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (exp_img->stride < exp_img->width * 4U ||
      got_img->stride < got_img->width * 4U) {
    return GREATEST_ERR_BOUNDS;
  }
  memset(heat, 0, sizeof(heat));
  min_x = exp_img->width;
  min_y = exp_img->height;
  for (y = 0U; y < exp_img->height; y++) {
    const unsigned char *exp_row = &exp_img->rgba[y * exp_img->stride];
    const unsigned char *got_row = &got_img->rgba[y * got_img->stride];
    hy = (y * 8U) / exp_img->height;
    for (x = 0U; x < exp_img->width; x++) {
      unsigned int px_max_d = 0U;
      unsigned int c = 0U;
      hx = (x * 16U) / exp_img->width;
      for (c = 0U; c < 4U; c++) {
        unsigned char ea = exp_row[x * 4U + c];
        unsigned char ga = got_row[x * 4U + c];
        unsigned int d =
            ea > ga ? (unsigned int)(ea - ga) : (unsigned int)(ga - ea);
        if (d > px_max_d) {
          px_max_d = d;
        }
      }
      if (px_max_d > (unsigned int)max_channel_delta) {
        unsigned int cell_idx = hy * 16U + hx;
        bad_pixels++;
        if (px_max_d > max_delta_seen) {
          max_delta_seen = px_max_d;
        }
        if (x < min_x) {
          min_x = x;
        }
        if (y < min_y) {
          min_y = y;
        }
        if (x > max_x) {
          max_x = x;
        }
        if (y > max_y) {
          max_y = y;
        }
        if ((unsigned char)px_max_d > heat[cell_idx]) {
          heat[cell_idx] = (unsigned char)px_max_d;
        }
      }
    }
  }
  if (bad_pixels <= max_bad_pixels) {
    *out_eq = 1;
    return GREATEST_ERR_SUCCESS;
  }
  if (GREATEST_FPRINTF(GREATEST_STDOUT,
                       "\nRGBA pixel diff failed: " GREATEST_ULONG_FMT
                       " bad pixel(s) (allowed " GREATEST_ULONG_FMT
                       "), max_delta=" GREATEST_UINT_FMT
                       ", dirty_bbox=(" GREATEST_UINT_FMT "," GREATEST_UINT_FMT
                       ")..(" GREATEST_UINT_FMT "," GREATEST_UINT_FMT ")\n",
                       bad_pixels, max_bad_pixels, max_delta_seen, min_x, min_y,
                       max_x, max_y) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  for (hy = 0U; hy < 8U; hy++) {
    char row_str[19];
    row_str[0] = '|';
    for (hx = 0U; hx < 16U; hx++) {
      unsigned int v = (unsigned int)heat[hy * 16U + hx];
      unsigned int r_idx = (v == 0U) ? 0U : (1U + ((v * 8U) / 255U));
      row_str[1U + hx] = ramp[r_idx];
    }
    row_str[17] = '|';
    row_str[18] = '\0';
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "  %s\n", row_str) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  return GREATEST_ERR_SUCCESS;
}
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_10_IMPL_DIFFS_H */
