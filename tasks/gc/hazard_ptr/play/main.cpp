#include "../source/lock_free_stack.hpp"
#include "../source/lock_free_queue.hpp"

#include <fmt/core.h>

#include <cassert>

int main() {
  {
    // Stack

    LockFreeStack<int> stack;

    stack.Push(7);
    auto v = stack.TryPop();

    assert(v);
    fmt::println("TryPop -> {}", *v);
  }

  {
    // Queue

    LockFreeQueue<int> queue;

    queue.Push(5);
    auto v = queue.TryPop();

    assert(v);
    fmt::println("TryPop -> {}", *v);
  }

  return 0;
}
