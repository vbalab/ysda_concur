#pragma once

#include "detail/rendezvous_channel_state.hpp"

#include <memory>

namespace exe::fiber {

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

  // Select

  auto SendClause(T& value) {
    return state_->SendClause(value);
  }

  auto ReceiveClause() {
    return state_->ReceiveClause();
  }

  // Valid

  void Release() {
    state_.reset();
  }

  bool IsValid() const noexcept {
    return static_cast<bool>(state_);
  }

  explicit operator bool() const noexcept {
    return IsValid();
  }

 private:
  std::shared_ptr<State> state_;
};

}  // namespace exe::fiber
