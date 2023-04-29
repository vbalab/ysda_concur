#include "../lock_free_queue.hpp"

#include <wheels/test/framework.hpp>

#include <twist/rt/run.hpp>
#include <twist/rt/layer/fiber/runtime/scheduler.hpp>

#include <twist/ed/stdlike/thread.hpp>

// Assume TWIST_FIBERS=ON

TEST_SUITE(WaitGroup) {
  SIMPLE_TEST(Futex1) {
    twist::rt::Run([] {
      auto* scheduler = twist::rt::fiber::Scheduler::Current();

      {
        LockFreeQueue<int> queue;

        for (int i = 0; i < 128; ++i) {
          queue.Push(i);
          int x = queue.Pop();
          ASSERT_TRUE(x == i);
        }
      }

      ASSERT_LT(scheduler->FutexCount(), 7);
    });
  }

  SIMPLE_TEST(Futex2) {
    twist::rt::Run([] {
      auto* scheduler = twist::rt::fiber::Scheduler::Current();

      LockFreeQueue<int> queue;

      {
        // Warmup

        auto contender = [&queue] {
          for (int i = 0; i < 1024; ++i) {
            queue.Push(i);
            queue.Pop();
          }
        };

        twist::ed::stdlike::thread t1(contender);
        twist::ed::stdlike::thread t2(contender);

        t1.join();
        t2.join();
      }

      {
        size_t before = scheduler->FutexCount();

        for (int i = 0; i < 128; ++i) {
          queue.Push(i);
          queue.Pop();
        }

        size_t after = scheduler->FutexCount();

        size_t futex_count = after - before;

        ASSERT_LT(futex_count, 7);
      }
    });
  }
}

RUN_ALL_TESTS()
