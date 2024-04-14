#pragma once

#include "shared_state.hpp"

namespace exe::future {

template <typename T>
class Promise {
 public:
  // Move-constructible
  Promise(Promise&&) {
    // Not implemented
  }

  // Non-copyable
  Promise(const Promise&) = delete;
  Promise& operator=(const Promise&) = delete;

  // Non-move-assignable
  Promise& operator=(Promise&&) = delete;

  void Set(T) && {
    // Not implemented
  }
};

}  // namespace exe::future
