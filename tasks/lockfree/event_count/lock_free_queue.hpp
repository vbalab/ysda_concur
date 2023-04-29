#pragma once

#include <cstdlib>

// Michael-Scott unbounded MPMC lock-free queue

template <typename T>
class LockFreeQueue {
 public:
  LockFreeQueue() {
    // Not implemented
  }

  void Push(T /*item*/) {
    // Not implemented
  }

  T Pop() {
    std::abort();  // Not implemented
  }

  ~LockFreeQueue() {
    // Not implemented
  }
};
