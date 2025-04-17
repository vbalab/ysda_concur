#include <gc/shared_ptr.hpp>

#include <twist/ed/std/thread.hpp>

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>

using namespace gc;  // NOLINT

TEST_SUITE(StressAtomicSharedPtr) {
  TWIST_STRESS_TEST(StoreLoad, 10s) {
    AtomicSharedPtr<std::string> asp;

    asp.Store(MakeShared<std::string>("Initial"));

    twist::ed::std::thread reader([&] {
      course::test::TimeBudget budget;

      while (budget) {
        auto sp = asp.Load();
        ASSERT_TRUE(sp);
      }
    });

    twist::ed::std::thread writer([&] {
      course::test::TimeBudget budget;

      while (budget) {
        asp.Store(MakeShared<std::string>("Writer"));
      }
    });

    reader.join();
    writer.join();
  }
}

RUN_ALL_TESTS()
