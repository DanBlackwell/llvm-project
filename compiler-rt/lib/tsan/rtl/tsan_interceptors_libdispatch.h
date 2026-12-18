//===-- tsan_interceptors_libdispatch.h -------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file is a part of ThreadSanitizer (TSan), a race detector.
//
// Synchronization helpers for libdispatch callbacks.
//===----------------------------------------------------------------------===//
#ifndef TSAN_INTERCEPTORS_LIBDISPATCH_H
#define TSAN_INTERCEPTORS_LIBDISPATCH_H

#include "tsan_defs.h"

typedef struct dispatch_queue_s* dispatch_queue_t;

namespace __tsan {

void dispatch_callback_wrap(void* param);

struct block_context_t {
  dispatch_queue_t queue = nullptr;
  void (^block)(void) = nullptr;
  uptr submit_sync = 0;  // Defaults to (uptr)this when 0.
  uptr non_queue_sync_object = 0;
  bool free_context_in_callback = false;
  bool release_block_in_callback = false;
  bool submitted_synchronously = false;
  bool is_barrier_block = false;
};

}  // namespace __tsan

#endif  // TSAN_INTERCEPTORS_LIBDISPATCH_H
