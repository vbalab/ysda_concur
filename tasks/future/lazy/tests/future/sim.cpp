#include <exe/runtime/multi_thread.hpp>

#include <exe/future/make/just.hpp>

#include <exe/future/combine/seq/after.hpp>
#include <exe/future/combine/seq/map.hpp>
#include <exe/future/combine/seq/via.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/sim.hpp>

#include <twist/test/body/assert.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

TEST_SUITE(SimLazyFutures) {
  TWIST_SIMULATION(Allocations, "Fair") {
    runtime::MultiThread mt{3};
    mt.WithTimers()
        .Start();

    {
      auto f = future::Just()
               | future::Via(mt)
               | future::After(1h)
               | future::Map([](Unit) { return 43; });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 43);
    }

    mt.Stop();
  }
}
