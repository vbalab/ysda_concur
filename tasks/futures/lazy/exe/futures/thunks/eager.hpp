#pragma once

#include <exe/futures/model/thunk.hpp>

namespace exe::futures::thunks {

template <typename T>
struct Eager {
  using ValueType = T;

  void Start(IConsumer<T>*) {
    std::abort();  // Not implemented
  }
};

}  // namespace exe::futures::thunks
