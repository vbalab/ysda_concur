#include <exe/executors/thread_pool.hpp>
#include <exe/executors/manual.hpp>

#include <exe/fibers/sched/go.hpp>
#include <exe/fibers/sched/yield.hpp>

#include <wheels/core/stop_watch.hpp>

#include <wheels/test/framework.hpp>

#include <thread>

using namespace exe;

TEST_SUITE(Fibers) {
  SIMPLE_TEST(JustWorks) {
    executors::ManualExecutor manual;

    bool done = false;

    fibers::Go(manual, [&] {
      done = true;
    });

    ASSERT_FALSE(done);

    size_t tasks = manual.Drain();

    ASSERT_EQ(tasks, 1);
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(Child) {
    executors::ManualExecutor manual;

    size_t done = 0;

    fibers::Go(manual, [&] {
      fibers::Go([&] {
        ++done;
      });

      ++done;
    });

    size_t tasks = manual.Drain();

    ASSERT_EQ(tasks, 2);
    ASSERT_EQ(done, 2);
  }

  SIMPLE_TEST(RunInParallel) {
    executors::ThreadPool pool{3};
    pool.Start();

    std::atomic<size_t> completed{0};

    auto sleeper = [&]() {
      std::this_thread::sleep_for(3s);
      completed.fetch_add(1);
    };

    wheels::StopWatch stop_watch;

    fibers::Go(pool, sleeper);
    fibers::Go(pool, sleeper);
    fibers::Go(pool, sleeper);

    pool.WaitIdle();

    ASSERT_EQ(completed.load(), 3);
    ASSERT_TRUE(stop_watch.Elapsed() < 3s + 500ms);

    pool.Stop();
  }

  SIMPLE_TEST(Yield1) {
    executors::ManualExecutor manual;

    bool done = false;

    fibers::Go(manual, [&] {
      fibers::Yield();
      done = true;
    });

    ASSERT_FALSE(done);

    manual.RunNext();

    ASSERT_FALSE(done);

    manual.RunNext();

    ASSERT_TRUE(done);
    ASSERT_FALSE(manual.RunNext());
  }

  SIMPLE_TEST(Yield2) {
    executors::ManualExecutor manual;

    enum State : int {
      Ping = 0,
      Pong = 1
    };

    int state = Ping;

    fibers::Go(manual, [&] {
      for (size_t i = 0; i < 2; ++i) {
        ASSERT_EQ(state, Ping);
        state = Pong;

        fibers::Yield();
      }
    });

    fibers::Go(manual, [&] {
      for (size_t j = 0; j < 2; ++j) {
        ASSERT_EQ(state, Pong);
        state = Ping;

        fibers::Yield();
      }
    });

    size_t tasks = manual.Drain();

    ASSERT_EQ(tasks, 6);
  }

  SIMPLE_TEST(Yield3) {
    executors::ThreadPool pool{4};

    static const size_t kYields = 1024;

    auto runner = [] {
      for (size_t i = 0; i < kYields; ++i) {
        fibers::Yield();
      }
    };

    fibers::Go(pool, runner);
    fibers::Go(pool, runner);

    pool.Start();

    pool.WaitIdle();
    pool.Stop();
  }

  SIMPLE_TEST(TwoSchedulers) {
    executors::ManualExecutor manual_1;
    executors::ManualExecutor manual_2;

    fibers::Go(manual_1, []{
      fibers::Yield();
    });

    fibers::Go(manual_2, []{
      fibers::Yield();
      fibers::Yield();
    });

    ASSERT_EQ(manual_1.Drain(), 2);
    ASSERT_EQ(manual_2.Drain(), 3);
  }
}

RUN_ALL_TESTS()
