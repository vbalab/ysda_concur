#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>

#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/select.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

#include <random>

using namespace exe;  // NOLINT

TEST_SUITE(RendezvousSelectFairness) {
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
    constexpr size_t kTargetSwitches = 128;

    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> xs;
      fiber::RendezvousChannel<int> ys;

      fiber::RendezvousChannel<int> quit;

      fiber::WaitGroup wg;
      wg.Add(2);

      for (auto chan : {xs, ys}) {
        fiber::Go([chan, quit, &wg] mutable {
          while (true) {
            int v = 1;
            auto c = fiber::Select(
                chan.SendClause(v),
                quit.ReceiveClause()).index();
            if (c == 1) {
              break;
            }
          }

          wg.Done();
        });
      }

      SwitchCounter switches;

      while (switches.Get() < kTargetSwitches) {
        auto chan = fiber::Select(
            xs.ReceiveClause(),
            ys.ReceiveClause()).index();
        switches.OnChannel(chan);
        fiber::Yield();
      }

      quit.Send(1);
      quit.Send(1);
      wg.Wait();
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(ReceiveReceive) {
    constexpr size_t kTargetSwitches = 128;

    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> xs;
      fiber::RendezvousChannel<int> ys;

      fiber::RendezvousChannel<int> quit;

      fiber::WaitGroup wg;
      wg.Add(2);

      for (auto chan : {xs, ys}) {
        fiber::Go([chan, quit, &wg] mutable {
          while (true) {
            auto chan_id =
                fiber::Select(
                    chan.ReceiveClause(),
                    quit.ReceiveClause()).index();
            if (chan_id == 1) {
              break;
            }
          }

          wg.Done();
        });
      }

      SwitchCounter switches;

      while (switches.Get() < kTargetSwitches) {
        int v = 1;
        auto chan = fiber::Select(
            xs.SendClause(v),
            ys.SendClause(v)).index();
        switches.OnChannel(chan);
        fiber::Yield();
      }

      quit.Send(1);
      quit.Send(1);
      wg.Wait();
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SendReceive) {
    constexpr size_t kTargetSwitches = 128;

    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> xs;
      fiber::RendezvousChannel<int> ys;

      fiber::RendezvousChannel<int> quit;

      fiber::WaitGroup wg;
      wg.Add(2);

      fiber::Go([xs, quit, &wg] mutable {
        while (true) {
          auto chan = fiber::Select(
              xs.ReceiveClause(),
              quit.ReceiveClause()).index();
          if (chan == 1) {
            break;
          }
        }

        wg.Done();
      });

      fiber::Go([ys, quit, &wg] mutable {
        while (true) {
          int v = 1;
          auto chan = fiber::Select(
              ys.SendClause(v),
              quit.ReceiveClause()).index();
          if (chan == 1) {
            break;
          }
        }
        wg.Done();
      });

      SwitchCounter switches;

      while (switches.Get() < kTargetSwitches) {
        int v = 1;
        auto chan = fiber::Select(
            xs.SendClause(v),
            ys.ReceiveClause()).index();
        switches.OnChannel(chan);
        fiber::Yield();
      }

      quit.Send(1);
      quit.Send(1);
      wg.Wait();
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SelectSelect1) {
    constexpr size_t kTargetSwitches = 128;

    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> xs;
      fiber::RendezvousChannel<int> ys;

      fiber::WaitGroup wg;
      wg.Add(2);

      // Sender
      fiber::Go([xs, ys, &wg] mutable {
        std::mt19937 twister(41);

        SwitchCounter switches;
        while (switches.Get() < kTargetSwitches) {
          int v = 1;
          auto chan = fiber::Select(
              xs.SendClause(v),
              ys.SendClause(v)).index();
          switches.OnChannel(chan);

          if (twister() % 2 == 0) {
            fiber::Yield();
          }
        }

        wg.Done();
      });

      // Receiver
      fiber::Go([xs, ys, &wg] mutable {
        std::mt19937 twister(42);

        SwitchCounter switches;
        while (switches.Get() < kTargetSwitches) {
          auto chan = fiber::Select(
              xs.ReceiveClause(),
              ys.ReceiveClause()).index();
          switches.OnChannel(chan);

          if (twister() % 2 == 0) {
            fiber::Yield();
          }
        }
        wg.Done();
      });

      wg.Wait();
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SelectSelect2) {
    constexpr size_t kTargetSwitches = 128;

    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> xs;
      fiber::RendezvousChannel<int> ys;

      fiber::WaitGroup wg;
      wg.Add(2);

      for (size_t i = 0; i < 2; ++i) {
        fiber::Go([xs, ys, seed = i, &wg] mutable {
          std::mt19937 twister(seed);

          SwitchCounter switches;
          while (switches.Get() < kTargetSwitches) {
            int v = 1;
            auto chan = fiber::Select(
                xs.SendClause(v),
                ys.ReceiveClause()).index();
            switches.OnChannel(chan);

            if (twister() % 2 == 0) {
              fiber::Yield();
            }
          }

          wg.Done();
        });

        std::swap(xs, ys);  // Rotate
      }

      wg.Wait();
      done = true;
    });

    loop.RunTasks();
    ASSERT_TRUE(done);
  }
}

RUN_ALL_TESTS()
