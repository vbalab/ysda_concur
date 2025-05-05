#include <exe/runtime/run_loop.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

int main() {
  runtime::RunLoop loop;

  fiber::Go(loop, [&] {
    for (size_t i = 0; i < 5; ++i) {
      fmt::println("Step {}", i);
      fiber::Yield();
    }

    loop.Stop();
  });

  loop.Run();

  return 0;
}
