#include <exe/runtime/manual_loop.hpp>
#include <exe/runtime/submit_task.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(ManualLoop) {
  SIMPLE_TEST(JustWorks) {
    runtime::ManualLoop loop;
    
    size_t step = 0;

    ASSERT_FALSE(loop.NonEmpty());

    ASSERT_FALSE(loop.RunNextTask());
    ASSERT_EQ(loop.RunAtMostTasks(99), 0);

    runtime::SubmitTask(loop, [&] {
      step = 1;
    });

    ASSERT_TRUE(loop.NonEmpty());

    ASSERT_EQ(step, 0);

    runtime::SubmitTask(loop, [&] {
      step = 2;
    });

    ASSERT_EQ(step, 0);

    ASSERT_TRUE(loop.RunNextTask());

    ASSERT_EQ(step, 1);

    ASSERT_TRUE(loop.NonEmpty());

    runtime::SubmitTask(loop, [&] {
      step = 3;
    });

    ASSERT_EQ(loop.RunAtMostTasks(99), 2);
    ASSERT_EQ(step, 3);

    ASSERT_FALSE(loop.NonEmpty());
    ASSERT_FALSE(loop.RunNextTask());
  }

  SIMPLE_TEST(Empty) {
    runtime::ManualLoop loop;

    ASSERT_FALSE(loop.RunNextTask());
    ASSERT_EQ(loop.RunAtMostTasks(7), 0);
    ASSERT_EQ(loop.RunTasks(), 0);
  }

  void Countdown(runtime::ManualLoop& loop, size_t k) {
    if (k > 0) {
      runtime::SubmitTask(loop, [&loop, k] {
        Countdown(loop, k - 1);
      });
    }
  }

  SIMPLE_TEST(RunAtMostTasks) {
    runtime::ManualLoop loop;

    Countdown(loop, 256);

    size_t tasks = 0;
    do {
      tasks += loop.RunAtMostTasks(7);
    } while (loop.NonEmpty());

    fmt::println("{}", tasks);

    ASSERT_EQ(tasks, 256);
  }

  SIMPLE_TEST(RunAtMostNewTasks) {
    runtime::ManualLoop loop;

    runtime::SubmitTask(loop, [&] {
      runtime::SubmitTask(loop, [] {
        //
      });
    });

    ASSERT_EQ(loop.RunAtMostTasks(2), 2);
  }

  SIMPLE_TEST(RunTasks) {
    runtime::ManualLoop loop;

    Countdown(loop, 117);

    ASSERT_EQ(loop.RunTasks(), 117);
  }

  SIMPLE_TEST(RunTasksTwice) {
    runtime::ManualLoop loop;

    Countdown(loop, 11);

    ASSERT_EQ(loop.RunTasks(), 11);

    Countdown(loop, 7);

    ASSERT_EQ(loop.RunTasks(), 7);
  }
}

RUN_ALL_TESTS()
