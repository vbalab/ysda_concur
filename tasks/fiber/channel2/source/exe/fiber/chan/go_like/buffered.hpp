#pragma once

#include "detail/buffered_state.hpp"

#include <memory>

namespace exe::fiber {

namespace go_like {

template <typename T>
class BufferedChannel {
  using State = detail::BufferedChannelState<T>;

 public:
  explicit BufferedChannel(size_t capacity)
      : state_(std::make_shared<State>(capacity)) {
  }

  void Send(T value) {
    state_->Send(std::move(value));
  }

  T Receive() {
    return state_->Receive();
  }

 private:
  std::shared_ptr<State> state_;
};

}  // namespace go_like

}  // namespace exe::fiber
