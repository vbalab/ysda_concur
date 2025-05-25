#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/submit_task.hpp>

#include <exe/thread/wait_group.hpp>

#include <course/test/twist.hpp>

#include <twist/build.hpp>

#include <twist/ed/std/thread.hpp>
#include <twist/ed/std/chrono.hpp>
#include <twist/ed/std/random.hpp>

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

//////////////////////////////////////////////////////////////////////

void ExternalSubmits() {
  size_t num_threads = twist::test::body::Choose(3, 6);

  runtime::MultiThread pool{num_threads};
  pool.Start();

  {
    size_t num_tasks = 1 + twist::test::body::Choose(num_threads);

    auto start = SteadyNow();

    thread::WaitGroup wg;
    wg.Add(num_tasks);

    for (size_t i = 0; i < num_tasks; ++i) {
      runtime::SubmitTask(pool, [&] {
        Sleep1s();
        wg.Done();
      });
    }

    wg.Wait();

    auto elapsed = SteadyNow() - start;
    TWIST_TEST_ASSERT(elapsed < 1500ms, "Unbalanced");
  }

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

void InternalSubmits() {
  size_t num_threads = twist::test::body::Choose(3, 6);

  runtime::MultiThread pool{num_threads};
  pool.Start();

  {
    size_t num_tasks = 1 + twist::test::body::Choose(num_threads);

    auto start = SteadyNow();

    thread::WaitGroup wg;

    wg.Add(1);
    runtime::SubmitTask(pool, [&] {
      wg.Add(num_tasks);

      for (size_t i = 0; i < num_tasks; ++i) {
        runtime::SubmitTask(pool, [&] {
          Sleep1s();
          wg.Done();
        });
      }

      wg.Done();
    });

    wg.Wait();

    auto elapsed = SteadyNow() - start;

    TWIST_TEST_ASSERT(elapsed < 1500ms, "Unbalanced");
  }

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

void MixedSubmits() {
  twist::ed::std::random_device rd;
  std::mt19937 twister{rd()};

  runtime::MultiThread pool{6};
  pool.Start();

  {
    auto start = SteadyNow();

    size_t ext_tasks = 1 + twister() % 3;

    thread::WaitGroup wg;

    wg.Add(ext_tasks);

    for (size_t i = 0; i < ext_tasks; ++i) {
      bool spawn = (twister() % 2) == 0;

      runtime::SubmitTask(pool, [&pool, &wg, spawn] {
        if (spawn) {
          wg.Add(1);
          runtime::SubmitTask(pool, [&wg] {
            Sleep1s();
            wg.Done();
          });
        }

        Sleep1s();
        wg.Done();
      });
    }

    wg.Wait();

    auto elapsed = SteadyNow() - start;

    TWIST_TEST_ASSERT(elapsed < 1500ms, "Unbalanced");
  }

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

TEST_SUITE(MultiThreadTasksLoadBalancing) {
  TWIST_RANDOMIZE(ExternalSubmits, 10s) {
    ExternalSubmits();
  }

  TWIST_RANDOMIZE(InternalSubmits, 10s) {
    InternalSubmits();
  }

  TWIST_RANDOMIZE(MixedSubmits, 10s) {
    MixedSubmits();
  }
}

RUN_ALL_TESTS()
