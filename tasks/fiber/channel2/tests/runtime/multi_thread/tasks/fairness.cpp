#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sync/wait_group.hpp>
#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>

// Testing

#include <wheels/test/framework.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(MultiThreadFairness) {
  struct Unit {};

  static constexpr Unit unit = {};

  SIMPLE_TEST(PingPong1) {
    runtime::MultiThread rt{1};
    rt.Start();

    thread::WaitGroup ex;

    ex.Add(1);

    fiber::Go(rt, [&ex] {
      fiber::BufferedChannel<Unit> xs{1};
      fiber::BufferedChannel<Unit> ys{1};

      fiber::WaitGroup wg;
      wg.Add(3);

      std::atomic_bool stop = false;

      fiber::Go([xs, ys, &stop, &wg] mutable {
        while (!stop) {
          ys.Receive();
          // fmt::println("Ping");
          xs.Send(unit);
        }

        wg.Done();
      });

      fiber::Go([xs, ys, &stop, &wg] mutable {
        ys.Send(unit);
        while (!stop) {
          xs.Receive();
          // fmt::println("Pong");
          ys.Send(unit);
        }

        wg.Done();
      });

      fiber::Go([&] {
        // Setup ping-pong
        for (size_t i = 0; i < 10; ++i) {
          fiber::Yield();
        }

        stop = true;

        wg.Done();
      });

      wg.Wait();

      ex.Done();
    });

    ex.Wait();

    rt.Stop();
  }

  SIMPLE_TEST(PingPong2) {
    runtime::MultiThread rt{1};
    rt.Start();

    thread::WaitGroup ex;

    ex.Add(1);

    fiber::Go(rt, [&ex] {
      fiber::BufferedChannel<Unit> xs{1};
      fiber::BufferedChannel<Unit> ys{1};

      fiber::WaitGroup wg;
      wg.Add(3);

      std::atomic_bool stop = false;

      fiber::Go([xs, ys, &stop, &wg] mutable {
        while (!stop) {
          ys.Receive();
          // fmt::println("Ping");
          xs.Send(unit);
        }

        wg.Done();
      });

      fiber::Go([xs, ys, &stop, &wg] mutable {
        ys.Send(unit);
        while (!stop) {
          xs.Receive();
          // fmt::println("Pong");
          ys.Send(unit);
        }

        wg.Done();
      });

      fiber::Go([&] {
        // Setup ping-pong
        for (size_t i = 0; i < 5; ++i) {
          fiber::Yield();
        }

        wg.Add(2);

        fiber::Go([&] {
          stop = true;
          wg.Done();
        });

        fiber::Go([&] {
          wg.Done();
        });

        wg.Done();
      });

      wg.Wait();

      ex.Done();
    });

    ex.Wait();

    rt.Stop();
  }
}

RUN_ALL_TESTS()
