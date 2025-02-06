#include "../../source/lock_free_stack.hpp"

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/message.hpp>
#include <twist/test/body/wg.hpp>

static_assert(twist::build::IsolatedSim());

using TestMessage = twist::test::body::Message<int>;

TEST_SUITE(ModelLockFreeStack) {
  // 3 threads, Push + TryPop, <= 2 preemptions

  constexpr auto kPushPop1Params =
      course::test::twist::model::Params{
          .max_preempts = 2
      };

  TWIST_MODEL(PushPop1, kPushPop1Params) {
    LockFreeStack<TestMessage> stack;

    twist::test::body::CheckSum<int> s;

    twist::test::body::WaitGroup wg;

    wg.Add(3, [&](size_t index) {
      {
        int d = (int)index;

        stack.Push(TestMessage::New(d));
        // Checksum
        s.Produce(d);
      }

      {
        auto m = stack.TryPop();
        TWIST_TEST_ASSERT(m, "Expected message");
        int d = m->Read();
        s.Consume(d);
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");
  }

  // 2 threads, Push + TryPop, <= 4 preemptions

  constexpr auto kPushPop2Params =
      course::test::twist::model::Params{
          .max_preempts = 4
      };

  TWIST_MODEL(PushPop2, kPushPop2Params) {
    LockFreeStack<TestMessage> stack;

    twist::test::body::CheckSum<int> s;

    twist::test::body::WaitGroup wg;

    wg.Add(2, [&](size_t index) {
      {
        int d = (int)index;

        stack.Push(TestMessage::New(d));
        // Checksum
        s.Produce(d);
      }

      {
        auto m = stack.TryPop();
        TWIST_TEST_ASSERT(m, "Expected message");
        int d = m->Read();
        s.Consume(d);
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");
  }
}

RUN_ALL_TESTS()
