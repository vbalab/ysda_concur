#include "../../source/gc/shared_ptr.hpp"

#include <twist/ed/std/thread.hpp>

#include <course/test/checksum.hpp>
#include <course/test/twist.hpp>

#include <twist/assist/shared.hpp>
#include <twist/test/body/assert.hpp>
#include <twist/test/body/lock_free.hpp>
#include <twist/test/body/message.hpp>
#include <twist/test/body/wg.hpp>


static_assert(twist::build::kIsolatedSim);

using namespace gc;  // NOLINT

TEST_SUITE(ModelAtomicSharedPtr) {
  constexpr auto kCompareExchangeParams =
      course::test::twist::model::Params{.max_preempts = 4};

  auto CompareExchangeWriter(int worker_num, int other_num) {
    return [worker_num, other_num](
               AtomicSharedPtr<twist::assist::Shared<int>>& asp,
               SharedPtr<twist::assist::Shared<int>> expected) {
      twist::test::body::LockFreeScope lf;

      int expected_num = expected->Read();
      auto desired = MakeShared<twist::assist::Shared<int>>(worker_num);

      if (asp.CompareExchangeWeak(expected, desired)) {
        // CompareExchange success
        twist::test::body::Progress();

        TWIST_TEST_ASSERT(expected->Read() == expected_num,
                          "Expected value changed");

        // CompareExchanges results check
        auto result = asp.Load();
        TWIST_TEST_ASSERT(result->Read() == worker_num,
                          "Desired value not set");
        twist::test::body::Progress();
        return;
      }

      // CompareExchange fail
      twist::test::body::Progress();

      int v = expected->Read();
      TWIST_TEST_ASSERT(v == expected_num || v == other_num,
                        "Expected changed wrong");

      // CompareExchanges results check
      auto result = asp.Load();
      twist::test::body::Progress();

      int v2 = result->Read();

      if (v == expected_num) {
        TWIST_TEST_ASSERT(v2 == expected_num || v2 == other_num,
                          "Result not consistent");
      } else {
        TWIST_TEST_ASSERT(v2 == other_num, "Result not consistent");
      }
    };
  }

  TWIST_MODEL(CompareExchange, kCompareExchangeParams) {
    using SharedInt = twist::assist::Shared<int>;

    // Init

    AtomicSharedPtr<SharedInt> asp;
    auto expected = MakeShared<SharedInt>(5);

    asp.Store(expected);

    twist::test::body::WaitGroup wg;

    wg.Add(2, [&](size_t index) {
      // nums = {0, 1} for 0 worker
      // nums = {1, 0} for 1 worker
      CompareExchangeWriter(index, 1 - index)(asp, expected);
    });

    wg.Join();
  }
}

RUN_ALL_TESTS()