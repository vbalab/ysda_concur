#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sync/wait_group.hpp>
#include <exe/fiber/chan/buffered.hpp>
#include <exe/fiber/chan/rendezvous.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

void RendezvousChannelExample() {
  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;
  example.Add(1);

  fiber::Go(rt, [&example] {
    fiber::RendezvousChannel<int> messages;

    fiber::WaitGroup wg;
    wg.Add(2);

    fiber::Go([&wg, messages] mutable {
      messages.Send(7);

      wg.Done();
    });

    fiber::Go([&wg, messages] mutable {
      auto v = messages.Receive();
      fmt::println("Message = {}", v);

      wg.Done();
    });

    wg.Wait();

    example.Done();
  });

  example.Wait();

  rt.Stop();
}

void BufferedChannelExample() {
  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;
  example.Add(1);

  fiber::Go(rt, [&example] {
    fiber::BufferedChannel<int> messages{4};

    static constexpr int kPoisonPill = -1;

    fiber::WaitGroup wg;
    wg.Add(2);

    // Producer
    fiber::Go([&wg, messages] mutable {  // Захватываем канал по значению,
                                         // владение каналом – разделяемое
      for (int i = 0; i < 100'500; ++i) {
        messages.Send(i);
      }

      messages.Send(kPoisonPill);  // ~ Закрываем канал

      wg.Done();
    });

    {
      // Consumer
      fiber::Go([&wg, messages] mutable {
        size_t count = 0;

        while (true) {
          int v = messages.Receive();

          if (v == kPoisonPill) {
            break;
          }

          ++count;
          // fmt::println("Receive -> {}", v);
        }

        fmt::println("# messages = {}", count);

        wg.Done();
      });
    }

    wg.Wait();

    example.Done();
  });

  example.Wait();

  rt.Stop();
}

int main() {
  RendezvousChannelExample();
  BufferedChannelExample();

  return 0;
}
