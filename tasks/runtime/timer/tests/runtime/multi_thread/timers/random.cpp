#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/set_timer.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>

#include <twist/assist/preempt.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(MultiThreadTasks) {
  TWIST_STRESS_TEST(SubmitAndWait, 5s) {
    runtime::MultiThread mt{4};
    mt.WithTimers();
    mt.Start();

    course::test::TimeBudget time_budget;

    for (size_t iter = 0; time_budget; ++iter) {
      size_t todo = 1 + iter % 11;

      thread::WaitGroup wg;
      for (size_t i = 1; i <= todo; ++i) {
        wg.Add(1);
        auto delay = i * 100us;
        runtime::SetTimer(mt, delay, [&] {
          wg.Done();
        });
      }

      wg.Wait();
    }

    mt.Stop();
  }

  TWIST_RANDOMIZE(StartStop, 5s) {
    runtime::MultiThread mt{4};
    mt.WithTimers().Start();
    twist::assist::PreemptionPoint();
    mt.Stop();
  }
}

RUN_ALL_TESTS()
