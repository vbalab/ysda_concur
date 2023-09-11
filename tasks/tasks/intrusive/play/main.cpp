#include <exe/executors/manual.hpp>

#include <fmt/core.h>

using namespace exe;

// Hand-crafted task
struct HelloTask : executors::TaskBase {
  void Run() noexcept override {
    fmt::println("Hello, world!");
  }
};

int main() {
  // No dynamic memory allocations here!

  executors::ManualExecutor scheduler;

  {
    HelloTask hello;
    scheduler.Submit(&hello);
    scheduler.Drain();
  }

  return 0;
}
