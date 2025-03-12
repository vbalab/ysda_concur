#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

#include <wheels/test/framework.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(Fibers) {
  SIMPLE_TEST(SleepFor) {
    runtime::Sandbox sandbox;

    bool done = false;

    fiber::Go(sandbox, [&] {
      fiber::SleepFor(1s);
      done = true;
    });

    {
      size_t count = sandbox.RunTasks();
      ASSERT_EQ(count, 1);
    }

    ASSERT_FALSE(done);

    sandbox.AdvanceClockBy(2s);

    {
      size_t count = sandbox.RunTasks();
      ASSERT_EQ(count, 1);
      ASSERT_TRUE(done);
    }
  }

  SIMPLE_TEST(SleepFor2) {
    runtime::Sandbox sandbox;

    bool done = false;

    fiber::Go(sandbox, [&] {
      fiber::SleepFor(2s);
      done = true;
    });

    {
      size_t count = sandbox.RunTasks();
      ASSERT_EQ(count, 1);
    }

    ASSERT_FALSE(done);

    sandbox.AdvanceClockBy(1s);

    {
      size_t count = sandbox.RunTasks();
      ASSERT_EQ(count, 0);
    }

    ASSERT_FALSE(done);

    sandbox.AdvanceClockBy(2s);

    {
      size_t count = sandbox.RunTasks();
      ASSERT_EQ(count, 1);
    }

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SleepFor3) {
    runtime::Sandbox sandbox;

    bool done = false;

    fiber::Go(sandbox, [&done] {
      bool stop = false;

      fiber::Go([&stop] {
        fiber::SleepFor(3s);
        stop = true;
      });

      while (!stop) {
        fiber::Yield();
      }

      done = true;
    });

    {
      {
        size_t count = sandbox.RunAtMostTasks(7);
        ASSERT_EQ(count, 7);
      }

      ASSERT_FALSE(done);

      sandbox.AdvanceClockBy(5s);
      sandbox.RunTasks();

      ASSERT_TRUE(done);
    }
  }

  SIMPLE_TEST(SleepSort) {
    runtime::Sandbox sandbox;

    std::array<int, 7> in = {3, 5, 2, 1, 4, 6, 7};
    std::vector<int> out;

    for (int v : in) {
      fiber::Go(sandbox, [&out, v] {
        fiber::SleepFor(1s * v);
        out.push_back(v);
      });
    }

    do {
      sandbox.RunAtMostTasks(3);
      sandbox.AdvanceClockBy(1s);
    } while (!sandbox.IsDone());

    for (int i = 0; i < 7; ++i) {
      ASSERT_EQ(i+1, out[i]);
    }
  }
}

RUN_ALL_TESTS()
