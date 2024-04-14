#include <exe/future/contract.hpp>

#include <twist/sim.hpp>

#include <twist/test/assert.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

static_assert(twist::build::IsolatedSim());

TEST_SUITE(InspectContract) {
  SIMPLE_TEST(Resources) {
    twist::sim::sched::FairScheduler scheduler;
    twist::sim::Simulator simulator{&scheduler};

    auto result = simulator.Run([] {
      using namespace exe;  // NOLINT

      auto alloc1  = twist::sim::stat::AllocationCount();
      auto atomic1 = twist::sim::stat::AtomicCount();

      auto [f, p] = future::Contract<int>();

      std::move(p).Set(4);

      auto alloc2  = twist::sim::stat::AllocationCount();
      auto atomic2 = twist::sim::stat::AtomicCount();

      TWIST_TEST_ASSERT((alloc2 - alloc1) <= 1, "Excessive dynamic memory allocations");
      TWIST_TEST_ASSERT((atomic2 - atomic1) <= 1, "Excessive synchronization");

      std::move(f).Consume([](int) {});
    });

    if (!result.Ok()) {
      FAIL_TEST(result.std_err);
    }
  }
}

RUN_ALL_TESTS()
