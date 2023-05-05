#pragma once

#include <exe/futures/model/thunk.hpp>

#include <cstdlib>

namespace exe::futures::thunks {

template <typename T>
struct Boxed {
  using ValueType = T;

  void Start(IConsumer<T>*) {
    std::abort();  // Not implemented
  }
};

}  // namespace exe::futures::thunks
