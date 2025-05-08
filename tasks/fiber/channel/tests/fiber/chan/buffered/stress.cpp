#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/chan/buffered.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>

#include <twist/ed/std/atomic.hpp>
#include <twist/ed/std/random.hpp>

#include <twist/test/body/choose.hpp>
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
    const size_t buffer_size = 1 + twist::test::body::Choose(5);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::BufferedChannel<TwistMessage> messages{buffer_size};

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    wg.Add(2);

    fiber::Go(mt, [&, messages] mutable {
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

    fiber::Go(mt, [&, messages] mutable {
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
    const size_t num_producers = 1 + twist::test::body::Choose(5);
    const size_t num_consumers = 1 + twist::test::body::Choose(5);
    const size_t buffer_size = 1 + twist::test::body::Choose(5);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::BufferedChannel<TwistMessage> messages{buffer_size};

    Countdown producers{num_producers};

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;
    wg.Add(num_producers + num_consumers);

    // Producers

    for (size_t i = 0; i < num_producers; ++i) {
      fiber::Go(mt, [&, i, messages] mutable {
        course::test::TimeBudget budget;
        ValueGenerator values{i};

        while (budget) {
          auto v = values.Next();
          messages.Send(TwistMessage::New(v));
          checksum.Produce(v);
        }

        if (producers.Down()) {
          // Last producer
          for (size_t j = 0; j < num_consumers; ++j) {
            messages.Send(TwistMessage::New(kPoisonPill));
          }
        }

        wg.Done();
      });
    }

    // Consumers

    for (size_t j = 0; j < num_consumers; ++j) {
      fiber::Go(mt, [&, messages] mutable {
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
    }

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }
}

RUN_ALL_TESTS();
