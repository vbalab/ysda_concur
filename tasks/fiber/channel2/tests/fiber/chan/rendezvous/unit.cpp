#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>

#include <exe/fiber/sync/event.hpp>
#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/rendezvous.hpp>

// Testing

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

#include <optional>

using namespace exe; // NOLINT

TEST_SUITE(RendezvousChannel) {
  SIMPLE_TEST(JustWorks) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> chan;

      fiber::Go([chan] mutable {
        chan.Send(1);
        chan.Send(2);
        chan.Send(3);
      });

      {
        ASSERT_EQ(chan.Receive(), 1);
        ASSERT_EQ(chan.Receive(), 2);
        ASSERT_EQ(chan.Receive(), 3);

        done = true;
      }
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  struct MoveOnly {
    MoveOnly() = default;

    // Non-movable
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;

    // Movable
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;
  };

  SIMPLE_TEST(MoveOnlyItem) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<MoveOnly> chan;

      fiber::Go([&chan] mutable {
        chan.Send({});
        chan.Send({});
      });

      chan.Receive();
      chan.Receive();

      done = true;
    });

    loop.RunTasks();
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(NonDefaultConstructibleItem) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<NonDefaultConstructible> chan;

      fiber::Go([chan] mutable {
        chan.Send({1});
        chan.Send({2});
      });

      chan.Receive();
      chan.Receive();

      done = true;
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendReceiver) {
    runtime::Sandbox loop;

    // Shared state
    std::optional<fiber::RendezvousChannel<int>> chan;

    static constexpr int kMessage = 17;

    bool done = false;

    // Receiver
    fiber::Go(loop, [&] mutable {
      chan.emplace();

      int v = chan->Receive();  // <-- Suspended
      ASSERT_EQ(v, kMessage);

      chan.reset();
      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 3);
      ASSERT_FALSE(done);
    }

    // Sender
    fiber::Go(loop, [&] mutable {
      chan->Send(kMessage);  // <-- Resume suspended receiver
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSender) {
    runtime::Sandbox loop;

    static constexpr int kMessage = 7;

    // Shared state
    std::optional<fiber::RendezvousChannel<int>> chan;

    bool sent = false;

    // Sender
    fiber::Go(loop, [&sent, chan] mutable {
      chan.emplace();

      chan->Send(kMessage);

      sent = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 3);
      ASSERT_FALSE(sent);
    }

    chan.reset();
    bool done = false;

    // Receiver
    fiber::Go(loop, [&done, chan] mutable {
      {
        int v = chan->Receive();  // <-- Resume suspended sender
        ASSERT_EQ(v, kMessage);
      }

      done = true;
    });

    // Receive + Complete sender
    loop.RunAtMostTasks(2);

    ASSERT_TRUE(sent);

    // Complete receiver
    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(Fifo) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::RendezvousChannel<int> chan;

      const int kNumMessages = 17;

      fiber::Go([chan] mutable {
        // Producer
        for (int i = 0; i < kNumMessages; ++i) {
          chan.Send(i);

          if (i % 3 == 0) {
            fiber::Yield();
          }
        }
      });

      // Consumer
      for (int j = 0; j < kNumMessages; ++j) {
        ASSERT_EQ(chan.Receive(), j);

        if (j % 2 == 0) {
          fiber::Yield();
        }
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 128);
    }

    ASSERT_TRUE(done);
  }
}

RUN_ALL_TESTS()
