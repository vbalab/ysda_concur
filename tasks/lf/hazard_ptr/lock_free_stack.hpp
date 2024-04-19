#pragma once

#include <twist/ed/std/atomic.hpp>

#include <hazard/manager.hpp>

#include <twist/assist/memory.hpp>
#include <twist/trace/scope.hpp>

#include <cstdlib>  // std::abort
#include <optional>

// Treiber unbounded MPMC lock-free stack

template <typename T>
class LockFreeStack {
  struct Node {
    T value;
    // ???
  };

 public:
  LockFreeStack() {
    // Not implemented
  }

  void Push(T /*value*/) {
    // Not implemented
  }

  std::optional<T> TryPop() {
    std::abort();  // Not implemented
  }

  ~LockFreeStack() {
    // Not implemented
  }

 private:
  // ???
};
