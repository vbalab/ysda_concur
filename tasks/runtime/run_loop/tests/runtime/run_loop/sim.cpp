#include <exe/runtime/run_loop.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/sim.hpp>

#include <twist/test/body/assert.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

TEST_SUITE(RunLoop) {
  TWIST_SIMULATION(Threads, "fair") {
    runtime::RunLoop loop;

    fiber::Go(loop, [&] {
      TWIST_TEST_ASSERT(twist::sim::stat::ThreadCount() == 1,
                        "Use current thread");

      fiber::SleepFor(1s);

      TWIST_TEST_ASSERT(twist::sim::stat::ThreadCount() == 1,
                        "Use current thread");

      loop.Stop();
    });

    loop.Run();
  }

  TWIST_SIMULATION(Cpu, "fair") {
    runtime::RunLoop loop;

    fiber::Go(loop, [&] {
      for (size_t i = 0; i < 5; ++i) {
        fiber::SleepFor(1h);
      }

      loop.Stop();
    });

    loop.Run();

    TWIST_TEST_ASSERT(twist::sim::stat::RunLoopIteration() < 32,
                      "Park thread");
  }

  TWIST_SIMULATION(Memory, "fair") {
    runtime::RunLoop loop;

    fiber::Go(loop, [&] {
      for (size_t i = 0; i < 1024; ++i) {
        fiber::Yield();
      }

      loop.Stop();
    });

    loop.Run();

    TWIST_TEST_ASSERT(twist::sim::stat::AllocationCount() < 5,
                      "Too many dynamic memory allocations");
  }
}
