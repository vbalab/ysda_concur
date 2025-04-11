#include "../source/lock_free_stack.hpp"

#include <fmt/core.h>

#include <cassert>

int main() {
  LockFreeStack<int> stack;

  stack.Push(7);
  auto v = stack.TryPop();

  assert(v);
  fmt::println("TryPop -> {}", *v);

  return 0;
}
