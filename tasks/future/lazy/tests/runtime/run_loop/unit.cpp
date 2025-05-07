#include <exe/runtime/run_loop.hpp>

#include <exe/runtime/submit_task.hpp>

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

    runtime::SubmitTask(loop, [&] {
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

      runtime::SubmitTask(loop, [&] {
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

    runtime::SubmitTask(loop, [&] {
      runtime::SubmitTask(loop, [&] {
        done = true;
        loop.Stop();
      });
    });

    ASSERT_FALSE(done);

    loop.Run();

    ASSERT_TRUE(done);
  }
}

RUN_ALL_TESTS()
