#pragma once

#include <exe/runtime/view.hpp>

#include "thread_pool.hpp"
#include "timer_thread.hpp"

#include <optional>

namespace exe::runtime::multi_thread {

class Runtime {
 public:
  explicit Runtime(size_t /*num_workers*/);

  // NOLINTNEXTLINE
  operator View() {
    return {nullptr, nullptr};  // Not implemented
  }

  Runtime& WithTimers() {
    // Not implemented
    return *this;
  }

  void Start();
  void Stop();

  bool Here() const;

 private:
  // ThreadPool, TimerThread
};

}  // namespace exe::runtime::multi_thread
