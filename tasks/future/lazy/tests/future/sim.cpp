#include <exe/runtime/multi_thread.hpp>

#include <exe/future/make/just.hpp>
#include <exe/future/make/spawn.hpp>

#include <exe/future/combine/seq/map.hpp>
#include <exe/future/combine/seq/flat_map.hpp>
#include <exe/future/combine/seq/via.hpp>

#include <exe/future/run/get.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/sim.hpp>

#include <twist/test/body/assert.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

TEST_SUITE(SimLazyFutures) {
  TWIST_SIMULATION(AllocationsSpawn, "Fair") {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto alloc_count_1 = twist::sim::stat::AllocationCount();

      {
        auto f = future::Spawn(mt, [] {
          return 42;
        });

        auto v = future::Get(std::move(f));

        TWIST_TEST_ASSERT(v == 42, "Broken futures");
      }

      auto alloc_count_2 = twist::sim::stat::AllocationCount();

      TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1,
                        "Zero-cost futures expected");
    }

    mt.Stop();
  }

  TWIST_SIMULATION(AllocationsFlatMap, "Fair") {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto alloc_count_1 = twist::sim::stat::AllocationCount();

      {
        auto f = future::Just()
                 | future::Via(mt)
                 | future::Map([](Unit) {
                     return unit;
                   })
                 | future::FlatMap([&](Unit) {
                     return future::Spawn(mt, [] { return 9; });
                   });

        auto v = future::Get(std::move(f));

        TWIST_TEST_ASSERT(v == 9, "Broken futures");
      }

      auto alloc_count_2 = twist::sim::stat::AllocationCount();

      TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1,
                        "Zero-cost futures expected");
    }

    mt.Stop();
  }
}

RUN_ALL_TESTS()
