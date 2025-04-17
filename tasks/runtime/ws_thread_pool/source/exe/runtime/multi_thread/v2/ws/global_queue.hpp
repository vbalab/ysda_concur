#pragma once

#include <exe/runtime/task/task.hpp>

#include <span>

namespace exe::runtime::multi_thread::v2 {

// Unbounded task queue shared between workers

class GlobalTaskQueue {
 public:
  void PushOne(task::TaskBase* /*task*/) {
    // Not implemented
  }

  void PushMany(std::span<task::TaskBase*> /*buffer*/) {
    // Not implemented
  }

  task::TaskBase* TryPopOne() {
    return nullptr;  // Not implemented
  }

  size_t Grab(std::span<task::TaskBase*> /*out_buffer*/) {
    return 0;  // Not implemented
  }

 private:
  // ???
};

}  // namespace exe::runtime::multi_thread::v2
