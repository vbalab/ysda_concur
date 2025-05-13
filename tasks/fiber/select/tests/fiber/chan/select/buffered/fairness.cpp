#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>

#include <exe/fiber/chan/buffered.hpp>
#include <exe/fiber/chan/select.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

#include <array>

using namespace exe; // NOLINT

TEST_SUITE(SelectFairness) {
  SIMPLE_TEST(SendSend) {
    runtime::Sandbox loop;

    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    std::array<size_t, 2> counts{};

    fiber::Go(loop, [xs, ys, &counts] mutable {
      for (size_t i = 0; i < kRounds; ++i) {
        int v = 1;
        auto chan = fiber::Select(
                        xs.SendClause(v),
                        ys.SendClause(v)).index();

        if (chan == 0) {
          xs.Receive();
        } else {
          ys.Receive();
        }
        ++counts[chan];
      }
    });

    loop.RunTasks();

    ASSERT_GE(counts[0], kThreshold);
    ASSERT_GE(counts[1], kThreshold);
  }

  SIMPLE_TEST(RecvRecv) {
    runtime::Sandbox loop;

    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    std::array<size_t, 2> counts{};

    xs.Send(1);
    ys.Send(1);

    fiber::Go(loop, [xs, ys, &counts] mutable {
      for (size_t i = 0; i < kRounds; ++i) {
        auto chan = fiber::Select(
                        xs.ReceiveClause(),
                        ys.ReceiveClause()).index();

        if (chan == 0) {
          xs.Send(1);
        } else {
          ys.Send(1);
        }
        ++counts[chan];
      }
    });

    loop.RunTasks();

    ASSERT_GE(counts[0], kThreshold);
    ASSERT_GE(counts[1], kThreshold);
  }

  SIMPLE_TEST(RecvSend) {
    runtime::Sandbox loop;

    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    std::array<size_t, 2> counts{};

    xs.Send(1);

    fiber::Go(loop, [xs, ys, &counts] mutable {
      for (size_t i = 0; i < kRounds; ++i) {
        int v = 1;
        auto chan = fiber::Select(
                        xs.ReceiveClause(),
                        ys.SendClause(v)).index();

        if (chan == 0) {
          xs.Send(1);
        } else {
          ys.Receive();
        }
        ++counts[chan];
      }
    });

    loop.RunTasks();

    ASSERT_GE(counts[0], kThreshold);
    ASSERT_GE(counts[1], kThreshold);
  }
}

RUN_ALL_TESTS()
