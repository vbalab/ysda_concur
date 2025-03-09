#pragma once

#include "task/scheduler.hpp"

namespace exe::runtime {

template <typename F>
void SubmitTask(task::IScheduler& scheduler, F fun) {
  scheduler.Submit(std::move(fun));
}

}  // namespace exe::runtime
