#pragma once

#include "task.hpp"

namespace exe::runtime::task {

struct IScheduler {
  virtual ~IScheduler() = default;

  virtual void Submit(TaskBase*) = 0;
};

}  // namespace exe::runtime::task
