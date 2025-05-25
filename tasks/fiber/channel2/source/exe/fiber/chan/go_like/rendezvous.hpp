#pragma once

#include "detail/rendezvous_state.hpp"

#include <memory>

namespace exe::fiber {

namespace go_like {

template <typename T>
class RendezvousChannel {
  using State = detail::RendezvousChannelState<T>;

 public:
  RendezvousChannel()
      : state_(std::make_shared<State>()) {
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
