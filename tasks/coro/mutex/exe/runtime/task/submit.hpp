#pragma once

#include "scheduler.hpp"

#include <cstdlib>

namespace exe::runtime::task {

template <typename F>
void Submit(IScheduler& /*scheduler*/, F /*fun*/) {
  std::abort();  // Not implemented
}

}  // namespace exe::runtime::task
