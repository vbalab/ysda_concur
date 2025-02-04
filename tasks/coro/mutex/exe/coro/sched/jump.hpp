#pragma once

#include <exe/runtime/task/scheduler.hpp>

#include <coroutine>

namespace exe::coro {

namespace detail {

struct [[nodiscard]] JumpToAwaiter {
  explicit JumpToAwaiter(runtime::task::IScheduler&) {
    // Not implemented
  }

  // Awaiter

  bool await_ready() {  // NOLINT
    return false;       // Not implemented
  }

  void await_suspend(std::coroutine_handle<>) {  // NOLINT
    // Not implemented
  }

  void await_resume() {  // NOLINT
    // Not implemented
  }
};

}  // namespace detail

inline auto JumpTo(runtime::task::IScheduler& target) {
  return detail::JumpToAwaiter{target};
}

}  // namespace exe::coro
