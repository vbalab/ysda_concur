#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>

#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/select.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe; // NOLINT

TEST_SUITE(RendezvousChannelSelect) {
  SIMPLE_TEST(SuspendRecvRecv1) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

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

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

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

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 15;
    static constexpr int kY = 31;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
      auto s = fiber::Select(
          xs.SendClause(x),
          ys.ReceiveClause());

      ASSERT_EQ(s.index(), 1);
      ASSERT_EQ(std::get<1>(s), kY);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, ys] mutable {
      ys.Send(kY);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv12) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 17;
    static constexpr int kY = 35;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
      auto s = fiber::Select(
          ys.ReceiveClause(),
          xs.SendClause(x));

      ASSERT_EQ(s.index(), 0);
      ASSERT_EQ(std::get<0>(s), kY);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, ys] mutable {
      ys.Send(kY);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv2) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 17;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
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
      auto v = xs.Receive();
      ASSERT_EQ(v, kX);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendRecv22) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 17;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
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
      auto v = xs.Receive();
      ASSERT_EQ(v, kX);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendSend1) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 17;
    static constexpr int kY = 35;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
      auto y = kY;

      auto s = fiber::Select(
          xs.SendClause(x),
          ys.SendClause(y));

      ASSERT_EQ(s.index(), 0);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, xs] mutable {
      auto v = xs.Receive();
      ASSERT_EQ(v, kX);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(SuspendSendSend2) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<int> xs;
    fiber::RendezvousChannel<int> ys;

    static constexpr int kX = 17;
    static constexpr int kY = 35;

    bool done = false;

    fiber::Go(loop, [&, xs, ys] mutable {
      auto x = kX;
      auto y = kY;

      auto s = fiber::Select(
          xs.SendClause(x),
          ys.SendClause(y));

      ASSERT_EQ(s.index(), 1);

      done = true;
    });

    {
      size_t tasks = loop.RunTasks();
      ASSERT_LT(tasks, 5);
      ASSERT_FALSE(done);
    }

    fiber::Go(loop, [&, ys] mutable {
      auto v = ys.Receive();
      ASSERT_EQ(v, kY);
    });

    loop.RunTasks();

    ASSERT_TRUE(done);
  }

  struct X {};
  struct Y {};

  SIMPLE_TEST(MixTypes1) {
    runtime::Sandbox loop;

    fiber::RendezvousChannel<X> xs;
    fiber::RendezvousChannel<Y> ys;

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

    fiber::RendezvousChannel<X> xs;
    fiber::RendezvousChannel<Y> ys;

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

    fiber::RendezvousChannel<MoveOnly> xs;
    fiber::RendezvousChannel<MoveOnly> ys;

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

    fiber::RendezvousChannel<MoveOnly> xs;
    fiber::RendezvousChannel<MoveOnly> ys;

    fiber::Go(loop, [xs, ys] mutable {
      xs.Receive();
      ys.Receive();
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

    fiber::RendezvousChannel<NonDefaultConstructible> xs;
    fiber::RendezvousChannel<NonDefaultConstructible> ys;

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

    fiber::RendezvousChannel<NonDefaultConstructible> xs;
    fiber::RendezvousChannel<NonDefaultConstructible> ys;

    fiber::Go(loop, [xs, ys] mutable {
      xs.Receive();
      ys.Receive();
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
}

RUN_ALL_TESTS()
