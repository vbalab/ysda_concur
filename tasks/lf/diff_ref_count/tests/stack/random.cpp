#include "../../lock_free_stack.hpp"

#include <twist/ed/std/thread.hpp>

#include <course/test/twist.hpp>
#include <course/test/checksum.hpp>

#include <twist/test/assert.hpp>
#include <twist/test/wg.hpp>
#include <twist/test/message.hpp>
#include <twist/test/lock_free.hpp>

static_assert(twist::build::IsolatedSim());

using Message = twist::test::Message<int>;

TEST_SUITE(RandomizeLockFreeStack) {
  TWIST_RANDOMIZE(Chan, 10s) {
    LockFreeStack<Message> stack;

    course::test::CheckSum<int> s;

    twist::ed::std::thread p([&] {
      twist::test::LockFreeScope lf;

      for (int i = 0; i < 5; ++i) {
        stack.Push(Message::New(i));
        twist::test::Progress();
        s.Produce(i);
      }
    });

    {
      twist::test::LockFreeScope lf;

      size_t left = 5;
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
    LockFreeStack<Message> stack;

    int push = 3;

    course::test::CheckSum<int> s;

    twist::test::WaitGroup wg;

    wg.Add(3, [&] {
      twist::test::LockFreeScope lf;

      for (int i = 0; i < push; ++i) {
        stack.Push(Message::New(i));

        // Report thread progress
        twist::test::Progress();

        // Checksum
        s.Produce(i);
      }

      for (int i = 0; i < push; ++i) {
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
