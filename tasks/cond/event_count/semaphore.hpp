#pragma once

#include <twist/ed/stdlike/atomic.hpp>

#include "event_count.hpp"

#include <cstdlib>

class Semaphore {
 public:
  explicit Semaphore(size_t /*tokens*/) {
    // Not implemented
  }

  void Acquire() {
    // Not implemented
  }

  void Release() {
    // Not implemented
  }

 private:
  // Tokens
};
