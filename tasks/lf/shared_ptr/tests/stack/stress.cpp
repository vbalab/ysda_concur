#include "../../lock_free_stack.hpp"

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>
#include <course/test/checksum.hpp>

#include <twist/test/assert.hpp>
#include <twist/test/lock_free.hpp>
#include <twist/test/wg.hpp>

#include <fmt/core.h>

#include <atomic>
#include <limits>

//////////////////////////////////////////////////////////////////////

template <typename T>
struct Counted {
  static std::atomic<size_t> count;
  static size_t limit;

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
    TWIST_TEST_ASSERT(
        count.fetch_add(1, std::memory_order::relaxed) + 1 < limit,
        "Too many alive objects");
  }

  static void DecrementCount() {
    count.fetch_sub(1, std::memory_order::relaxed);
  }
};

template <typename T>
std::atomic<size_t> Counted<T>::count = 0;

template <typename T>
size_t Counted<T>::limit = std::numeric_limits<size_t>::max();

//////////////////////////////////////////////////////////////////////

struct Widget: public Counted<Widget> {
  size_t data;

  explicit Widget(size_t d)
      : data(d) {
  }
};

//////////////////////////////////////////////////////////////////////

void StressTest(size_t threads, size_t batch_size_limit) {
  LockFreeStack<Widget> stack;

  // Producers-consumers checksum
  course::test::CheckSum<size_t> s;

  // Statistics
  std::atomic<size_t> ops{0};

  // Set hard limit on number of alive objects
  Widget::SetLimit(1024);

  // Run threads

  twist::test::WaitGroup wg;

  wg.Add(threads, [&] {
    twist::test::LockFreeScope lf;

    course::test::TimeBudget budget;

    for (size_t iter = 0; budget; ++iter) {
      // Choose batch size
      size_t batch = 1 + iter % batch_size_limit;

      // Push

      for (size_t j = 0; j < batch; ++j) {
        Widget w{iter};

        s.Produce(w.data);
        stack.Push(std::move(w));
        twist::test::Progress();

        ops.fetch_add(1, std::memory_order::relaxed);
      }

      // Pop

      for (size_t j = 0; j < batch; ++j) {
        auto w = stack.TryPop();
        twist::test::Progress();
        ASSERT_TRUE(w);
        s.Consume(w->data);
      }
    }
  });

  wg.Join();

  // Print statistics
  fmt::println("Operations = {}", ops.load());

  TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");
  TWIST_TEST_ASSERT(!stack.TryPop(), "Expected empty stack");

  {
    size_t alive = Widget::ObjectCount();
    fmt::println("Widgets = {}", alive);
    TWIST_TEST_ASSERT(alive == 0, "Memory leak");
  }
}

//////////////////////////////////////////////////////////////////////

TEST_SUITE(StressLockFreeStack) {
  TWIST_STRESS_TEST(Stress1, 5s) {
    StressTest(2, 2);
  }

  TWIST_STRESS_TEST(Stress2, 5s) {
    StressTest(5, 1);
  }

  TWIST_STRESS_TEST(Stress3, 5s) {
    StressTest(5, 3);
  }

  TWIST_STRESS_TEST(Stress4, 5s) {
    StressTest(5, 5);
  }
}

RUN_ALL_TESTS()
