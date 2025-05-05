#include <exe/runtime/run_loop.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

// Testing

#include <wheels/test/framework.hpp>

#include <chrono>
#include <thread>

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT


TEST_SUITE(RunLoop) {
  SIMPLE_TEST(Go) {
    runtime::RunLoop loop;

    bool done = false;

    fiber::Go(loop, [&] {
      done = true;
      loop.Stop();
    });

    ASSERT_FALSE(done);

    loop.Run();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(Go2) {
    runtime::RunLoop loop;

    bool done = false;

    ASSERT_FALSE(done);

    std::thread t([&] {
      std::this_thread::sleep_for(1s);

      fiber::Go(loop, [&] {
        done = true;
        loop.Stop();
      });
    });

    loop.Run();

    ASSERT_TRUE(done);

    t.join();
  }

  SIMPLE_TEST(Yield) {
    runtime::RunLoop loop;

    bool done = false;

    fiber::Go(loop, [&] {
      for (size_t i = 0; i < 5; ++i) {
        fiber::Yield();
      }
      done = true;
      loop.Stop();
    });

    ASSERT_FALSE(done);

    loop.Run();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(WaitGroup) {
    runtime::RunLoop loop;

    bool done = false;

    fiber::Go(loop, [&] {
      size_t wg = 0;

      for (size_t i = 0; i < 4; ++i) {
        ++wg;
        fiber::Go([&wg] {
          for (size_t j = 0; j < 3; ++j) {
            fiber::Yield();
          }
          --wg;
        });
      }

      while (wg > 0) {
        fiber::Yield();
      }

      done = true;
      loop.Stop();
    });

    ASSERT_FALSE(done);

    loop.Run();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SleepFor) {
    return;  // Disabled

    runtime::RunLoop loop;

    bool done = false;

    fiber::Go(loop, [&] {
      for (size_t i = 0; i < 5; ++i) {
        fiber::SleepFor(1s);
      }
      done = true;
      loop.Stop();
    });

    ASSERT_FALSE(done);

    loop.Run();

    ASSERT_TRUE(done);
  }
}

RUN_ALL_TESTS()
