#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/sync/wait_group.hpp>
#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>

#include <twist/ed/std/atomic.hpp>
#include <twist/ed/std/random.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/message.hpp>
#include <twist/test/body/checksum.hpp>

#include <random>

using namespace exe;  // NOLINT

TEST_SUITE(StressBufferedChannel) {

  using Value = int64_t;

  static constexpr Value kPoisonPill = -1;

  using TwistMessage = twist::test::body::Message<Value>;

  class ValueGenerator {
   public:
    ValueGenerator(size_t seed)
        : twister_(seed) {
    }

    ValueGenerator()
        : ValueGenerator(RandomSeed()) {
    }

    Value Next() {
      Value next;

      do {
        next = next_(twister_);
      } while (next == kPoisonPill);

      return next;
    }

   private:
    static uint64_t RandomSeed() {
      return twist::ed::std::random_device()();
    }

   private:
    std::mt19937_64 twister_;
    std::uniform_int_distribution<Value> next_;
  };

  ///

  TWIST_STRESS_TEST(SingleProducerSingleConsumer, 10s) {
    static constexpr size_t kBufferSize = 4;

    runtime::MultiThread mt{4};
    mt.Start();

    thread::WaitGroup test;
    test.Add(1);

    fiber::Go(mt, [&] {
      fiber::BufferedChannel<TwistMessage> messages{kBufferSize};

      twist::test::body::CheckSum<Value> checksum;

      fiber::WaitGroup wg;
      wg.Add(2);

      fiber::Go([&, messages] mutable {
        course::test::TimeBudget budget;
        ValueGenerator values;

        while (budget) {
          auto v = values.Next();
          messages.Send(TwistMessage::New(v));
          checksum.Produce(v);
        }

        messages.Send(TwistMessage::New(kPoisonPill));

        wg.Done();
      });

      fiber::Go([&, messages] mutable {
        while (true) {
          auto message = messages.Receive();
          Value v = message.Read();

          if (v != kPoisonPill) {
            checksum.Consume(v);
          } else {
            break;
          }
        }

        wg.Done();
      });

      wg.Wait();

      TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

      test.Done();
    });

    test.Wait();

    mt.Stop();
  }

  ///

  class Countdown {
   public:
    explicit Countdown(size_t from)
      : count_(from) {
    }

    // true = Done
    bool Down() {
      size_t v = count_.fetch_sub(1, std::memory_order::relaxed);
      return v == 1;  // Last one
    }

   private:
    twist::ed::std::atomic_size_t count_;
  };

  ///

  TWIST_STRESS_TEST(MultipleProducersMultipleConsumers, 10s) {
    static constexpr size_t kNumProducers = 7;
    static constexpr size_t kNumConsumers = 7;
    static constexpr size_t kBufferSize = 4;

    runtime::MultiThread mt{4};
    mt.Start();

    thread::WaitGroup test;
    test.Add(1);

    fiber::Go(mt, [&] {
      fiber::BufferedChannel<TwistMessage> messages{kBufferSize};

      Countdown producers{kNumProducers};

      twist::test::body::CheckSum<Value> checksum;

      fiber::WaitGroup pc;
      pc.Add(kNumProducers + kNumConsumers);

      // Producers

      for (size_t i = 0; i < kNumProducers; ++i) {
        fiber::Go([&, i, messages] mutable {
          course::test::TimeBudget budget;
          ValueGenerator values{i};

          while (budget) {
            auto v = values.Next();
            messages.Send(TwistMessage::New(v));
            checksum.Produce(v);
          }

          if (producers.Down()) {
            // Last producer
            for (size_t j = 0; j < kNumConsumers; ++j) {
              messages.Send(TwistMessage::New(kPoisonPill));
            }
          }

          pc.Done();
        });
      }

      // Consumers

      for (size_t j = 0; j < kNumConsumers; ++j) {
        fiber::Go([&, messages] mutable {
          while (true) {
            auto message = messages.Receive();
            Value v = message.Read();

            if (v != kPoisonPill) {
              checksum.Consume(v);
            } else {
              break;
            }
          }

          pc.Done();
        });
      }

      pc.Wait();

      TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

      test.Done();
    });

    test.Wait();

    mt.Stop();
  }
}

RUN_ALL_TESTS();
