#include <exe/runtime/thread_pool.hpp>

#include <exe/coro/go.hpp>
#include <exe/coro/sched/jump.hpp>
#include <exe/coro/sync/mutex.hpp>

#include <exe/thread/wait_group.hpp>

#include <course/test/twist.hpp>

#include <twist/assist/random.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/plate.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(RandomizeMutex) {
  TWIST_RANDOMIZE(Lock, 5s) {
    twist::ed::std::random_device rd{};
    twist::assist::Choice choice{rd};

    size_t coros = choice(1, 6);
    size_t writes = choice(1, 5);


    runtime::ThreadPool scheduler{3};
    scheduler.Start();

    {
      thread::WaitGroup test;

      coro::Mutex mutex;
      twist::test::body::Plate plate;

      auto locker = [&] -> coro::Go {
        co_await coro::JumpTo(scheduler);

        for (size_t j = 0; j < writes; ++j) {
          auto guard = co_await mutex.ScopedLock();
          plate.Access();
        }

        test.Done();
      };

      for (size_t i = 0; i < coros; ++i) {
        test.Add(1);
        locker();
      }

      test.Wait();

      TWIST_TEST_ASSERT(plate.AccessCount() == coros * writes, "Missing cs");
    }

    scheduler.Stop();
  }
}

RUN_ALL_TESTS();
