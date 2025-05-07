#pragma once

#include <exe/future/model/thunk.hpp>

#include <cstdlib>  // std::abort

namespace exe::future {

namespace thunk {

template <typename V>
struct Box {
  template <Thunk Producer>
  Box(Producer&&) {  // NOLINT
    // Not implemented
  }

  using ValueType = V;

  // Computation
  struct Abort {
    void Start(runtime::View) {
      std::abort();
    }
  };

  template <Continuation<V> Consumer>
  Computation auto Materialize(Consumer&&) {
    return Abort{};  // Not implemented
  }
};

}  // namespace thunk

}  // namespace exe::future
