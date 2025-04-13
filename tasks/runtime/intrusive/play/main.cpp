#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/view/tasks.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

struct HelloTask final : runtime::task::TaskBase {
  void Run() noexcept override {
    fmt::println("No allocations!");
  }
};

int main() {
  runtime::Sandbox loop;

  {
    HelloTask hello;

    runtime::Tasks(loop).Submit(&hello);

    loop.RunTasks();
  }

  return 0;
}
