#pragma once

#include <cassert>
#include <cstdlib>  // std::abort

namespace exe::fiber {

namespace kotlin_like::detail {

template <typename T>
class BufferedChannelState {
 public:
  explicit BufferedChannelState(size_t capacity) {
    assert(capacity > 0);
    // Not implemented
  }

  ~BufferedChannelState() {
    // Not implemented
  }

  void Send(T) {
    // Not implemented
  }

  T Receive() {
    std::abort();  // Not implemented
  }

 private:
  //
};

}  // namespace kotlin_like::detail

}  // namespace exe::fiber
