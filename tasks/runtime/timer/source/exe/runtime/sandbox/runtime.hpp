#pragma once

#include "clock.hpp"
#include "timer_queue.hpp"

#include <exe/runtime/view.hpp>

#include <exe/runtime/task/scheduler.hpp>
#include <exe/runtime/timer/scheduler.hpp>

namespace exe::runtime::sandbox {

class Runtime final : public task::IScheduler,
                      public timer::IScheduler {
 public:
  Runtime() = default;

  operator View() {  // NOLINT
    // Not implemented
    return {this, this};
  }

  // task::IScheduler
  void Submit(task::Task) override;

  // timer::IScheduler
  void Set(timer::Duration /*delay*/, timer::Handler) override;

  // Run

  // Tasks

  size_t RunAtMostTasks(size_t limit);

  bool RunNextTask() {
    return RunAtMostTasks(1) == 1;
  }

  size_t RunTasks();

  // Timers

  size_t AdvanceClockBy(timer::Duration);

  size_t AdvanceClockToNextDeadline();

  // Empty

  bool IsEmpty() const;

  bool NonEmpty() const {
    return !IsEmpty();
  }

 private:
  Clock clock_;
  // Tasks, timers
};

}  // namespace exe::runtime::sandbox
