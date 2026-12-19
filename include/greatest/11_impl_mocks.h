/**
 * @file 11_impl_mocks.h
 * @brief Deterministic virtual clock, chunked fault stream, and call spy ring.
 */

#ifndef GREATEST_INTERNAL_11_IMPL_MOCKS_H
/** @brief Internal include guard for 11_impl_mocks.h. */
#define GREATEST_INTERNAL_11_IMPL_MOCKS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
NO_DISCARD greatest_err_t greatest_vclock_init(greatest_vclock_t *clk,
                                               unsigned long start_sec,
                                               unsigned long start_nsec) {
  if (clk == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (start_nsec >= 1000000000UL) {
    return GREATEST_ERR_BOUNDS;
  }
  clk->sec = start_sec;
  clk->nsec = start_nsec;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Internal helper adding (add_sec, rem_nsec) to a validated virtual
 * clock with overflow protection.
 * @param clk Virtual clock instance.
 * @param add_sec Whole seconds to add.
 * @param rem_nsec Sub-second nanoseconds to add (< 1000000000UL).
 * @return GREATEST_ERR_SUCCESS on success, GREATEST_ERR_NULL_ARG on NULL,
 * GREATEST_ERR_BAD_STATE if clk->nsec >= 1000000000UL, or GREATEST_ERR_BOUNDS
 * on second overflow.
 */
NO_DISCARD static greatest_err_t greatest_vclock_add(greatest_vclock_t *clk,
                                                     unsigned long add_sec,
                                                     unsigned long rem_nsec) {
  unsigned long total_nsec = 0UL;
  unsigned long sec_inc = add_sec;
  if (clk == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (clk->nsec >= 1000000000UL) {
    return GREATEST_ERR_BAD_STATE;
  }
  total_nsec = clk->nsec + rem_nsec;
  if (total_nsec >= 1000000000UL) {
    sec_inc += 1UL;
    total_nsec -= 1000000000UL;
  }
  if (clk->sec > ((~0UL) - sec_inc)) {
    return GREATEST_ERR_BOUNDS;
  }
  clk->sec += sec_inc;
  clk->nsec = total_nsec;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_vclock_advance_ms(greatest_vclock_t *clk,
                                                     unsigned long delta_ms) {
  return greatest_vclock_add(clk, delta_ms / 1000UL,
                             (delta_ms % 1000UL) * 1000000UL);
}

NO_DISCARD greatest_err_t greatest_vclock_advance_us(greatest_vclock_t *clk,
                                                     unsigned long delta_us) {
  return greatest_vclock_add(clk, delta_us / 1000000UL,
                             (delta_us % 1000000UL) * 1000UL);
}

NO_DISCARD greatest_err_t greatest_vclock_now_ms(const greatest_vclock_t *clk,
                                                 unsigned long *out_ms) {
  unsigned long sub_ms = 0UL;
  if (clk == NULL || out_ms == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (clk->nsec >= 1000000000UL) {
    return GREATEST_ERR_BAD_STATE;
  }
  sub_ms = clk->nsec / 1000000UL;
  if (clk->sec > (((~0UL) - sub_ms) / 1000UL)) {
    return GREATEST_ERR_BOUNDS;
  }
  *out_ms = (clk->sec * 1000UL) + sub_ms;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_vclock_cmp(const greatest_vclock_t *a,
                                              const greatest_vclock_t *b,
                                              int *out_cmp) {
  if (a == NULL || b == NULL || out_cmp == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (a->sec < b->sec) {
    *out_cmp = -1;
  } else if (a->sec > b->sec) {
    *out_cmp = 1;
  } else if (a->nsec < b->nsec) {
    *out_cmp = -1;
  } else if (a->nsec > b->nsec) {
    *out_cmp = 1;
  } else {
    *out_cmp = 0;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_init(greatest_mock_stream_t *st,
                                                    const void *rx_buf,
                                                    size_t rx_len, void *tx_buf,
                                                    size_t tx_cap) {
  if (st == NULL || (rx_buf == NULL && rx_len > 0U) ||
      (tx_buf == NULL && tx_cap > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  memset(st, 0, sizeof(*st));
  st->rx_buf = (const unsigned char *)rx_buf;
  st->rx_len = rx_len;
  st->tx_buf = (unsigned char *)tx_buf;
  st->tx_cap = tx_cap;
  st->fault_err = GREATEST_ERR_IO;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_set_chunking(
    greatest_mock_stream_t *st, size_t max_read_chunk, size_t max_write_chunk) {
  if (st == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  st->max_read_chunk = max_read_chunk;
  st->max_write_chunk = max_write_chunk;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_inject_fault(
    greatest_mock_stream_t *st, unsigned long fail_at_op,
    greatest_err_t err_code) {
  if (st == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (fail_at_op > 0UL && err_code == GREATEST_ERR_SUCCESS) {
    return GREATEST_ERR_BAD_STATE;
  }
  st->fault_at_op = fail_at_op;
  st->fault_err = err_code;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_read(greatest_mock_stream_t *st,
                                                    void *dst, size_t req_len,
                                                    size_t *out_read) {
  size_t avail = 0U;
  size_t n = 0U;
  if (st == NULL || out_read == NULL || (dst == NULL && req_len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_read = 0U;
  st->op_count++;
  if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {
    st->fault_at_op = 0UL;
    return st->fault_err;
  }
  avail = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;
  n = req_len < avail ? req_len : avail;
  if (st->max_read_chunk > 0U && n > st->max_read_chunk) {
    n = st->max_read_chunk;
  }
  if (n > 0U) {
    GREATEST_RAW_MEMCPY(dst, req_len, &st->rx_buf[st->rx_pos], n);
    st->rx_pos += n;
  }
  *out_read = n;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_write(greatest_mock_stream_t *st,
                                                     const void *src,
                                                     size_t req_len,
                                                     size_t *out_written) {
  size_t avail = 0U;
  size_t n = 0U;
  if (st == NULL || out_written == NULL || (src == NULL && req_len > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_written = 0U;
  st->op_count++;
  if (st->fault_at_op > 0UL && st->op_count == st->fault_at_op) {
    st->fault_at_op = 0UL;
    return st->fault_err;
  }
  if (req_len == 0U) {
    return GREATEST_ERR_SUCCESS;
  }
  if (st->tx_pos >= st->tx_cap) {
    return GREATEST_ERR_BOUNDS;
  }
  avail = st->tx_cap - st->tx_pos;
  n = req_len < avail ? req_len : avail;
  if (st->max_write_chunk > 0U && n > st->max_write_chunk) {
    n = st->max_write_chunk;
  }
  GREATEST_RAW_MEMCPY(&st->tx_buf[st->tx_pos], avail, src, n);
  st->tx_pos += n;
  *out_written = n;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_mock_stream_remaining(
    const greatest_mock_stream_t *st, size_t *out_rem) {
  if (st == NULL || out_rem == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_rem = st->rx_pos < st->rx_len ? (st->rx_len - st->rx_pos) : 0U;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_init(greatest_spy_t *spy) {
  if (spy == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  memset(spy, 0, sizeof(*spy));
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_clear(greatest_spy_t *spy) {
  return greatest_spy_init(spy);
}

NO_DISCARD greatest_err_t greatest_spy_record(greatest_spy_t *spy,
                                              const char *event_name) {
  if (spy == NULL || event_name == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  if (spy->count >= (size_t)GREATEST_SPY_MAX_EVENTS) {
    spy->dropped++;
    return GREATEST_ERR_BOUNDS;
  }
  spy->events[spy->count] = event_name;
  spy->count++;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Print recorded spy sequence in comma-separated format.
 * @param spy Validated spy instance.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_FAILURE on output
 * error.
 */
NO_DISCARD static greatest_err_t
greatest_spy_print_actual(const greatest_spy_t *spy) {
  size_t i = 0U;
  for (i = 0U; i < spy->count; i++) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",
                         spy->events[i]) < 0) {
      return GREATEST_ERR_FAILURE;
    }
  }
  if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,
                           "\" (count=" GREATEST_SIZE_FMT
                           ", dropped=" GREATEST_SIZE_FMT ")\n",
                           (greatest_size_fmt_t)spy->count,
                           (greatest_size_fmt_t)spy->dropped) < 0) {
    return GREATEST_ERR_FAILURE;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_check_seq(const greatest_spy_t *spy,
                                                 const char *const *expected,
                                                 size_t expected_count,
                                                 int *out_eq) {
  int eq = 1;
  size_t i = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (spy == NULL || out_eq == NULL ||
      (expected == NULL && expected_count > 0U)) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (spy->dropped != 0U || spy->count != expected_count) {
    eq = 0;
  } else {
    for (i = 0U; i < expected_count; i++) {
      if (expected[i] == NULL || strcmp(spy->events[i], expected[i]) != 0) {
        eq = 0;
        break;
      }
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\nExpected spy seq: \"") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    for (i = 0U; i < expected_count; i++) {
      if (GREATEST_FPRINTF(GREATEST_STDOUT, "%s%s", i > 0U ? "," : "",
                           expected[i] != NULL ? expected[i] : "(null)") < 0) {
        return GREATEST_ERR_FAILURE;
      }
    }
    if (GREATEST_FPRINTF(GREATEST_STDOUT, "\"\n     Got spy seq: \"") < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_spy_print_actual(spy);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_spy_check_csv(const greatest_spy_t *spy,
                                                 const char *expected_csv,
                                                 int *out_eq) {
  int eq = 1;
  size_t pos = 0U;
  size_t idx = 0U;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (spy == NULL || expected_csv == NULL || out_eq == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_eq = 0;
  if (spy->dropped != 0U) {
    eq = 0;
  } else if (expected_csv[0] == '\0') {
    eq = (spy->count == 0U);
  } else {
    for (;;) {
      size_t start = pos;
      size_t tok_len = 0U;
      while (expected_csv[pos] != '\0' && expected_csv[pos] != ',') {
        pos++;
      }
      tok_len = pos - start;
      if (idx >= spy->count || strlen(spy->events[idx]) != tok_len ||
          memcmp(spy->events[idx], &expected_csv[start], tok_len) != 0) {
        eq = 0;
        break;
      }
      idx++;
      if (expected_csv[pos] == '\0') {
        break;
      }
      pos++;
    }
    if (eq && idx != spy->count) {
      eq = 0;
    }
  }
  if (!eq) {
    if (GREATEST_FPRINTF(GREATEST_STDOUT,
                         "\nExpected spy CSV: \"%s\"\n     Got spy seq: \"",
                         expected_csv) < 0) {
      return GREATEST_ERR_FAILURE;
    }
    rc = greatest_spy_print_actual(spy);
    if (rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
  }
  *out_eq = eq;
  return GREATEST_ERR_SUCCESS;
}
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_11_IMPL_MOCKS_H */
