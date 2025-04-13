#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/submit_task.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/sim.hpp>

#include <twist/test/body/assert.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(SubmitTask) {
  TWIST_SIMULATION(SmallAllocation, "Coop") {
    runtime::Sandbox loop;

    size_t bytes_alloc_1 = twist::sim::stat::TotalBytesAllocated();

    {
      bool done = false;

      runtime::SubmitTask(loop, [&done] {
        done = true;
      });

      TWIST_TEST_ASSERT(!done, "Before loop.RunTasks()");

      loop.RunTasks();

      TWIST_TEST_ASSERT(done, "Missing task");
    }

    size_t bytes_alloc_2 = twist::sim::stat::TotalBytesAllocated();

    TWIST_TEST_ASSERT((bytes_alloc_2 - bytes_alloc_1) <= 32, "Too much");
  }
}

RUN_ALL_TESTS()
