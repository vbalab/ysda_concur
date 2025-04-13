#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/view/timers.hpp>

#include <exe/thread/wait_group.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(MultiThread) {
  SIMPLE_TEST(IntrusiveTask) {
    runtime::MultiThread mt{4};
    mt.WithTimers().Start();

    class Work : public runtime::timer::TimerBase {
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
      runtime::Timers(mt).Set(1s, &work);
      wg.Wait();
    }

    mt.Stop();
  }
}

RUN_ALL_TESTS()
