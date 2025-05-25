#pragma once

#include <cassert>
#include <cstdlib>  // std::abort

namespace exe::fiber {

namespace go_like::detail {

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

}  // namespace go_like::detail

}  // namespace exe::fiber
