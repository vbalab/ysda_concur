#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/buffered.hpp>

// Testing

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

#include <optional>

using namespace exe; // NOLINT

TEST_SUITE(BufferedChannel) {
  SIMPLE_TEST(JustWorks) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::BufferedChannel<int> chan{7};

      fiber::Go([chan] mutable {
        chan.Send(1);
        chan.Send(2);
        chan.Send(3);
      });

      {
        ASSERT_EQ(chan.Receive(), 1);
        ASSERT_EQ(chan.Receive(), 2);
        ASSERT_EQ(chan.Receive(), 3);
      }

      done = true;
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
      fiber::BufferedChannel<MoveOnly> chan{3};

      chan.Send({});
      chan.Send({});

      chan.Receive();
      chan.Receive();

      done = true;
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(NonDefaultConstructibleItem) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::BufferedChannel<NonDefaultConstructible> chan{1};

      chan.Send({42});

      chan.Receive();

      done = true;
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendReceiver) {
    runtime::Sandbox loop;

    // Shared state
    std::optional<fiber::BufferedChannel<int>> chan;

    bool done = false;

    // Receiver
    fiber::Go(loop, [&] mutable {
      chan.emplace(3);

      int value = chan->Receive();  // <-- Suspended
      ASSERT_EQ(value, 17);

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
      chan->Send(17);  // <-- Resume suspended receiver
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSender) {
    runtime::Sandbox loop;

    // Shared state
    std::optional<fiber::BufferedChannel<int>> chan;

    int sent = 0;

    // Sender
    fiber::Go(loop, [&] mutable {
      chan.emplace(2);

      for (int v = 0; v < 3; ++v) {
        chan->Send(v);
        ++sent;
      }
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_EQ(sent, 2);
    }

    bool done = false;

    // Receiver
    fiber::Go(loop, [&] mutable {
      {
        int v = chan->Receive();  // <-- Resume suspended sender
        ASSERT_EQ(v, 0);
      }

      fiber::Yield();

      ASSERT_EQ(chan->Receive(), 1);
      ASSERT_EQ(chan->Receive(), 2);

      chan.reset();
      done = true;
    });

    // Receive + Complete sender
    loop.RunAtMostTasks(2);

    ASSERT_EQ(sent, 3);

    // Complete receiver
    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(Fifo) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::BufferedChannel<int> chan{7};

      const int kMessages = 17;

      fiber::WaitGroup wg;
      wg.Add(2);

      fiber::Go([&wg, chan] mutable {
        for (int i = 0; i < kMessages; ++i) {
          chan.Send(i);

          if (i % 3 == 0) {
            fiber::Yield();
          }
        }

        wg.Done();
      });

      fiber::Go([&wg, chan] mutable {
        for (int j = 0; j < kMessages; ++j) {
          ASSERT_EQ(chan.Receive(), j);

          if (j % 2 == 0) {
            fiber::Yield();
          }
        }

        wg.Done();
      });

      wg.Wait();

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
