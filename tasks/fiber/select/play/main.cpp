#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/chan/buffered.hpp>
#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/select.hpp>

#include <exe/thread/wait_group.hpp>

#include <exe/util/defer.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

void MultiplexExample() {
  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;

  example.Add(1);

  fiber::Go(rt, [&example] {
    Defer defer([&] {
      example.Done();
    });

    static constexpr size_t kXsCapacity = 3;

    fiber::BufferedChannel<int> xs{kXsCapacity};
    fiber::RendezvousChannel<int> ys;

    static constexpr int kPoisonPill = -1;

    static const int kNumMessages = 32;

    // Producers

    example.Add(2);

    fiber::Go([&example, xs] mutable {
      Defer defer([&] {
        example.Done();
      });

      for (int i = 0; i < kNumMessages; ++i) {
        xs.Send(i);
      }
      xs.Send(kPoisonPill);
    });

    fiber::Go([&example, ys] mutable {
      Defer defer([&] {
        example.Done();
      });

      for (int j = 0; j < kNumMessages; ++j) {
        ys.Send(j);
      }
      ys.Send(kPoisonPill);
    });

    // Consumer

    while (xs || ys) {
      auto s = fiber::Select(
          xs.ReceiveClause(),
          ys.ReceiveClause());

      switch (s.index()) {
        case 0: {
          int x = std::get<0>(s);
          if (x != kPoisonPill) {
            fmt::println("x = {}", x);
          } else {
            xs.Release();
          }
          break;
        }
        case 1: {
          int y = std::get<1>(s);
          if (y != kPoisonPill) {
            fmt::println("y = {}", y);
          } else {
            ys.Release();
          }
          break;
        }
      }
    }
  });

  example.Wait();

  rt.Stop();
}

void QuitExample() {
  // https://go.dev/talks/2012/concurrency.slide#37

  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;

  example.Add(1);

  fiber::Go(rt, [&example] {
    Defer defer([&] {
      example.Done();
    });

    struct Quit {};

    fiber::RendezvousChannel<int> nums;
    fiber::RendezvousChannel<Quit> quit;

    example.Add(1);

    fiber::Go([&example, nums, quit] mutable {
      Defer defer([&] {
        example.Done();
      });

      // Producer

      for (int v = 1; true; ++v) {
        auto s = fiber::Select(
            nums.SendClause(v),
            quit.ReceiveClause());

        if (std::holds_alternative<Quit>(s)) {
          break;
        }
      }
    });

    {
      // Consumer

      for (size_t i = 0; i < 10; ++i) {
        int n = nums.Receive();
        fmt::println("n = {}", n);
      }

      quit.Send({});
    }
  });

  example.Wait();

  rt.Stop();
}

int main() {
  MultiplexExample();
  QuitExample();

  return 0;
}
