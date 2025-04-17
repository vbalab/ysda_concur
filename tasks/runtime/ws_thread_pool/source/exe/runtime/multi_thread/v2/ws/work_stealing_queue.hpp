#pragma once

#include <exe/runtime/task/task.hpp>

#include <twist/ed/std/atomic.hpp>

#include <twist/assist/preempt.hpp>

#include <array>
#include <span>

namespace exe::runtime::multi_thread::v2 {

template <size_t Capacity>
class WorkStealingTaskQueue {
  struct Slot {
    // ???
  };

 public:
  // Producer

  bool TryPush(task::TaskBase* /*task*/) {
    return false;  // Not implemented;
  }

  // Consumers

  task::TaskBase* TryPop() {
    return nullptr;  // Not implemented
  }

  size_t Grab(std::span<task::TaskBase*> /*out_buffer*/) {
    return 0;  // Not implemented
  }

 private:
  std::array<Slot, Capacity> buffer_;
};

}  // namespace exe::runtime::multi_thread::v2
