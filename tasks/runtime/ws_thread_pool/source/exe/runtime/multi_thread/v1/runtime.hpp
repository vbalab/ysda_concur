#pragma once

#include <exe/runtime/view.hpp>

#include <cstddef>

namespace exe::runtime::multi_thread::v1 {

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
  //
};

}  // namespace exe::runtime::multi_thread::v1
