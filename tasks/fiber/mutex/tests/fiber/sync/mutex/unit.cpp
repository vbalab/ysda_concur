#include <wheels/test/framework.hpp>

#include <exe/sched/run_loop.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sync/mutex.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(Mutex) {
  SIMPLE_TEST(JustWorks) {
    sched::RunLoop scheduler;

    fiber::Mutex mutex;
    size_t cs = 0;

    fiber::Go(scheduler, [&] {
      for (size_t j = 0; j < 11; ++j) {
        std::lock_guard guard(mutex);
        ++cs;
      }
    });

    scheduler.Run();

    ASSERT_EQ(cs, 11);
  }

  SIMPLE_TEST(Counter) {
    sched::RunLoop scheduler;

    fiber::Mutex mutex;
    size_t cs = 0;

    static const size_t kFibers = 5;
    static const size_t kSectionsPerFiber = 5;

    for (size_t i = 0; i < kFibers; ++i) {
      fiber::Go(scheduler, [&] {
        for (size_t j = 0; j < kSectionsPerFiber; ++j) {
          std::lock_guard guard(mutex);

          ++cs;
          fiber::Yield();
        }
      });
    }

    scheduler.Run();

    fmt::println("# cs = {}, expected = {}",
                 cs, kFibers * kSectionsPerFiber);

    ASSERT_EQ(cs, kFibers * kSectionsPerFiber);
  }

  SIMPLE_TEST(SuspendFiber) {
    sched::RunLoop scheduler;

    fiber::Mutex mutex;

    fiber::Go(scheduler, [&] {
      mutex.Lock();
      for (size_t i = 0; i < 11; ++i) {
        fiber::Yield();
      }
      mutex.Unlock();
    });

    bool cs = false;

    fiber::Go(scheduler, [&] {
      mutex.Lock();
      cs = true;
      mutex.Unlock();
    });

    {
      size_t tasks = scheduler.RunAtMost(5);
      ASSERT_EQ(tasks, 5);

      ASSERT_FALSE(cs);
    }

    scheduler.Run();

    ASSERT_TRUE(cs);
  }
}

RUN_ALL_TESTS()
