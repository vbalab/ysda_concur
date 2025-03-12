#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/sandbox.hpp>

#include <exe/runtime/submit_task.hpp>
#include <exe/runtime/set_timer.hpp>

#include <exe/thread/wait_group.hpp>

#include <fmt/core.h>

#include <cassert>

using namespace std::chrono_literals;  // NOLINT

void MultiThreadExample() {
  using namespace exe;  // NOLINT

  runtime::MultiThread mt{4};
  mt.WithTimers()
      .Start();

  thread::WaitGroup wg;

  {
    wg.Add(1);
    runtime::SubmitTask(mt, [&] {
      wg.Done();
    });
    wg.Wait();
  }

  {
    wg.Add(1);
    runtime::SetTimer(mt, 1s, [&] {
      wg.Done();
    });
    wg.Wait();
  }

  mt.Stop();
}

void SandboxExample() {
  using namespace exe;  // NOLINT

  runtime::Sandbox sandbox;

  runtime::SetTimer(sandbox, 1s, [] {
    fmt::println("Alarm");
  });

  sandbox.AdvanceClockBy(1s);
  sandbox.RunNextTask();

  assert(sandbox.IsEmpty());
}

int main() {
  MultiThreadExample();
  SandboxExample();

  return 0;
}
