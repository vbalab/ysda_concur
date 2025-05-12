#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>

#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/buffered.hpp>
#include <exe/fiber/chan/select.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe; // NOLINT

TEST_SUITE(BufferedChannelSelect) {
  SIMPLE_TEST(RecvSend1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      {
        auto x = 2;

        auto s = fiber::Select(
            xs.SendClause(x),
            ys.ReceiveClause());

        ASSERT_EQ(s.index(), 0);
      }

      {
        auto x = xs.Receive();
        ASSERT_EQ(x, 2);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
    }

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(RecvSend2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      {
        auto x = 3;

        auto s = fiber::Select(
            ys.ReceiveClause(),
            xs.SendClause(x));

        ASSERT_EQ(s.index(), 1);
      }

      {
        auto x = xs.Receive();
        ASSERT_EQ(x, 3);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
    }

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SendSend) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = 2;
      auto y = 3;

      auto s = fiber::Select(
          xs.SendClause(x),
          ys.SendClause(y));

      if (s.index() == 0) {
        xs.Receive();
      } else {
        ys.Receive();
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
    }

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendRecvRecv1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    static constexpr int kMessage = 17;

    bool done = false;

    fiber::Go(loop, [&done, xs, ys] mutable {
      auto s = fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      ASSERT_EQ(s.index(), 0);
      ASSERT_EQ(std::get<0>(s), kMessage);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [xs] mutable {
      xs.Send(kMessage);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendRecvRecv2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    static constexpr int kMessage = 17;

    bool done = false;

    fiber::Go(loop, [&done, xs, ys] mutable {
      auto s = fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      ASSERT_EQ(s.index(), 1);
      ASSERT_EQ(std::get<1>(s), kMessage);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [ys] mutable {
      ys.Send(kMessage);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      {
        int x = 1;
        xs.Send(x);
      }

      {
        auto x = 2;
        auto s = fiber::Select(
            xs.SendClause(x),
            ys.ReceiveClause());

        ASSERT_EQ(s.index(), 1);
        ASSERT_EQ(std::get<1>(s), 3);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs, ys] mutable {
      ys.Send(3);
      xs.Receive();
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv12) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      {
        int x = 1;
        xs.Send(x);
      }

      {
        auto x = 2;
        auto s = fiber::Select(
            ys.ReceiveClause(),
            xs.SendClause(x));

        ASSERT_EQ(s.index(), 0);
        ASSERT_EQ(std::get<0>(s), 3);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs, ys] mutable {
      ys.Send(3);
      xs.Receive();
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      xs.Send(1);

      auto x = 2;
      auto s = fiber::Select(
          xs.SendClause(x),
          ys.ReceiveClause());

      ASSERT_EQ(s.index(), 0);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs] mutable {
      {
        auto v = xs.Receive();
        ASSERT_EQ(v, 1);
      }

      {
        auto v = xs.Receive();
        ASSERT_EQ(v, 2);
      }
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv22) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      xs.Send(1);

      auto x = 2;
      auto s = fiber::Select(
          ys.ReceiveClause(),
          xs.SendClause(x));

      ASSERT_EQ(s.index(), 1);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs] mutable {
      {
        auto v = xs.Receive();
        ASSERT_EQ(v, 1);
      }

      {
        auto v = xs.Receive();
        ASSERT_EQ(v, 2);
      }
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendSend1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      xs.Send(1);
      ys.Send(1);

      {
        auto x = 2;
        auto y = 3;

        auto s = fiber::Select(
            xs.SendClause(x),
            ys.SendClause(y));

        ASSERT_EQ(s.index(), 0);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs] mutable {
      ASSERT_EQ(xs.Receive(), 1);

      ASSERT_EQ(xs.Receive(), 2);
      ASSERT_EQ(ys.Receive(), 1);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendSend2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<int> xs{1};
    fiber::BufferedChannel<int> ys{1};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      xs.Send(1);
      ys.Send(1);

      {
        auto x = 2;
        auto y = 3;

        auto s = fiber::Select(
            xs.SendClause(x),
            ys.SendClause(y));

        ASSERT_EQ(s.index(), 1);
      }

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs] mutable {
      ASSERT_EQ(ys.Receive(), 1);

      ASSERT_EQ(xs.Receive(), 1);
      ASSERT_EQ(ys.Receive(), 3);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  struct X {};
  struct Y {};

  SIMPLE_TEST(MixTypes1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<X> xs{2};
    fiber::BufferedChannel<Y> ys{3};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto s = fiber::Select(
          ys.ReceiveClause(),
          xs.ReceiveClause());

      ASSERT_EQ(s.index(), 1);

      done = true;
    });

    fiber::Go(loop, [xs] mutable {
      xs.Send({});
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(MixTypes2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<X> xs{3};
    fiber::BufferedChannel<Y> ys{2};

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      Y y{};

      auto s = fiber::Select(
          xs.ReceiveClause(),
          ys.SendClause(y));

      ASSERT_EQ(s.index(), 1);

      done = true;
    });

    fiber::Go(loop, [ys] mutable {
      ys.Receive();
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

  SIMPLE_TEST(MoveOnlyItem1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<MoveOnly> xs{1};
    fiber::BufferedChannel<MoveOnly> ys{1};

    fiber::Go(loop, [xs, ys] mutable {
      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());
    });

    fiber::Go(loop, [xs, ys] mutable {
      xs.Send({});
      ys.Send({});
    });

    loop.RunTasks();
  }

  SIMPLE_TEST(MoveOnlyItem2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<MoveOnly> xs{1};
    fiber::BufferedChannel<MoveOnly> ys{1};

    fiber::Go(loop, [xs, ys] mutable {
      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());
    });

    fiber::Go(loop, [xs, ys] mutable {
      {
        MoveOnly m;

        fiber::Select(
            xs.SendClause(m),
            ys.SendClause(m));
      }

      {
        MoveOnly m;

        fiber::Select(
            xs.SendClause(m),
            ys.SendClause(m));
      }
    });

    loop.RunTasks();
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(DefaultConstructibleItem1) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<NonDefaultConstructible> xs{2};
    fiber::BufferedChannel<NonDefaultConstructible> ys{3};

    fiber::Go(loop, [xs, ys] mutable {
      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());
    });

    fiber::Go(loop, [xs, ys] mutable {
      xs.Send({1});
      ys.Send({2});
    });

    loop.RunTasks();
  }

  SIMPLE_TEST(NonDefaultConstructibleItem2) {
    runtime::Sandbox loop;

    fiber::BufferedChannel<NonDefaultConstructible> xs{1};
    fiber::BufferedChannel<NonDefaultConstructible> ys{1};

    fiber::Go(loop, [xs, ys] mutable {
      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());
    });

    fiber::Go(loop, [xs, ys] mutable {
      {
        NonDefaultConstructible m{1};

        fiber::Select(
            xs.SendClause(m),
            ys.SendClause(m));
      }

      {
        NonDefaultConstructible m{2};

        fiber::Select(
            xs.SendClause(m),
            ys.SendClause(m));
      }
    });

    loop.RunTasks();
  }

  SIMPLE_TEST(FairSend) {
    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    runtime::Sandbox loop;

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

  SIMPLE_TEST(FairReceive) {
    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    runtime::Sandbox loop;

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

  SIMPLE_TEST(FairMixed) {
    constexpr size_t kRounds = 1024;
    constexpr size_t kThreshold = 16;

    runtime::Sandbox loop;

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
