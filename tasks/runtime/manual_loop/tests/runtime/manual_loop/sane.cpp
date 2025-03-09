#include <exe/runtime/manual_loop.hpp>
#include <exe/runtime/submit_task.hpp>

#include <twist/sim.hpp>
#include <twist/test/body/assert.hpp>

#include <wheels/test/framework.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

TEST_SUITE(RunLoop) {
  SIMPLE_TEST(NoSynchronization) {
    twist::sim::sched::CoopScheduler scheduler;
    twist::sim::Simulator simulator{&scheduler};

    auto result = simulator.Run([] {
      runtime::ManualLoop loop;

      runtime::SubmitTask(loop, []{
        //
      });

      TWIST_TEST_ASSERT(loop.RunTasks() == 1, "Missing task");

      size_t atomic_count = twist::sim::stat::AtomicCount();
      TWIST_TEST_ASSERT(atomic_count == 0, "Unexpected synchronization");
    });

    ASSERT_TRUE(result.Ok());
  }
}

RUN_ALL_TESTS()
