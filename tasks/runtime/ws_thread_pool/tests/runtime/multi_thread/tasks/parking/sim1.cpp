#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/submit_task.hpp>

#include <exe/thread/wait_group.hpp>

#include <course/test/twist.hpp>

#include <twist/build.hpp>
#include <twist/sim.hpp>

#include <twist/ed/std/chrono.hpp>
#include <twist/ed/std/random.hpp>
#include <twist/ed/std/thread.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/choose.hpp>

#include <fmt/core.h>
#include <fmt/std.h>

#include <chrono>

//////////////////////////////////////////////////////////////////////

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

//////////////////////////////////////////////////////////////////////

static_assert(twist::build::kIsolatedSim);

//////////////////////////////////////////////////////////////////////

// Parking + Load Balancing is hard

//////////////////////////////////////////////////////////////////////

auto SteadyNow() {
  return twist::ed::std::chrono::steady_clock::now();
}

void Sleep1s() {
  twist::ed::std::this_thread::sleep_for(1s);
}

void Sleep1h() {
  twist::ed::std::this_thread::sleep_for(1h);
}

//////////////////////////////////////////////////////////////////////

void ForceParking() {
  size_t num_threads = twist::test::body::Choose(3, 6);
  size_t num_iterations = twist::test::body::Choose(2, 5);

  runtime::MultiThread pool{num_threads};
  pool.Start();

  for (size_t it = 0; it < num_iterations; ++it) {
    size_t num_tasks = 1 + twist::test::body::Choose(num_threads);

    thread::WaitGroup wg;
    wg.Add(num_tasks);

    auto start = SteadyNow();

    for (size_t i = 0; i < num_tasks; ++i) {
      runtime::SubmitTask(pool, [&] {
        size_t num_inner_tasks = twist::test::body::Choose(1, 3);
        wg.Add(num_inner_tasks);

        for (size_t j = 0; j < num_inner_tasks; ++j) {
          runtime::SubmitTask(pool, [&wg] {
            Sleep1s();
            wg.Done();
          });
        }

        Sleep1s();

        wg.Done();
      });
    }

    auto elapsed = SteadyNow() - start;
    TWIST_TEST_ASSERT(elapsed < 2500ms, "Not all the workers work");

    Sleep1h();
    size_t epoch = twist::sim::stat::RunLoopIteration();
    Sleep1h();
    TWIST_TEST_ASSERT(epoch == twist::sim::stat::RunLoopIteration(),
                      "Not parking");

    wg.Wait();
  }

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

TEST_SUITE(MultiThreadTasksParking) {
  TWIST_RANDOMIZE(ForceParking, 10s) {
    ForceParking();
  }
}

RUN_ALL_TESTS()
