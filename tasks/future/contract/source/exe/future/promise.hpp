#pragma once

#include "detail/shared_state.hpp"

#include <cassert>

namespace exe::future {

template <typename T>
class Promise {
  using State = detail::SharedState<T>;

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

  ~Promise() {
    // Not implemented
  }

  // One-shot
  void Set(T) && {
    // Not implemented
  }

 private:
  // State*
};

}  // namespace exe::future
