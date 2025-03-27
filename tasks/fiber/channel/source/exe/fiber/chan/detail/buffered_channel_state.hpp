#pragma once

#include <cstdlib>  // std::abort

namespace exe::fiber {

namespace detail {

template <typename T>
class BufferedChannelState {
 public:
  explicit BufferedChannelState(size_t /*capacity*/) {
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

}  // namespace detail

}  // namespace exe::fiber
