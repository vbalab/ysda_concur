#pragma once

#include "body.hpp"
#include "coroutine.hpp"

#include <exe/runtime/view.hpp>

namespace exe::fiber {

// Fiber = Stackful coroutine x Runtime

class Fiber {
 public:
  Fiber(runtime::View, Body);

  // ???

  static Fiber& Self();

 private:
  // ???
};

}  // namespace exe::fiber
