#include <exe/runtime/run_loop.hpp>

#include <exe/runtime/view/tasks.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(RunLoop) {
  SIMPLE_TEST(IntrusiveTask) {
    runtime::RunLoop loop;

    struct StopLoop final : runtime::task::TaskBase {
      explicit StopLoop(runtime::RunLoop& loop)
          : loop_(loop) {
      }

      void Run() noexcept override {
        loop_.Stop();
      }

     private:
      runtime::RunLoop& loop_;
    };

    {
      StopLoop stop{loop};
      runtime::Tasks(loop).Submit(&stop);
      loop.Run();
    }
  }
}

RUN_ALL_TESTS()
