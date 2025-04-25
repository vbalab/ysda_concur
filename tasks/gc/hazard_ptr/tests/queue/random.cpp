#include "../../source/lock_free_queue.hpp"

#include <twist/ed/std/thread.hpp>

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/lock_free.hpp>
#include <twist/test/body/message.hpp>
#include <twist/test/body/choose.hpp>
#include <twist/test/body/wg.hpp>

#include <random>

static_assert(twist::build::kIsolatedSim);

TEST_SUITE(RandomizeLockFreeQueue) {

  using Value = uint64_t;

  using TestMessage = twist::test::body::Message<Value>;

  class ValueGenerator {
   public:
    ValueGenerator(size_t seed = 42)
        : twister_(seed) {
    }

    Value Next() {
      return next_(twister_);
    }

   private:
    std::mt19937 twister_;
    std::uniform_int_distribution<Value> next_;
  };

  TWIST_RANDOMIZE(Chan, 10s) {
    const size_t num_pushes = twist::test::body::Choose(1, 10);

    LockFreeQueue<TestMessage> messages;

    twist::test::body::CheckSum<uint64_t> checksum;

    twist::ed::std::thread producer([&, num_pushes] {
      twist::test::body::LockFreeScope lf;

      ValueGenerator values;

      for (size_t i = 0; i < num_pushes; ++i) {
        auto v = values.Next();

        messages.Push(TestMessage::New(v));
        twist::test::body::Progress();
        checksum.Produce(v);
      }
    });

    {
      twist::test::body::LockFreeScope lf;

      size_t left = num_pushes;
      while (left > 0) {
        auto m = messages.TryPop();
        twist::test::body::Progress();

        if (m) {
          auto v = m->Read();
          checksum.Consume(v);  // Checksum
          --left;
        }
      }
    }

    producer.join();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");
  }

  TWIST_RANDOMIZE(PushPop, 30s) {
    const size_t num_threads = twist::test::body::Choose(2, 6);
    const size_t num_pushes = twist::test::body::Choose(1, 10);

    LockFreeQueue<TestMessage> messages;

    twist::test::body::CheckSum<uint64_t> checksum;

    twist::test::body::WaitGroup wg;

    wg.Add(num_threads, [&, num_pushes](size_t index) {
      twist::test::body::LockFreeScope lf;

      ValueGenerator values{index};

      for (size_t i = 0; i < num_pushes; ++i) {
        {
          auto v = values.Next();

          messages.Push(TestMessage::New(v));

          // Report thread progress
          twist::test::body::Progress();

          // Checksum
          checksum.Produce(v);
        }

        {
          auto m = messages.TryPop();

          // Not empty
          TWIST_TEST_ASSERT(m, "Expected message");

          // Report thread progress
          twist::test::body::Progress();

          // Assuming m has value
          auto v = m->Read();
          checksum.Consume(v);
        }
      }

    });

    wg.Join();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");
  }
}

RUN_ALL_TESTS()
