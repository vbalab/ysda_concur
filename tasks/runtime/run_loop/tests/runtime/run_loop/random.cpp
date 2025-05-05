#include <exe/runtime/run_loop.hpp>
#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sched/yield.hpp>
#include <exe/fiber/sched/sleep_for.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/ed/std/thread.hpp>

using namespace exe;  // NOLINT

TEST_SUITE(RandomizeRunLoop) {
  TWIST_RANDOMIZE(Stop1, 5s) {
    runtime::RunLoop loop;

    twist::ed::std::thread t([&] {
      loop.Stop();
    });

    loop.Run();
  }

  TWIST_RANDOMIZE(Stop2, 5s) {
    runtime::MultiThread mt{4};
    mt.Start();

    runtime::RunLoop flag;

    fiber::Go(mt, [&] {
      for (size_t i = 0; i < 3; ++i) {
        fiber::Yield();
      }
      flag.Stop();
    });

    flag.Run();  // ~ Wait

    mt.Stop();
  }
}
