#pragma once

#include "scheduler.hpp"

namespace exe::runtime::task {

template <typename F>
void Submit(IScheduler& /*scheduler*/, F /*fun*/) {
  // Not implemented
}

}  // namespace exe::runtime::task
