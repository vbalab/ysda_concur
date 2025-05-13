#include <exe/runtime/multi_thread.hpp>

#include <exe/fiber/sched/go.hpp>
#include <exe/fiber/chan/rendezvous.hpp>
#include <exe/fiber/chan/select.hpp>

#include <exe/thread/wait_group.hpp>

#include <course/test/twist.hpp>

#include <twist/ed/std/atomic.hpp>
#include <twist/ed/std/random.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/checksum.hpp>
#include <twist/test/body/choose.hpp>
#include <twist/test/body/either.hpp>
#include <twist/test/body/message.hpp>

#include <fmt/core.h>

#include <array>
#include <random>
#include <utility>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

TEST_SUITE(RandomizeRendezvousChannelsSelect) {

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

  TWIST_RANDOMIZE(SelectRecvVsSend, 10s) {
    const size_t num_messages = twist::test::body::Choose(1, 6);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    wg.Add(2);

    fiber::Go(mt, [&, xs, ys, num_messages] mutable {
      ValueGenerator values;

      for (size_t i = 0; i < num_messages; ++i) {
        auto v = values.Next();
        auto m = TwistMessage::New(v);

        if (twist::test::body::Either()) {
          xs.Send(std::move(m));
        } else {
          ys.Send(std::move(m));
        }

        checksum.Produce(v);
      }

      xs.Send(TwistMessage::New(kPoisonPill));
      ys.Send(TwistMessage::New(kPoisonPill));

      wg.Done();
    });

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

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }

  TWIST_RANDOMIZE(RecvVsSelectSend, 10s) {
    const size_t num_messages = twist::test::body::Choose(1, 6);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    wg.Add(3);

    // Producer

    fiber::Go(mt, [&, xs, ys, num_messages] mutable {
      ValueGenerator values;

      for (size_t i = 0; i < num_messages; ++i) {
        auto v = values.Next();
        auto m = TwistMessage::New(v);

        if (twist::test::body::Either()) {
          std::swap(xs, ys);
        }

        fiber::Select(xs.SendClause(m), ys.SendClause(m));

        checksum.Produce(v);
      }

      xs.Send(TwistMessage::New(kPoisonPill));
      ys.Send(TwistMessage::New(kPoisonPill));

      wg.Done();
    });

    // Consumers

    // xs
    fiber::Go(mt, [&] {
      while (true) {
        auto message = xs.Receive();
        Value v = message.Read();

        if (v != kPoisonPill) {
          checksum.Consume(v);
        } else {
          break;
        }
      }

      wg.Done();
    });

    // ys
    fiber::Go(mt, [&] {
      while (true) {
        auto message = ys.Receive();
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

  TWIST_RANDOMIZE(SelectRecvVsSelectSend, 10s) {
    const size_t num_messages = twist::test::body::Choose(1, 6);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    wg.Add(2);

    fiber::Go(mt, [&, xs, ys, num_messages] mutable {
      ValueGenerator values;

      for (size_t i = 0; i < num_messages; ++i) {
        auto v = values.Next();
        auto m = TwistMessage::New(v);

        if (twist::test::body::Either()) {
          std::swap(xs, ys);
        }

        fiber::Select(xs.SendClause(m), ys.SendClause(m));

        checksum.Produce(v);
      }

      xs.Send(TwistMessage::New(kPoisonPill));
      ys.Send(TwistMessage::New(kPoisonPill));

      wg.Done();
    });

    fiber::Go(mt, [&, xs, ys] mutable {
      while (xs || ys) {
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

    wg.Wait();

    TWIST_TEST_ASSERT(checksum.Validate(), "Checksum mismatch");

    mt.Stop();
  }

  ///

  class MessageBudget {
   public:
    explicit MessageBudget(size_t count)
        : left_{static_cast<int64_t>(count)} {
    }

    bool TryWithdraw() {
      int64_t v = left_.fetch_sub(1, std::memory_order::relaxed);
      return v > 0;
    }

   private:
    twist::ed::std::atomic_int64_t left_;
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

  TWIST_RANDOMIZE(SelectRecvVsSelectSendMulti, 10s) {
    const size_t num_messages = twist::test::body::Choose(1, 8);

    const size_t num_producers = twist::test::body::Choose(1, 5);
    const size_t num_consumers = twist::test::body::Choose(1, 5);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    MessageBudget budget{num_messages};
    Countdown producers{num_producers};

    thread::WaitGroup wg;
    wg.Add(num_producers + num_consumers);

    for (size_t i = 0; i < num_producers; ++i) {
      fiber::Go(mt, [&, xs, ys] mutable {
        ValueGenerator values;

        while (budget.TryWithdraw()) {
          auto v = values.Next();
          auto m = TwistMessage::New(v);

          if (twist::test::body::Either()) {
            std::swap(xs, ys);
          }

          fiber::Select(xs.SendClause(m), ys.SendClause(m));

          checksum.Produce(v);
        }

        if (producers.Down()) {
          for (size_t j = 0; j < num_consumers; ++j) {
            xs.Send(TwistMessage::New(kPoisonPill));
            ys.Send(TwistMessage::New(kPoisonPill));
          }
        }

        wg.Done();
      });
    }

    for (size_t k = 0; k < num_consumers; ++k) {
      fiber::Go(mt, [&, xs, ys] mutable {
        while (xs || ys) {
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

  TWIST_RANDOMIZE(SelectRecvSendVsSelectRecvSend, 10s) {
    const size_t num_pairs = twist::test::body::Choose(1, 5);
    const size_t num_rounds = twist::test::body::Choose(1, 5);

    runtime::MultiThread mt{4};
    mt.Start();

    fiber::RendezvousChannel<TwistMessage> xs;
    fiber::RendezvousChannel<TwistMessage> ys;

    twist::test::body::CheckSum<Value> checksum;

    thread::WaitGroup wg;

    auto participant = [&](auto xs, auto ys) {
      ValueGenerator values;

      for (size_t r = 0; r < num_rounds; ++r) {
        auto vy = values.Next();
        auto my = TwistMessage::New(vy);

        auto s = fiber::Select(xs.ReceiveClause(),
                               ys.SendClause(my));

        if (s.index() == 0) {
          // ReceiveClause
          auto mx = std::get<0>(std::move(s));
          auto vx = mx.Read();
          checksum.Consume(vx);
        } else {
          // SendClause
          checksum.Produce(vy);
        }
      }

      wg.Done();
    };

    wg.Add(2 * num_pairs);

    for (size_t i = 0; i < num_pairs; ++i) {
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

  TWIST_RANDOMIZE(SelectRecvVsSelectSend3, 10s) {
    const size_t num_messages = twist::test::body::Choose(1, 8);

    static const size_t kNumChannels = 3;

    static const size_t kNumProducers = 3;
    static const size_t kNumConsumers = 3;

    runtime::MultiThread mt{4};
    mt.Start();

    std::array<fiber::RendezvousChannel<TwistMessage>, kNumChannels> chans;

    twist::test::body::CheckSum<Value> checksum;

    MessageBudget budget{num_messages};
    Countdown producers{kNumProducers};

    thread::WaitGroup wg;
    wg.Add(kNumProducers + kNumConsumers);

    for (size_t i = 0; i < kNumProducers; ++i) {
      fiber::Go(mt, [&] mutable {
        ValueGenerator values;

        while (budget.TryWithdraw()) {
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
