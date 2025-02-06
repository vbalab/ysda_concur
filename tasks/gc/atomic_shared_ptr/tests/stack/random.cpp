#include "../../source/lock_free_stack.hpp"

#include <twist/ed/std/thread.hpp>

#include <twist/assist/random.hpp>

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/lock_free.hpp>
#include <twist/test/body/message.hpp>
#include <twist/test/body/wg.hpp>

#include <random>

static_assert(twist::build::IsolatedSim());

using TestMessage = twist::test::body::Message<uint64_t>;

TEST_SUITE(RandomizeLockFreeStack) {
  TWIST_RANDOMIZE(Chan, 10s) {
    twist::ed::std::random_device rd;
    twist::assist::Choice choice{rd};

    const size_t pushes = 1 + choice(5);

    LockFreeStack<TestMessage> stack;

    twist::test::body::CheckSum<uint64_t> s;

    twist::ed::std::thread p([&, pushes] {
      twist::test::body::LockFreeScope lf;

      std::mt19937_64 twister{42};

      for (size_t i = 0; i < pushes; ++i) {
        auto d = twister();

        stack.Push(TestMessage::New(d));
        twist::test::body::Progress();
        s.Produce(d);
      }
    });

    {
      twist::test::body::LockFreeScope lf;

      size_t left = pushes;
      while (left > 0) {
        auto m = stack.TryPop();
        twist::test::body::Progress();

        if (m) {
          auto v = m->Read();
          s.Consume(v);  // Checksum
          --left;
        }
      }
    }

    p.join();

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");
  }

  TWIST_RANDOMIZE(PushPop, 30s) {
    twist::ed::std::random_device rd;
    twist::assist::Choice choice{rd};

    const size_t threads = 2 + choice(4);
    const size_t pushes = 1 + choice(5);

    LockFreeStack<TestMessage> stack;

    twist::test::body::CheckSum<uint64_t> s;

    twist::test::body::WaitGroup wg;

    wg.Add(threads, [&, pushes](size_t index) {
      twist::test::body::LockFreeScope lf;

      std::mt19937_64 twister{index};

      for (size_t i = 0; i < pushes; ++i) {
        {
          auto d = twister();

          stack.Push(TestMessage::New(d));

          // Report thread progress
          twist::test::body::Progress();

          // Checksum
          s.Produce(d);
        }

        {
          auto m = stack.TryPop();

          // Not empty
          TWIST_TEST_ASSERT(m, "Expected message");

          // Report thread progress
          twist::test::body::Progress();

          // Assuming m has value
          auto v = m->Read();
          s.Consume(v);
        }
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(s.Validate(), "Checksum mismatch");
  }
}

RUN_ALL_TESTS()
