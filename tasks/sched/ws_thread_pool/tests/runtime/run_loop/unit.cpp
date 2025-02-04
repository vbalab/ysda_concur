#include <exe/runtime/run_loop.hpp>
#include <exe/runtime/task/submit.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(RunLoop) {
  SIMPLE_TEST(JustWorks) {
    runtime::RunLoop loop;
    
    size_t step = 0;

    ASSERT_FALSE(loop.NonEmpty());

    ASSERT_FALSE(loop.RunNext());
    ASSERT_EQ(loop.RunAtMost(99), 0);

    runtime::task::Submit(loop, [&] {
      step = 1;
    });

    ASSERT_TRUE(loop.NonEmpty());

    ASSERT_EQ(step, 0);

    runtime::task::Submit(loop, [&] {
      step = 2;
    });

    ASSERT_EQ(step, 0);

    ASSERT_TRUE(loop.RunNext());

    ASSERT_EQ(step, 1);

    ASSERT_TRUE(loop.NonEmpty());

    runtime::task::Submit(loop, [&] {
      step = 3;
    });

    ASSERT_EQ(loop.RunAtMost(99), 2);
    ASSERT_EQ(step, 3);

    ASSERT_FALSE(loop.NonEmpty());
    ASSERT_FALSE(loop.RunNext());
  }

  SIMPLE_TEST(Empty) {
    runtime::RunLoop loop;

    ASSERT_FALSE(loop.RunNext());
    ASSERT_EQ(loop.RunAtMost(7), 0);
    ASSERT_EQ(loop.Run(), 0);
  }

  void Countdown(runtime::RunLoop& loop, size_t k) {
    if (k > 0) {
      runtime::task::Submit(loop, [&loop, k] {
        Countdown(loop, k - 1);
      });
    }
  }

  SIMPLE_TEST(RunAtMost) {
    runtime::RunLoop loop;

    Countdown(loop, 256);

    size_t tasks = 0;
    do {
      tasks += loop.RunAtMost(7);
    } while (loop.NonEmpty());

    fmt::println("{}", tasks);

    ASSERT_EQ(tasks, 256);
  }

  SIMPLE_TEST(RunAtMostNewTasks) {
    runtime::RunLoop loop;

    runtime::task::Submit(loop, [&](){
      runtime::task::Submit(loop, [](){});
    });

    ASSERT_EQ(loop.RunAtMost(2), 2);
  }

  SIMPLE_TEST(Run) {
    runtime::RunLoop loop;

    Countdown(loop, 117);

    ASSERT_EQ(loop.Run(), 117);
  }

  SIMPLE_TEST(RunTwice) {
    runtime::RunLoop loop;

    Countdown(loop, 11);

    ASSERT_EQ(loop.Run(), 11);

    Countdown(loop, 7);

    ASSERT_EQ(loop.Run(), 7);
  }
}

RUN_ALL_TESTS()
