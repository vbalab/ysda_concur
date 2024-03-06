#include <course/test/twist.hpp>

#include <exe/sched/thread_pool.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sync/mutex.hpp>

#include <exe/thread/wait_group.hpp>

#include <twist/assist/random.hpp>
#include <twist/assist/shared.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(RandomizeMutex) {
  TWIST_RANDOMIZE(Contention, 5s) {
    twist::ed::std::random_device rd{};
    twist::assist::Choice choice{rd};

    size_t fibers = choice(1, 6);
    size_t writes = choice(1, 5);


    sched::ThreadPool scheduler{3};
    scheduler.Start();

    {
      thread::WaitGroup test;

      twist::assist::Shared<size_t> owner{0u};
      fiber::Mutex mutex;

      for (size_t i = 0; i < fibers; ++i) {
        test.Add(1);

        fiber::Go(scheduler, [&, i] {
          for (size_t j = 0; j < writes; ++j) {
            mutex.Lock();
            owner.Write(i);
            mutex.Unlock();
          }

          test.Done();
        });
      }

      test.Wait();
    }

    scheduler.Stop();
  }
}

RUN_ALL_TESTS();
