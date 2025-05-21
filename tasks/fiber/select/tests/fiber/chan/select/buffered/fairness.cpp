#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>

#include <exe/fiber/chan/buffered.hpp>
#include <exe/fiber/chan/select.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(BufferedSelectFairness) {
  class SwitchCounter {
   public:
    void OnChannel(size_t chan) {
      if (last_channel_ == chan) {
        return;
      }
      last_channel_ = chan;
      ++switch_count_;
    }

    size_t Get() const {
      return switch_count_;
    }

   private:
    size_t last_channel_ = -1;
    size_t switch_count_ = 0;
  };

  SIMPLE_TEST(SendSend) {
    runtime::Sandbox loop;

    constexpr size_t kTargetSwitches = 128;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    bool done = false;

    fiber::Go(loop, [xs, ys, &done] mutable {
      SwitchCounter switches;
      while (switches.Get() < kTargetSwitches) {
        int v = 1;
        auto chan = fiber::Select(
            xs.SendClause(v),
            ys.SendClause(v)).index();

        if (chan == 0) {
          xs.Receive();
        } else {
          ys.Receive();
        }
        switches.OnChannel(chan);
      }
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(RecvRecv) {
    runtime::Sandbox loop;

    constexpr size_t kTargetSwitches = 128;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    bool done = false;

    fiber::Go(loop, [xs, ys, &done] mutable {
      xs.Send(1);
      ys.Send(1);

      SwitchCounter switches;
      while (switches.Get() < kTargetSwitches) {
        auto chan = fiber::Select(
            xs.ReceiveClause(),
            ys.ReceiveClause()).index();

        if (chan == 0) {
          xs.Send(1);
        } else {
          ys.Send(1);
        }
        switches.OnChannel(chan);
      }
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(RecvSend) {
    runtime::Sandbox loop;

    constexpr size_t kTargetSwitches = 128;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};
    bool done = false;

    fiber::Go(loop, [xs, ys, &done] mutable {
      xs.Send(1);

      SwitchCounter switches;
      while (switches.Get() < kTargetSwitches) {
        int v = 1;
        auto chan = fiber::Select(
            xs.ReceiveClause(),
            ys.SendClause(v)).index();

        if (chan == 0) {
          xs.Send(1);
        } else {
          ys.Receive();
        }
        switches.OnChannel(chan);
      }
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }
}

RUN_ALL_TESTS()
