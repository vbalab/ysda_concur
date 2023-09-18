#pragma once

#include "atomic_ops.hpp"

namespace stdlike {

// ~ std::atomic<int64_t>

class Atomic {
 public:
  explicit Atomic(Value initial_value = 0) : storage_(initial_value) {
  }

  // Non-copyable
  Atomic(const Atomic&) = delete;
  Atomic& operator=(const Atomic&) = delete;

  // Non-movable
  Atomic(Atomic&&) = delete;
  Atomic& operator=(Atomic&&) = delete;

  void Store(Value value) {
    AtomicStore(&storage_, value);
  }

  Value Load() {
    return AtomicLoad(&storage_);
  }

  Value Exchange(Value new_value) {
    return AtomicExchange(&storage_, new_value);
  }

 private:
  AtomicStorage storage_;
};

}  // namespace stdlike
