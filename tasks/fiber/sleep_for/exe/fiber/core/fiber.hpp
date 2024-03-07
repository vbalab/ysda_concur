#pragma once

#include "body.hpp"
#include "scheduler.hpp"

namespace exe::fiber {

// Fiber = stackful coroutine + scheduler

class Fiber {
 public:
  Fiber(Scheduler&, Body);

  // ???

 private:
  // ???
};

}  // namespace exe::fiber
