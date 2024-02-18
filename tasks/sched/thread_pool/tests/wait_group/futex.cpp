#include <exe/wait_group.hpp>

#include <wheels/test/framework.hpp>

#include <twist/sim.hpp>
#include <twist/build.hpp>

static_assert(twist::build::IsolatedSim());

TEST_SUITE(WaitGroup) {
  SIMPLE_TEST(Futex) {
    twist::sim::sched::FairScheduler scheduler;
    twist::sim::Simulator simulator{&scheduler};

    auto result = simulator.Run([] {
      WaitGroup wg;

      static const size_t kWork = 64;

      for (size_t i = 0; i < kWork; ++i) {
        wg.Add(1);
      }

      for (size_t i = 0; i < kWork; ++i) {
        wg.Done();
      }

      wg.Wait();
    });

    ASSERT_TRUE(result.Ok());
    ASSERT_TRUE(simulator.FutexCount() == 0);
  }
}

RUN_ALL_TESTS()
