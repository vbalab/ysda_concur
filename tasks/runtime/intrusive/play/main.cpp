#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/view/tasks.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

struct ExampleTask final : runtime::task::TaskBase {
  void Run() noexcept override {
    fmt::println("No allocations!");
  }
};

int main() {
  runtime::Sandbox loop;

  {
    ExampleTask example;

    runtime::Tasks(loop).Submit(&example);

    loop.RunTasks();
  }

  return 0;
}
