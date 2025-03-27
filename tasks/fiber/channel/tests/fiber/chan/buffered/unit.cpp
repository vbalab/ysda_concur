#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>

#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

#include <atomic>

using namespace exe; // NOLINT

TEST_SUITE(Channel) {
  SIMPLE_TEST(JustWorks) {
    runtime::Sandbox loop;

    bool done = false;

    fiber::Go(loop, [&done] {
      fiber::BufferedChannel<int> chan{7};

      chan.Send(1);
      chan.Send(2);
      chan.Send(3);

      ASSERT_EQ(chan.Receive(), 1);
      ASSERT_EQ(chan.Receive(), 2);
      ASSERT_EQ(chan.Receive(), 3);

      done = true;
    });

    size_t tasks = loop.RunTasks();

    ASSERT_EQ(tasks, 1);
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

    fiber::Go(loop, [] {
      fiber::BufferedChannel<MoveOnly> chan{3};

      chan.Send({});
      chan.Send({});

      chan.Receive();
      chan.Receive();
    });

    loop.RunTasks();
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(NonDefaultConstructibleItem) {
    runtime::Sandbox loop;

    fiber::Go(loop, [] {
      fiber::BufferedChannel<NonDefaultConstructible> chan{1};

      chan.Send({42});

      chan.Receive();
    });

    loop.RunTasks();
  }

  SIMPLE_TEST(SuspendReceiver) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> chan{3};

    bool done = false;

    // Receiver
    fiber::Go(loop, [&done, chan] mutable {
      int value = chan.Receive();  // <-- Suspended
      ASSERT_EQ(value, 17);
      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 3);
      ASSERT_FALSE(done);
    }

    // Sender
    fiber::Go(loop, [chan] mutable {
      chan.Send(17);  // <-- Resume suspended receiver
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSender) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> chan{2};

    int sent = 0;

    // Sender
    fiber::Go(loop, [&sent, chan] mutable {
      for (int v = 0; v < 3; ++v) {
        chan.Send(v);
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
    fiber::Go(loop, [&done, chan] mutable {
      {
        int v = chan.Receive();  // <-- Resume suspended sender
        ASSERT_EQ(v, 0);
      }

      fiber::Yield();

      ASSERT_EQ(chan.Receive(), 1);
      ASSERT_EQ(chan.Receive(), 2);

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

    fiber::BufferedChannel<int> chan{7};

    const int kMessages = 17;

    fiber::Go(loop, [chan] mutable {
      for (int i = 0; i < kMessages; ++i) {
        chan.Send(i);

        if (i % 3 == 0) {
          fiber::Yield();
        }
      }
    });

    bool done = false;

    fiber::Go(loop, [&done, chan] mutable {
      for (int j = 0; j < kMessages; ++j) {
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

  SIMPLE_TEST(Fairness) {
    runtime::MultiThread mt{1};
    mt.Start();

    thread::WaitGroup test;

    test.Add(1);

    fiber::Go(mt, [&test] {
      fiber::BufferedChannel<int> xs{1};
      fiber::BufferedChannel<int> ys{1};

      fiber::WaitGroup wg;
      wg.Add(3);

      std::atomic_bool stop = false;

      fiber::Go([&, xs, ys] mutable {
        while (!stop) {
          ys.Receive();
          // Ping
          xs.Send(1);
        }
        wg.Done();
      });

      fiber::Go([&, xs, ys] mutable {
        ys.Send(1);
        while (!stop) {
          xs.Receive();
          // Pong
          ys.Send(1);
        }
        wg.Done();
      });

      fiber::Go([&] {
        for (size_t i = 0; i < 10; ++i) {
          fiber::Yield();
        }

        stop = true;
        wg.Done();
      });

      wg.Wait();

      test.Done();
    });

    test.Wait();

    mt.Stop();
  }
}

RUN_ALL_TESTS()
