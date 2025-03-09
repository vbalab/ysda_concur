#include "../source/queue_spinlock.hpp"

#include <wheels/test/framework.hpp>

#include <thread>

#include <fmt/core.h>

TEST_SUITE(QueueSpinLock) {
  SIMPLE_TEST(LockUnlock) {
    QueueSpinLock spinlock;

    {
      QueueSpinLock::Guard guard{spinlock};  // <-- Acquired
      // Critical section
    }  // <-- Released
  }

  SIMPLE_TEST(SequentialLockUnlock) {
    QueueSpinLock spinlock;

    {
      QueueSpinLock::Guard guard{spinlock};
      // Critical section
    }

    {
      QueueSpinLock::Guard guard{spinlock};
      // Critical section
    }
  }

  SIMPLE_TEST(ConcurrentIncrements) {
    QueueSpinLock spinlock;
    size_t counter = 0;

    const size_t kIncrementsPerThread = 1024;

    auto contender = [&] {
      for (size_t i = 0; i < kIncrementsPerThread; ++i) {
        QueueSpinLock::Guard guard{spinlock};

        size_t current = counter;
        std::this_thread::yield();
        counter = current + 1;
      }
    };

    std::thread t1(contender);
    std::thread t2(contender);
    t1.join();
    t2.join();

    fmt::println("Shared counter value: {}", counter);

    ASSERT_EQ(counter, 2 * kIncrementsPerThread);
  }
}

RUN_ALL_TESTS()
