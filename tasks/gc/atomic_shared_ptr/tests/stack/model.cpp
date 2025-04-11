#include "../../source/lock_free_stack.hpp"

#include <course/test/twist.hpp>
#include <course/test/checksum.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/wg.hpp>
#include <twist/test/body/message.hpp>

static_assert(twist::build::kIsolatedSim);

using TestMessage = twist::test::body::Message<int>;

TEST_SUITE(ModelLockFreeStack) {
  // 3 threads, Push + TryPop, <= 2 preemptions

  constexpr auto kPushPop1Params =
      course::test::twist::model::Params{
          .max_preempts = 2
      };

  TWIST_MODEL(PushPop1, kPushPop1Params) {
    LockFreeStack<TestMessage> stack;

    course::test::CheckSum<int> checksum;

    twist::test::body::WaitGroup wg;

    wg.Add(3, [&](size_t index) {
      {
        int v = (int)index;

        stack.Push(TestMessage::New(v));
        // Checksum
        checksum.Produce(v);
      }

      {
        auto m = stack.TryPop();
        TWIST_TEST_ASSERT(m, "Expected message");
        int v = m->Read();
        checksum.Consume(v);
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");
  }

  // 2 threads, Push + TryPop, <= 4 preemptions

  constexpr auto kPushPop2Params =
      course::test::twist::model::Params{
          .max_preempts = 4
      };

  TWIST_MODEL(PushPop2, kPushPop2Params) {
    LockFreeStack<TestMessage> stack;

    course::test::CheckSum<int> checksum;

    twist::test::body::WaitGroup wg;

    wg.Add(2, [&](size_t index) {
      {
        int v = (int)index;

        stack.Push(TestMessage::New(v));
        // Checksum
        checksum.Produce(v);
      }

      {
        auto m = stack.TryPop();
        TWIST_TEST_ASSERT(m, "Expected message");
        int v = m->Read();
        checksum.Consume(v);
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");
  }
}

RUN_ALL_TESTS()
