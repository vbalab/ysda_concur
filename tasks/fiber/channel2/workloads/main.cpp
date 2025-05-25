#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sync/wait_group.hpp>
#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>
#include <fmt/chrono.h>

#include <thread>  // std::thread::hardware_concurrency

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

//////////////////////////////////////////////////////////////////////

class Timer {
  using Clock = std::chrono::high_resolution_clock;
  using Instant = Clock::time_point;

 public:
  Timer() {
    Reset();
  }

  void Reset() {
    start_ = Clock::now();
  }

  auto Elapsed() const {
    return Clock::now() - start_;
  }

 private:
  Instant start_;
};

//////////////////////////////////////////////////////////////////////

void WorkLoadContendedChannel() {
  struct Message {
    //
  };

  const size_t kProducers = 50;

  fiber::WaitGroup wg;

  fiber::RendezvousChannel<Message> chan;

  for (size_t k = 0; k < kProducers; ++k) {
    wg.Add(2);

    const size_t kMessagesPerProducer = 100'500;

    // Producer
    fiber::Go([chan, &wg] mutable {
      for (size_t i = 0; i < kMessagesPerProducer; ++i) {
        chan.Send({});
      }
      wg.Done();
    });

    // Consumer
    fiber::Go([chan, &wg] mutable {
      for (size_t i = 0; i < kMessagesPerProducer; ++i) {
        chan.Receive();
      }
      wg.Done();
    });
  }

  wg.Wait();
}

//////////////////////////////////////////////////////////////////////

void WorkLoadMain(runtime::View /*rt*/) {
  WorkLoadContendedChannel();
}

//////////////////////////////////////////////////////////////////////

int main() {
  const size_t num_workers = std::thread::hardware_concurrency();

  runtime::MultiThread rt{num_workers};
  rt.WithTimers().Start();

  while (true) {
    Timer timer;

    {
      thread::WaitGroup main;
      main.Add(1);

      fiber::Go(rt, [&] {
        WorkLoadMain(rt);
        main.Done();
      });

      main.Wait();
    }

    const auto elapsed = timer.Elapsed();
    fmt::println("{}", std::chrono::duration_cast<std::chrono::milliseconds>(elapsed));
  }

  rt.Stop();

  return 0;
}
