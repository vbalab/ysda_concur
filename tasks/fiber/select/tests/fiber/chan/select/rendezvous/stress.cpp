#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/select.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>
#include <course/test/time_budget.hpp>

#include <twist/ed/std/atomic.hpp>
#include <twist/ed/std/random.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/either.hpp>
#include <twist/test/body/message.hpp>


#include <fmt/core.h>

#include <random>
#include <utility>

using namespace exe;  // NOLINT

TEST_SUITE(StressRendezvousChannelsSelect) {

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

  TWIST_STRESS_TEST(SelectRecvVsSelectSendMulti, 10s) {
    const size_t kNumProducers = 4;
    const size_t kNumConsumers = 4;

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    Countdown producers{kNumProducers};

    thread::WaitGroup wg;
    wg.Add(kNumProducers + kNumConsumers);

    for (size_t i = 0; i < kNumProducers; ++i) {
      fiber::Go(mt, [&, xs, ys] mutable {
        ValueGenerator values;

        course::test::TimeBudget budget;

        while (budget) {
          auto v = values.Next();
          auto m = TwistMessage::New(v);

          size_t either = twist::test::body::Either(5);

          switch (either) {
            case 0:
              xs.Send(std::move(m));
              break;
            case 1:
              ys.Send(std::move(m));
              break;
            case 2:
            case 3:
              std::swap(xs, ys);
            default:
              fiber::Select(xs.SendClause(m),
                            ys.SendClause(m));
          }

          checksum.Produce(v);
        }

        if (producers.Down()) {
          for (size_t j = 0; j < kNumConsumers; ++j) {
            xs.Send(TwistMessage::New(kPoisonPill));
            ys.Send(TwistMessage::New(kPoisonPill));
          }
        }

        wg.Done();
      });
    }

    for (size_t j = 0; j < kNumConsumers; ++j) {
      fiber::Go(mt, [&, xs, ys] mutable {
        while (xs || ys) {
          if (twist::test::body::Either()) {
            std::swap(xs, ys);
          }

          auto s = fiber::Select(xs.ReceiveClause(), ys.ReceiveClause());

          auto get = [](auto& s) -> TwistMessage {
            if (s.index() == 0) {
              return std::get<0>(std::move(s));
            } else {
              return std::get<1>(std::move(s));
            }
          };

          auto m = get(s);

          Value v = m.Read();

          if (v != kPoisonPill) {
            checksum.Consume(v);
          } else {
            if (s.index() == 0) {
              xs.Release();
            } else {
              ys.Release();
            }
          }
        }

        wg.Done();
      });
    }

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }

  TWIST_STRESS_TEST(SelectRecvSendVsSelectRecvSend, 10s) {
    const size_t kNumPairs = 3;

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    Countdown countdown{kNumPairs * 2};
    twist::ed::std::atomic_bool shutdown{false};

    auto participant = [&](auto xs, auto ys) {
      ValueGenerator values;

      course::test::TimeBudget budget;

      while (true) {
        auto vy = values.Next();
        auto my = TwistMessage::New(vy);

        if (!budget) {
          if (!shutdown.exchange(true)) {
            countdown.Down();
            ys.Send(TwistMessage::New(kPoisonPill));
            break;
          }
        }

        auto s = fiber::Select(xs.ReceiveClause(),
                               ys.SendClause(my));

        if (s.index() == 0) {
          // ReceiveClause

          auto mx = std::get<0>(std::move(s));
          auto vx = mx.Read();

          if (vx != kPoisonPill) {
            // Value
            checksum.Consume(vx);
          } else {
            // Poison pill
            if (!countdown.Down()) {
              ys.Send(TwistMessage::New(kPoisonPill));
            }
            break;
          }
        } else {
          // SendClause
          checksum.Produce(vy);
        }
      }

      wg.Done();
    };

    wg.Add(2 * kNumPairs);

    for (size_t i = 0; i < kNumPairs; ++i) {
      fiber::Go(mt, [&, xs, ys] mutable {
        participant(xs, ys);
      });

      fiber::Go(mt, [&, xs, ys] mutable {
        participant(ys, xs);
      });
    }

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }

  auto ChooseTwo(size_t alts) -> std::tuple<size_t, size_t> {
    size_t i = twist::test::body::Either(alts);

    size_t j;
    do {
      j = twist::test::body::Either(alts);
    } while (j == i);

    return {i, j};
  };

  TWIST_STRESS_TEST(SelectRecvVsSelectSend3, 10s) {
    static const size_t kNumChannels = 3;

    static const size_t kNumProducers = 3;
    static const size_t kNumConsumers = 3;

    runtime::MultiThread mt{4};
    mt.Start();

    std::array<fiber::RendezvousChannel<TwistMessage>, kNumChannels> chans;

    twist::test::body::CheckSum<Value> checksum;

    Countdown producers{kNumProducers};

    thread::WaitGroup wg;
    wg.Add(kNumProducers + kNumConsumers);

    for (size_t i = 0; i < kNumProducers; ++i) {
      fiber::Go(mt, [&] mutable {
        ValueGenerator values;

        course::test::TimeBudget budget;

        while (budget) {
          auto v = values.Next();
          auto m = TwistMessage::New(v);

          auto [x, y] = ChooseTwo(3);

          fiber::Select(chans[x].SendClause(m), chans[y].SendClause(m));

          checksum.Produce(v);
        }

        if (producers.Down()) {
          for (size_t j = 0; j < kNumChannels; ++j) {
            for (size_t k = 0; k < 2; ++k) {  // # consumers per channel
              chans[j].Send(TwistMessage::New(kPoisonPill));
            }
          }
        }

        wg.Done();
      });
    }

    auto receiver = [&](auto xs, auto ys) {
      while (xs || ys) {
        if (twist::test::body::Either()) {
          std::swap(xs, ys);
        }

        auto s = fiber::Select(xs.ReceiveClause(), ys.ReceiveClause());

        auto get = [](auto& s) -> TwistMessage {
          if (s.index() == 0) {
            return std::get<0>(std::move(s));
          } else {
            return std::get<1>(std::move(s));
          }
        };

        auto m = get(s);

        Value v = m.Read();

        if (v != kPoisonPill) {
          checksum.Consume(v);
        } else {
          if (s.index() == 0) {
            xs.Release();
          } else {
            ys.Release();
          }
        }
      }

      wg.Done();
    };

    // Consumers

    fiber::Go(mt, [&] mutable {
      receiver(chans[0], chans[1]);
    });

    fiber::Go(mt, [&] mutable {
      receiver(chans[0], chans[2]);
    });

    fiber::Go(mt, [&] mutable {
      receiver(chans[1], chans[2]);
    });

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }
}

RUN_ALL_TESTS();
