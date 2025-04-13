#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/view/tasks.hpp>
#include <exe/thread/wait_group.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(MultiThread) {
  SIMPLE_TEST(IntrusiveTask) {
    runtime::MultiThread mt{4};
    mt.Start();

    class Work : public runtime::task::TaskBase {
     public:
      explicit Work(thread::WaitGroup& wg)
          : wg_(wg) {
      }

      void Run() noexcept override {
        wg_.Done();
      }

     private:
      thread::WaitGroup& wg_;
    };

    {
      thread::WaitGroup wg;

      Work work{wg};

      wg.Add(1);
      runtime::Tasks(mt).Submit(&work);

      wg.Wait();
    }

    mt.Stop();
  }
}

RUN_ALL_TESTS()
