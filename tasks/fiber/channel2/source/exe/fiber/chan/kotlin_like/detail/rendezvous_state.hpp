#pragma once

#include <cstdlib>  // std::abort

namespace exe::fiber {

namespace kotlin_like::detail {

template <typename T>
class RendezvousChannelState {
 public:
  RendezvousChannelState() {
    // Not implemented
  }

  ~RendezvousChannelState() {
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
