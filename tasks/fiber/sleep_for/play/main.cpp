#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/sandbox.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>

using namespace std::chrono_literals;  // NOLINT

void MultiThreadExample() {
  using namespace exe;  // NOLINT

  runtime::MultiThread mt{4};
  mt.WithTimers()
      .Start();

  thread::WaitGroup wg;

  for (size_t i = 0; i < 128; ++i) {
    wg.Add(1);
    fiber::Go(mt, [&wg] {
      fiber::SleepFor(1s);
      wg.Done();
    });
  }

  wg.Wait();

  mt.Stop();
}

void SandboxExample() {
  using namespace exe;  // NOLINT

  runtime::Sandbox sandbox;

  fiber::Go(sandbox, [] {
    bool flag = false;

    fiber::Go([&flag] {
      fiber::SleepFor(3s);
      flag = true;
    });

    while (!flag) {
      fmt::println("Waiting");
      fiber::Yield();
    }

    fmt::println("Done");
  });

  {
    // Run loop
    while (!sandbox.IsEmpty()) {
      sandbox.RunAtMostTasks(7);
      sandbox.AdvanceClockBy(1s);  // Tick
    }
  }
}

int main() {
  MultiThreadExample();
  SandboxExample();

  return 0;
}
