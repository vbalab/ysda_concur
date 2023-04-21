#include <exe/executors/thread_pool.hpp>
#include <exe/executors/submit.hpp>

#include <twist/test/with/wheels/stress.hpp>

#include <twist/test/race.hpp>
#include <twist/test/budget.hpp>
#include <twist/test/repeat.hpp>
#include <twist/test/yield.hpp>
#include <twist/test/random.hpp>

#include <twist/ed/stdlike/atomic.hpp>
#include <twist/ed/stdlike/thread.hpp>

#include <fmt/core.h>

#include <atomic>

using namespace exe;

namespace tests {

////////////////////////////////////////////////////////////////////////////////

void TestOneTask() {
  executors::ThreadPool pool{4};

  pool.Start();

  for (twist::test::Repeat repeat; repeat.Test();) {
    size_t completed = 0;

    executors::Submit(pool, [&] {
      ++completed;
    });

    pool.WaitIdle();

    ASSERT_EQ(completed, 1);
  }

  pool.Stop();
}

////////////////////////////////////////////////////////////////////////////////

void TestSeries() {
  executors::ThreadPool pool{1};

  pool.Start();

  for (twist::test::Repeat repeat; repeat.Test();) {
    const size_t tasks = 1 + repeat.Iter() % 3;

    size_t completed = 0;
    for (size_t i = 0; i < tasks; ++i) {
      executors::Submit(pool, [&] {
        ++completed;
      });
    }

    pool.WaitIdle();

    ASSERT_EQ(completed, tasks);
  }

  pool.Stop();
}

////////////////////////////////////////////////////////////////////////////////

void TestCurrent() {
  executors::ThreadPool pool{2};

  pool.Start();

  for (twist::test::Repeat repeat; repeat.Test();) {
    bool done = false;

    executors::Submit(pool, [&] {
      executors::Submit(*executors::ThreadPool::Current(), [&] {
        done = true;
      });
    });

    pool.WaitIdle();

    ASSERT_TRUE(done);
  }

  pool.Stop();
}

////////////////////////////////////////////////////////////////////////////////

void TestSpawners() {
  executors::ThreadPool pool{4};

  pool.Start();

  twist::test::Repeat repeat;

  while (repeat.Test()) {
    std::atomic<size_t> tasks{0};
    std::atomic<size_t> done{0};

    size_t init = 1 + twist::test::Random(10);

    tasks += init;

    for (size_t i = 0; i < init; ++i) {
      size_t spawn;
      if (twist::test::Random2()) {
        spawn = 1 + twist::test::Random(100);
      } else {
        spawn = twist::test::Random(3);
      }

      tasks += spawn;

      executors::Submit(pool, [&, spawn] {
        // Spawn tasks
        for (size_t j = 0; j < spawn; ++j) {
          executors::Submit(pool, [&done] {
            ++done;
          });
        }

        ++done;
      });
    }

    size_t after = twist::test::Random(5);

    tasks += after;

    for (size_t k = 0; k < after; ++k) {
      executors::Submit(pool, [&done] {
        ++done;
      });
    }

    pool.WaitIdle();

    ASSERT_EQ(tasks.load(), done.load());
  }

  fmt::println("Iterations: {}", repeat.Iter());

  pool.Stop();
}

}  // namespace tests

////////////////////////////////////////////////////////////////////////////////

TEST_SUITE(ThreadPool) {
  TWIST_TEST(OneTask, 5s) {
    tests::TestOneTask();
  }

  TWIST_TEST(Series, 5s) {
    tests::TestSeries();
  }

  TWIST_TEST(Current, 5s) {
    tests::TestCurrent();
  }

  TWIST_TEST(Spawn, 10s) {
    tests::TestSpawners();
  }
}

RUN_ALL_TESTS()
