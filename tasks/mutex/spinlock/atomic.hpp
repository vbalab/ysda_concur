#pragma once

#include "atomic_ops.hpp"

namespace stdlike {

// ~ std::atomic<int64_t>

class Atomic {
  using Storage = AtomicInt64;

 public:
  // Underlying value type
  using Value = Int64;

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
  Storage storage_;
};

}  // namespace stdlike
