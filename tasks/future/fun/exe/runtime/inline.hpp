#pragma once

#include <exe/runtime/task/scheduler.hpp>

namespace exe::runtime {

// Executes task immediately on the current thread

task::IScheduler& Inline();

}  // namespace exe::runtime
