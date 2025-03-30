#include "handle.hpp"

#include "fiber.hpp"

#include <cassert>
#include <utility>

namespace exe::fiber {

Fiber* FiberHandle::Release() {
  assert(IsValid());
  return std::exchange(fiber_, nullptr);
}

void FiberHandle::Resume() {
  // Not implemented
  // Use Release
}

}  // namespace exe::fiber
