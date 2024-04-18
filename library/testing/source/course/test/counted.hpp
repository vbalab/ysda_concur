#pragma once

#include <atomic>

#include <twist/assist/assert.hpp>

namespace course::test {

template <typename T>
struct Counted {
  inline static std::atomic_size_t count = 0;
  inline static size_t limit = std::numeric_limits<size_t>::max();

  Counted() {
    IncrementCount();
  }

  Counted(const Counted&) {
    IncrementCount();
  }

  Counted(Counted&&) {
    IncrementCount();
  }

  Counted& operator=(const Counted&) {
    // No-op
  }

  Counted& operator=(Counted&&) {
    // No-op
  }

  ~Counted() {
    DecrementCount();
  }

  static void SetLimit(size_t value) {
    limit = value;
  }

  static size_t ObjectCount() {
    return count.load();
  }

 private:
  static void IncrementCount() {
    if (count.fetch_add(1, std::memory_order::relaxed) + 1 > limit) {
      ::twist::assist::Panic("Too many alive objects");
    }
  }

  static void DecrementCount() {
    count.fetch_sub(1, std::memory_order::relaxed);
  }
};

}  // namespace course::test
