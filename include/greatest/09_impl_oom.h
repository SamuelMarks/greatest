/**
 * @file 09_impl_oom.h
 * @brief Fault-injecting OOM allocator, leak tracker, and sweep runner.
 */

#ifndef GREATEST_INTERNAL_09_IMPL_OOM_H
/** @brief Internal include guard for 09_impl_oom.h. */
#define GREATEST_INTERNAL_09_IMPL_OOM_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* GREATEST_AMALGAMATE_BEGIN */
/**
 * @brief Evaluate active OOM fault-injection rules for an allocation attempt.
 * @param oom Pointer to active OOM state.
 * @param add_bytes Net increase in live heap bytes.
 * @param single_bytes Total size of the individual allocation request.
 * @return GREATEST_ERR_SUCCESS if allowed, or GREATEST_ERR_OUT_OF_MEMORY.
 */
NO_DISCARD static greatest_err_t
greatest_oom_check_fault(greatest_oom_info_t *oom, size_t add_bytes,
                         size_t single_bytes) {
  unsigned long call_num = 0UL;
  oom->total_allocs++;
  call_num = oom->total_allocs;
  if (oom->fail_after > 0UL) {
    if (oom->fail_sticky != 0U) {
      if (call_num >= oom->fail_after) {
        oom->injected_failures++;
        return GREATEST_ERR_OUT_OF_MEMORY;
      }
    } else if (call_num == oom->fail_after) {
      oom->fail_after = 0UL;
      oom->injected_failures++;
      return GREATEST_ERR_OUT_OF_MEMORY;
    }
  }
  if (oom->fail_every > 0UL && (call_num % oom->fail_every) == 0UL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  if (oom->max_single_alloc > 0U && single_bytes > oom->max_single_alloc) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  if (oom->max_live_bytes > 0U &&
      (oom->live_bytes + add_bytes) > oom->max_live_bytes) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked allocation helper.
 * @param oom Target OOM state instance.
 * @param size Bytes requested.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving allocated memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/invalid args.
 */
NO_DISCARD static greatest_err_t
greatest_oom_alloc_ctx(greatest_oom_info_t *oom, size_t size, const char *file,
                       unsigned int line, void **out_ptr) {
  size_t i = 0U;
  size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;
  size_t alloc_sz = 0U;
  void *raw = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == NULL) {
      slot_idx = i;
      break;
    }
  }
  if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {
    return GREATEST_ERR_BOUNDS;
  }
  rc = greatest_oom_check_fault(oom, size, size);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  alloc_sz = size > 0U ? size : 1U;
  raw = GREATEST_MALLOC(alloc_sz);
  if (raw == NULL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  oom->slots[slot_idx].ptr = raw;
  oom->slots[slot_idx].size = size;
  oom->slots[slot_idx].file = file;
  oom->slots[slot_idx].line = line;
  oom->live_blocks++;
  oom->live_bytes += size;
  if (oom->live_bytes > oom->peak_bytes) {
    oom->peak_bytes = oom->live_bytes;
  }
  *out_ptr = raw;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked zeroed array allocation helper.
 * @param oom Target OOM state instance.
 * @param nmemb Element count.
 * @param size Element byte size.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving zeroed memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/overflow.
 */
NO_DISCARD static greatest_err_t
greatest_oom_calloc_ctx(greatest_oom_info_t *oom, size_t nmemb, size_t size,
                        const char *file, unsigned int line, void **out_ptr) {
  size_t total = 0U;
  void *raw = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  if (nmemb != 0U && size > (~(size_t)0U) / nmemb) {
    return GREATEST_ERR_BOUNDS;
  }
  total = nmemb * size;
  rc = greatest_oom_alloc_ctx(oom, total, file, line, &raw);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  if (total > 0U) {
    memset(raw, 0, total);
  }
  *out_ptr = raw;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked reallocation helper preserving original block on
 * OOM.
 * @param oom Target OOM state instance.
 * @param ptr Existing tracked pointer (or NULL).
 * @param size New byte size requested.
 * @param file Source filename.
 * @param line Source line number.
 * @param out_ptr Output pointer receiving resized memory.
 * @return GREATEST_ERR_SUCCESS on success, or error code on OOM/untracked ptr.
 */
NO_DISCARD static greatest_err_t
greatest_oom_realloc_ctx(greatest_oom_info_t *oom, void *ptr, size_t size,
                         const char *file, unsigned int line, void **out_ptr) {
  size_t i = 0U;
  size_t slot_idx = (size_t)GREATEST_OOM_TRACK_SLOTS;
  size_t old_size = 0U;
  size_t add_bytes = 0U;
  size_t alloc_sz = 0U;
  size_t copy_sz = 0U;
  void *new_ptr = NULL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  if (out_ptr == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_ptr = NULL;
  if (ptr == NULL) {
    return greatest_oom_alloc_ctx(oom, size, file, line, out_ptr);
  }
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == ptr) {
      slot_idx = i;
      break;
    }
  }
  if (slot_idx >= (size_t)GREATEST_OOM_TRACK_SLOTS) {
    oom->invalid_frees++;
    oom->last_invalid_free_file = file;
    oom->last_invalid_free_line = line;
    return GREATEST_ERR_DOUBLE_FREE;
  }
  old_size = oom->slots[slot_idx].size;
  add_bytes = size > old_size ? (size - old_size) : 0U;
  rc = greatest_oom_check_fault(oom, add_bytes, size);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  alloc_sz = size > 0U ? size : 1U;
  new_ptr = GREATEST_MALLOC(alloc_sz);
  if (new_ptr == NULL) {
    oom->injected_failures++;
    return GREATEST_ERR_OUT_OF_MEMORY;
  }
  copy_sz = old_size < size ? old_size : size;
  if (copy_sz > 0U) {
    GREATEST_RAW_MEMCPY(new_ptr, alloc_sz, ptr, copy_sz);
  }
  GREATEST_FREE(ptr);
  oom->live_bytes = (oom->live_bytes - old_size) + size;
  if (oom->live_bytes > oom->peak_bytes) {
    oom->peak_bytes = oom->live_bytes;
  }
  oom->slots[slot_idx].ptr = new_ptr;
  oom->slots[slot_idx].size = size;
  oom->slots[slot_idx].file = file;
  oom->slots[slot_idx].line = line;
  *out_ptr = new_ptr;
  return GREATEST_ERR_SUCCESS;
}

/**
 * @brief Context-aware tracked deallocation helper detecting double/invalid
 * frees.
 * @param oom Target OOM state instance.
 * @param ptr Tracked pointer to free (NULL is a no-op).
 * @param file Source filename.
 * @param line Source line number.
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE.
 */
NO_DISCARD static greatest_err_t greatest_oom_free_ctx(greatest_oom_info_t *oom,
                                                       void *ptr,
                                                       const char *file,
                                                       unsigned int line) {
  size_t i = 0U;
  if (ptr == NULL) {
    return GREATEST_ERR_SUCCESS;
  }
  for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
    if (oom->slots[i].ptr == ptr) {
      oom->live_bytes -= oom->slots[i].size;
      oom->live_blocks--;
      oom->total_frees++;
      oom->slots[i].ptr = NULL;
      oom->slots[i].size = 0U;
      oom->slots[i].file = NULL;
      oom->slots[i].line = 0U;
      GREATEST_FREE(ptr);
      return GREATEST_ERR_SUCCESS;
    }
  }
  oom->invalid_frees++;
  oom->last_invalid_free_file = file;
  oom->last_invalid_free_line = line;
  return GREATEST_ERR_DOUBLE_FREE;
}

/**
 * @brief Vtable alloc callback routing to udata greatest_run_info or global
 * state.
 * @param size Bytes requested.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving allocated block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t
greatest_oom_vtable_alloc(size_t size, void *udata, void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_alloc_ctx(&info->oom, size, "vtable_alloc", 0U, out_ptr);
}

/**
 * @brief Vtable calloc callback routing to udata greatest_run_info or global
 * state.
 * @param nmemb Element count.
 * @param size Element byte size.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving zeroed block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_calloc(size_t nmemb,
                                                            size_t size,
                                                            void *udata,
                                                            void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_calloc_ctx(&info->oom, nmemb, size, "vtable_calloc", 0U,
                                 out_ptr);
}

/**
 * @brief Vtable realloc callback routing to udata greatest_run_info or global
 * state.
 * @param ptr Existing block pointer (or NULL).
 * @param size New byte size requested.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @param out_ptr Output pointer receiving resized block.
 * @return GREATEST_ERR_SUCCESS on success, or error code.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_realloc(void *ptr,
                                                             size_t size,
                                                             void *udata,
                                                             void **out_ptr) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_realloc_ctx(&info->oom, ptr, size, "vtable_realloc", 0U,
                                  out_ptr);
}

/**
 * @brief Vtable free callback routing to udata greatest_run_info or global
 * state.
 * @param ptr Block pointer to free.
 * @param udata Optional greatest_run_info pointer (NULL uses &greatest_info).
 * @return GREATEST_ERR_SUCCESS on success, or GREATEST_ERR_DOUBLE_FREE.
 */
NO_DISCARD static greatest_err_t greatest_oom_vtable_free(void *ptr,
                                                          void *udata) {
  greatest_run_info *info =
      udata != NULL ? (greatest_run_info *)udata : &greatest_info;
  return greatest_oom_free_ctx(&info->oom, ptr, "vtable_free", 0U);
}

NO_DISCARD greatest_err_t greatest_oom_reset(void) {
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_fail_after(unsigned long call_index,
                                                  int sticky) {
  if (sticky < 0 || sticky > 1) {
    return GREATEST_ERR_BOUNDS;
  }
  greatest_info.oom.fail_after = call_index;
  greatest_info.oom.fail_sticky = (unsigned char)sticky;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_fail_every(unsigned long period) {
  greatest_info.oom.fail_every = period;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_set_max_single(size_t max_bytes) {
  greatest_info.oom.max_single_alloc = max_bytes;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_set_budget(size_t max_live_bytes) {
  greatest_info.oom.max_live_bytes = max_live_bytes;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_alloc(size_t size, const char *file,
                                             unsigned int line,
                                             void **out_ptr) {
  return greatest_oom_alloc_ctx(&greatest_info.oom, size, file, line, out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_calloc(size_t nmemb, size_t size,
                                              const char *file,
                                              unsigned int line,
                                              void **out_ptr) {
  return greatest_oom_calloc_ctx(&greatest_info.oom, nmemb, size, file, line,
                                 out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_realloc(void *ptr, size_t size,
                                               const char *file,
                                               unsigned int line,
                                               void **out_ptr) {
  return greatest_oom_realloc_ctx(&greatest_info.oom, ptr, size, file, line,
                                  out_ptr);
}

NO_DISCARD greatest_err_t greatest_oom_free(void *ptr, const char *file,
                                            unsigned int line) {
  return greatest_oom_free_ctx(&greatest_info.oom, ptr, file, line);
}

NO_DISCARD greatest_err_t
greatest_oom_get_allocator(greatest_allocator_t *out_alloc) {
  if (out_alloc == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  out_alloc->alloc_fn = greatest_oom_vtable_alloc;
  out_alloc->calloc_fn = greatest_oom_vtable_calloc;
  out_alloc->realloc_fn = greatest_oom_vtable_realloc;
  out_alloc->free_fn = greatest_oom_vtable_free;
  out_alloc->udata = NULL;
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_get_stats(unsigned long *out_allocs,
                                                 unsigned long *out_frees,
                                                 size_t *out_live_bytes,
                                                 size_t *out_peak_bytes) {
  if (out_allocs != NULL) {
    *out_allocs = greatest_info.oom.total_allocs;
  }
  if (out_frees != NULL) {
    *out_frees = greatest_info.oom.total_frees;
  }
  if (out_live_bytes != NULL) {
    *out_live_bytes = greatest_info.oom.live_bytes;
  }
  if (out_peak_bytes != NULL) {
    *out_peak_bytes = greatest_info.oom.peak_bytes;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_oom_check_leaks(void) {
  greatest_oom_info_t *oom = &greatest_info.oom;
  size_t i = 0U;
  if (oom->invalid_frees > 0UL) {
    if (GREATEST_FPRINTF(
            GREATEST_STDOUT,
            "\nOOM ERROR: " GREATEST_ULONG_FMT
            " invalid/double free(s) (last at " GREATEST_FILE_LINE_FMT ")\n",
            oom->invalid_frees,
            oom->last_invalid_free_file != NULL ? oom->last_invalid_free_file
                                                : "?",
            oom->last_invalid_free_line) < 0) {
      return GREATEST_ERR_IO;
    }
    return GREATEST_ERR_DOUBLE_FREE;
  }
  if (oom->live_blocks > 0U) {
    for (i = 0U; i < (size_t)GREATEST_OOM_TRACK_SLOTS; i++) {
      if (oom->slots[i].ptr != NULL) {
        if (GREATEST_FPRINTF_EXT(GREATEST_STDOUT,
                                 "\nOOM LEAK: " GREATEST_SIZE_FMT
                                 " bytes at " GREATEST_FILE_LINE_FMT "\n",
                                 (greatest_size_fmt_t)oom->slots[i].size,
                                 oom->slots[i].file != NULL ? oom->slots[i].file
                                                            : "?",
                                 oom->slots[i].line) < 0) {
          return GREATEST_ERR_IO;
        }
      }
    }
    return GREATEST_ERR_LEAK_DETECTED;
  }
  return GREATEST_ERR_SUCCESS;
}

NO_DISCARD greatest_err_t greatest_run_oom_sweep(greatest_oom_target_cb *cb,
                                                 void *udata, int sticky,
                                                 unsigned long *out_steps_run) {
  unsigned long limit = 0UL;
  unsigned long step = 0UL;
  greatest_err_t rc = GREATEST_ERR_SUCCESS;
  greatest_err_t leak_rc = GREATEST_ERR_SUCCESS;
  if (cb == NULL || out_steps_run == NULL) {
    return GREATEST_ERR_NULL_ARG;
  }
  *out_steps_run = 0UL;
  if (sticky < 0 || sticky > 1) {
    return GREATEST_ERR_BOUNDS;
  }
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  rc = cb(udata);
  if (rc != GREATEST_ERR_SUCCESS) {
    return rc;
  }
  leak_rc = greatest_oom_check_leaks();
  if (leak_rc != GREATEST_ERR_SUCCESS) {
    return leak_rc;
  }
  limit = greatest_info.oom.total_allocs;
  for (step = 1UL; step <= limit; step++) {
    if (step > (unsigned long)GREATEST_OOM_MAX_SWEEP_STEPS) {
      return GREATEST_ERR_BOUNDS;
    }
    memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
    greatest_info.oom.fail_after = step;
    greatest_info.oom.fail_sticky = (unsigned char)sticky;
    rc = cb(udata);
    if (rc != GREATEST_ERR_OUT_OF_MEMORY && rc != GREATEST_ERR_SUCCESS) {
      return rc;
    }
    leak_rc = greatest_oom_check_leaks();
    if (leak_rc != GREATEST_ERR_SUCCESS) {
      return leak_rc;
    }
    *out_steps_run = step;
    if (greatest_info.oom.injected_failures > 0UL &&
        greatest_info.oom.total_allocs > limit) {
      limit = greatest_info.oom.total_allocs;
    }
  }
  memset(&greatest_info.oom, 0, sizeof(greatest_info.oom));
  return GREATEST_ERR_SUCCESS;
}
/* GREATEST_AMALGAMATE_END */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GREATEST_INTERNAL_09_IMPL_OOM_H */
