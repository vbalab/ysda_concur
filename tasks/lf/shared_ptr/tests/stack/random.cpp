#include "../../lock_free_stack.hpp"

#include <twist/ed/std/thread.hpp>

#include <twist/assist/random.hpp>

#include <course/test/twist.hpp>
#include <course/test/checksum.hpp>

#include <twist/test/assert.hpp>
#include <twist/test/wg.hpp>
#include <twist/test/message.hpp>
#include <twist/test/lock_free.hpp>

static_assert(twist::build::IsolatedSim());

using TestMessage = twist::test::Message<int>;

TEST_SUITE(RandomizeLockFreeStack) {
  TWIST_RANDOMIZE(Chan, 10s) {
    twist::ed::std::random_device rd;
    twist::assist::Choice choice{rd};

    const size_t pushes = 1 + choice(5);

    LockFreeStack<TestMessage> stack;

    course::test::CheckSum<int> s;

    twist::ed::std::thread p([&, pushes] {
      twist::test::LockFreeScope lf;

      for (int i = 0; i < (int)pushes; ++i) {
        stack.Push(TestMessage::New(i));
        twist::test::Progress();
        s.Produce(i);
      }
    });

    {
      twist::test::LockFreeScope lf;

      size_t left = pushes;
      while (left > 0) {
        auto m = stack.TryPop();
        twist::test::Progress();

        if (m) {
          int v = m->Read();  // Happens-before
          s.Consume(v);  // Checksum
          --left;
        }
      }
    }

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");

    p.join();
  }

  TWIST_RANDOMIZE(PushPop, 10s) {
    twist::ed::std::random_device rd;
    twist::assist::Choice choice{rd};

    const size_t threads = 2 + choice(4);
    const size_t pushes = 1 + choice(5);

    LockFreeStack<TestMessage> stack;

    course::test::CheckSum<int> s;

    twist::test::WaitGroup wg;

    wg.Add(threads, [&, pushes] {
      twist::test::LockFreeScope lf;

      for (int i = 0; i < (int)pushes; ++i) {
        stack.Push(TestMessage::New(i));

        // Report thread progress
        twist::test::Progress();

        // Checksum
        s.Produce(i);
      }

      for (size_t i = 0; i < pushes; ++i) {
        auto m = stack.TryPop();

        // Not empty
        TWIST_TEST_ASSERT(m, "Expected message");

        // Report thread progress
        twist::test::Progress();

        // Assuming m has value
        int v = m->Read();  // Happens-before
        s.Consume(v);
      }

    });

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");

    wg.Join();
  }
}

RUN_ALL_TESTS()
