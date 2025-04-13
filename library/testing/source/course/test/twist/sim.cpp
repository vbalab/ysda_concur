#include "sim.hpp"

#if defined(__TWIST_BUILD_ISOLATED_SIM__)

#include <twist/sim.hpp>

namespace course::test::twist {

namespace sim {

static auto MakeScheduler(std::string type) -> std::unique_ptr<::twist::sim::IScheduler> {
  if (type == "Fair") {
    return std::make_unique<::twist::sim::sched::FairScheduler>();
  } else if (type == "Random") {
    return std::make_unique<::twist::sim::sched::RandomScheduler>();
  } else if (type == "Coop") {
    return std::make_unique<::twist::sim::sched::CoopScheduler>();
  } else {
    // Panic
  }
}

void RunSimulation(TestBody body, Params params) {
  if (!::twist::sim::DetCheck(body)) {
    FAIL_TEST("The test routine behaves nondeterministically (in a deterministic simulation)");
  }

  auto scheduler = MakeScheduler(params.scheduler);

  auto result = ::twist::sim::Simulator sim{scheduler.get()};

  ASSERT_TRUE_M(result.Ok(), result.std_err);

  // TODO: Error report, logging
}

}  // namespace sim

}  // namespace course::test::twist

#else

//

#endif