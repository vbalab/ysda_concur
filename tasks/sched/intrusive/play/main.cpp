#include <exe/sched/run_loop.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

struct HelloTask : sched::task::TaskBase {
  void Run() noexcept override {
    fmt::println("Hello, world!");
  }
};

int main() {
  // No dynamic memory allocations here!

  sched::RunLoop loop;

  {
    HelloTask hello;
    loop.Submit(&hello);
    loop.Run();
  }

  return 0;
}
