#include "fiber.hpp"

#include <cstdlib>

namespace exe::fiber {

Fiber::Fiber(runtime::View, Body) {
  // Not implemented
}

Fiber& Fiber::Self() {
  std::abort();  // Not implemented
}

}  // namespace exe::fiber
