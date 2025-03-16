#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>

#include <exe/fiber/sync/mutex.hpp>
#include <exe/fiber/sync/wait_group.hpp>

#include <exe/thread/wait_group.hpp>

#include <exe/util/defer.hpp>

#include <mutex>  // std::lock_guard

#include <fmt/core.h>

using namespace exe;  // NOLINT

int main() {
  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;
  example.Add(1);

  fiber::Go(rt, [&example] {
    fiber::Mutex mutex;
    size_t cs = 0;

    fiber::WaitGroup wg;

    for (size_t i = 0; i < 123; ++i) {
      wg.Add(1);

      fiber::Go([&] {
        Defer defer([&wg] {
          wg.Done();
        });

        for (size_t j = 0; j < 1024; ++j) {
          std::lock_guard guard{mutex};
          ++cs;  // <-- в критической секции
        }
      });
    }

    wg.Wait();

    fmt::println("# critical sections: {}", cs);

    example.Done();
  });

  example.Wait();

  rt.Stop();

  return 0;
}
