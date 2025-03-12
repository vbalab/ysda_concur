#pragma once

#include <exe/runtime/view.hpp>

namespace exe::runtime::multi_thread {

class Runtime {
 public:
  explicit Runtime(size_t /*workers*/);

  operator View() {  // NOLINT
    // Not implemented
    return {nullptr, nullptr};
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
