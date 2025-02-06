#pragma once

#include <exe/runtime/task/task.hpp>
#include <exe/runtime/task/hint.hpp>

namespace exe::runtime::task {

struct IScheduler {
  virtual ~IScheduler() = default;

  virtual void Submit(TaskBase* task, SchedulerHint) = 0;
};

}  // namespace exe::runtime::task
