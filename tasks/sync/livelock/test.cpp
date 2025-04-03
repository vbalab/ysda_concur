#include <wheels/test/framework.hpp>

#include "source/sim.hpp"

#include <tf/rt/scheduler.hpp>

#include <cstdlib>

TEST_SUITE(LiveLock) {
  TEST(Sim, wheels::test::TestOptions().ForceFork()) {
    tf::rt::Scheduler scheduler;

    // Limit number of scheduler run loop iterations
    scheduler.Run([] { LiveLock(); }, /*fuel=*/123456);

    // World is broken, leave it ASAP
    std::exit(0);
  }
}

RUN_ALL_TESTS()
