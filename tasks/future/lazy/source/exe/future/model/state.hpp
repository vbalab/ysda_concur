#pragma once

#include <exe/runtime/task/scheduler.hpp>

#include <exe/runtime/inline.hpp>

namespace exe::future {

// Mutable state

struct State {
  runtime::task::IScheduler* scheduler = nullptr;
};

}  // namespace exe::future
