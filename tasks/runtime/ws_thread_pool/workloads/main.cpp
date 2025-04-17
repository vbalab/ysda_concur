#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

#include <exe/fiber/sync/mutex.hpp>
#include <exe/fiber/sync/wait_group.hpp>

#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>
#include <fmt/chrono.h>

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

void WorkLoadYield() {
  static const size_t kFibers = 128;
  static const size_t kYields = 12345;

  fiber::WaitGroup wg;

  for (size_t i = 0; i < kFibers; ++i) {
    wg.Add(1);
    fiber::Go([&] {
      for (size_t k = 0; k < kYields; ++k) {
        fiber::Yield();
      }

      wg.Done();
    });
  }

  wg.Wait();
}

//////////////////////////////////////////////////////////////////////

void WorkLoadSleepFor() {
  const size_t kFibers = 1024;
  const size_t kSleeps = 1234;

  fiber::WaitGroup wg;

  for (size_t i = 1; i <= kFibers; ++i) {
    wg.Add(1);
    fiber::Go([&] {
      for (size_t k = 0; k < kSleeps; ++k) {
        fiber::SleepFor(((k * i) % 222) * 1us);
      }

      wg.Done();
    });
  }

  wg.Wait();
}

//////////////////////////////////////////////////////////////////////

void WorkLoadMutexes() {
  fiber::WaitGroup wg1;

  static const size_t kClusters = 13;

  for (size_t k = 0; k < kClusters; ++k) {
    wg1.Add(1);

    fiber::Go([&] {
      // Cluster

      fiber::WaitGroup wg2;

      size_t cs1 = 0;
      fiber::Mutex mutex1;

      size_t cs2 = 0;
      fiber::Mutex mutex2;

      static const size_t kFibers = 100;

      for (size_t i = 0; i < kFibers; ++i) {
        wg2.Add(1);

        fiber::Go([&] {
          for (size_t j = 0; j < 65'536; ++j) {
            {
              std::lock_guard g{mutex1};
              ++cs1;
            }

            if (j % 17 == 0) {
              fiber::Yield();
            }

            {
              std::lock_guard g{mutex2};
              ++cs2;
            }
          }

          wg2.Done();
        });
      }

      wg2.Wait();

      wg1.Done();
    });
  }

  wg1.Wait();
}

//////////////////////////////////////////////////////////////////////

void WorkLoadChannels() {
  struct Message {};

  fiber::WaitGroup wg;

  const size_t kPairs = 128;
  const size_t kMessagesPerPair = 100'500;
  const size_t kBufferSize = 7;

  for (size_t k = 0; k < kPairs; ++k) {
    wg.Add(2);

    fiber::BufferedChannel<Message> chan{kBufferSize};

    // Producer
    fiber::Go([chan, &wg] mutable {
      for (size_t i = 0; i < kMessagesPerPair; ++i) {
        chan.Send({});
      }
      wg.Done();
    });

    // Consumer
    fiber::Go([chan, &wg] mutable {
      for (size_t i = 0; i < kMessagesPerPair; ++i) {
        chan.Receive();
      }
      wg.Done();
    });
  }

  wg.Wait();
}

//////////////////////////////////////////////////////////////////////

void WorkLoadContendedChannel() {
  struct Message {};

  const size_t kProducers = 50;
  const size_t kBufferSize = 7;

  fiber::WaitGroup wg;

  fiber::BufferedChannel<Message> chan{kBufferSize};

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
  WorkLoadChannels();
}

//////////////////////////////////////////////////////////////////////

int main() {
  static const size_t kWorkerThreads = 4;

  runtime::MultiThread rt{kWorkerThreads};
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
