#pragma once

#include "shared_state.hpp"

namespace exe::future {

template <typename T>
class Future {
 public:
  // Move-constructible
  Future(Future&&) {
    // Not implemented
  }

  // Non-copyable
  Future(const Future&) = delete;
  Future& operator=(const Future&) = delete;

  // Non-move-assignable
  Future& operator=(Future&&) = delete;

  void Consume(Callback<T>) && {
    // Not implemented
  }
};

}  // namespace exe::future
