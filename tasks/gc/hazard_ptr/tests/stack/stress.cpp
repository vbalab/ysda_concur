#include "../../source/lock_free_stack.hpp"

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>
#include <course/test/counted.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/lock_free.hpp>
#include <twist/test/body/wg.hpp>

#include <fmt/core.h>

#include <atomic>
#include <random>

//////////////////////////////////////////////////////////////////////

using Value = uint64_t;

//////////////////////////////////////////////////////////////////////

struct TestMessage: public course::test::Counted<TestMessage> {
  Value value;

  explicit TestMessage(Value v)
      : value(v) {
  }
};

//////////////////////////////////////////////////////////////////////

class ValueGenerator {
 public:
  ValueGenerator(size_t seed = 42)
      : twister_(seed) {
  }

  Value Next() {
    return next_(twister_);
  }

 private:
  std::mt19937 twister_;
  std::uniform_int_distribution<Value> next_;
};

//////////////////////////////////////////////////////////////////////

void StressTest(size_t threads, size_t batch_limit) {
  LockFreeStack<TestMessage> stack;

  // Producers-consumers checksum
  twist::test::body::CheckSum<uint64_t> checksum;

  // Statistics
  std::atomic_size_t ops = 0;

  // Hard limit on number of alive objects
  const size_t kAliveMessagesHardLimit = 1024;

  // Run threads

  twist::test::body::WaitGroup wg;

  wg.Add(threads, [&](size_t index) {
    twist::test::body::LockFreeScope lf;

    ValueGenerator values{index};

    course::test::TimeBudget budget;

    for (size_t iter = 0; budget; ++iter) {
      // Choose batch size
      size_t batch = 1 + iter % batch_limit;

      // Push

      for (size_t j = 0; j < batch; ++j) {
        auto v = values.Next();

        checksum.Produce(v);
        stack.Push(TestMessage(v));
        twist::test::body::Progress();

        TWIST_TEST_ASSERT(TestMessage::ObjectCount() < kAliveMessagesHardLimit,
                          "Too many alive messages");

        ops.fetch_add(1, std::memory_order::relaxed);
      }

      // Pop

      for (size_t j = 0; j < batch; ++j) {
        auto m = stack.TryPop();
        twist::test::body::Progress();
        TWIST_TEST_ASSERT(m, "Message expected");
        checksum.Consume(m->value);
      }
    }
  });

  wg.Join();

  // Statistics
  fmt::println("Operations = {}", ops.load());

  TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");
  TWIST_TEST_ASSERT(!stack.TryPop(), "Expected empty stack");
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
