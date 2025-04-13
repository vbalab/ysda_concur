#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/sim.hpp>

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

TEST_SUITE(SleepFor) {
  TWIST_SIMULATION(SandboxNoAllocations, "Fair") {
    runtime::Sandbox loop;

    for (size_t i = 0; i < 3; ++i) {
      fiber::Go(loop, [] {
        for (size_t k = 0; k < 1111; ++k) {
          fiber::SleepFor(10us);
        }
      });
    }

    loop.RunAtMostTasks(10);

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    // Run loop
    while (!loop.IsEmpty()) {
      loop.RunTasks();
      loop.AdvanceClockBy(10us);
    }

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    TWIST_TEST_ASSERT(alloc_count_2 - alloc_count_1 <= 32, "Too many dynamic memory allocations");
  }

  TWIST_SIMULATION(MultiThreadNoAllocations, "Fair") {
    runtime::MultiThread mt{4};
    mt.WithTimers().Start();

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    thread::WaitGroup wg;

    for (size_t i = 0; i < 3; ++i) {
      wg.Add(1);
      fiber::Go(mt, [&wg] {
        for (size_t i = 0; i < 12345; ++i) {
          fiber::SleepFor(10us);
        }
        wg.Done();
      });
    }

    wg.Wait();

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    mt.Stop();

    TWIST_TEST_ASSERT(alloc_count_2 - alloc_count_1 <= 32, "Too many dynamic memory allocations");
  }
}

RUN_ALL_TESTS()
