#include <wheels/test/framework.hpp>

#include <twist/test/with/wheels/stress.hpp>
#include <twist/test/repeat.hpp>
#include <twist/test/race.hpp>

#include <exe/executors/thread_pool.hpp>
#include <exe/executors/strand.hpp>

#include <exe/futures/make/contract.hpp>
#include <exe/futures/make/submit.hpp>

#include <exe/futures/combine/seq/map.hpp>
#include <exe/futures/combine/seq/flat_map.hpp>
#include <exe/futures/combine/seq/and_then.hpp>
#include <exe/futures/combine/seq/or_else.hpp>
#include <exe/futures/combine/seq/via.hpp>

#include <exe/futures/combine/par/all.hpp>
#include <exe/futures/combine/par/first.hpp>

#include <exe/futures/terminate/get.hpp>
#include <exe/futures/terminate/detach.hpp>

#include <exe/result/make/ok.hpp>

#include <twist/ed/stdlike/thread.hpp>

#include <fmt/core.h>

#include <atomic>
#include <chrono>

using namespace exe;
using namespace std::chrono_literals;

//////////////////////////////////////////////////////////////////////

void StressTestContract() {
  twist::test::Repeat repeat;

  while (repeat.Test()) {
    auto [f, p] = futures::Contract<int>();

    int iter = repeat.Iter();

    twist::ed::stdlike::thread producer([p = std::move(p), iter]() mutable {
      std::move(p).SetValue(iter);
    });

    twist::ed::stdlike::thread consumer([f = std::move(f), iter]() mutable {
      auto r = std::move(f) | futures::Get();
      ASSERT_TRUE(r);
      ASSERT_EQ(*r, iter);
    });

    producer.join();
    consumer.join();
  }

  fmt::println("Iterations: {}", repeat.Iter());
}

//////////////////////////////////////////////////////////////////////

void StressTestPipeline() {
  executors::ThreadPool pool{4};
  executors::Strand strand{pool};

  pool.Start();

  twist::test::Repeat repeat;

  while (repeat.Test()) {
    size_t pipelines = 1 + repeat.Iter() % 3;

    std::atomic<size_t> counter1{0};
    size_t counter2 = 0;
    std::atomic<size_t> counter3{0};

    for (size_t j = 0; j < pipelines; ++j) {
      futures::Submit(pool,
                      [&]() -> Status {
                        ++counter1;
                        return result::Ok();
                      })
          | futures::Via(strand)
          | futures::Map([&](Unit) -> Unit {
              ++counter2;
              return {};
            })
          | futures::Via(pool)
          | futures::Map([&](Unit) -> Unit {
              ++counter3;
              return {};
            }) | futures::Detach();
    }

    pool.WaitIdle();

    ASSERT_EQ(counter1.load(), pipelines);
    ASSERT_EQ(counter2, pipelines);
    ASSERT_EQ(counter3.load(), pipelines);
  }

  fmt::println("Iterations: {}", repeat.Iter());

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

void StressTestFirstOf() {
  executors::ThreadPool pool{4};
  pool.Start();

  twist::test::Repeat repeat;

  while (repeat.Test()) {
    auto f = futures::Submit(pool, [] {
      return result::Ok(1);
    });

    auto g = futures::Submit(pool, [] {
      return result::Ok(2);
    });

    auto first = futures::First(std::move(f), std::move(g));

    auto r = std::move(first) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_TRUE((*r == 1) || (*r == 2));

    pool.WaitIdle();
  }

  fmt::println("Iterations: {}", repeat.Iter());

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

void StressTestAll() {
  executors::ThreadPool pool{4};
  pool.Start();

  twist::test::Repeat repeat;

  while (repeat.Test()) {
    auto f = futures::Submit(pool, [] {
      return result::Ok(1);
    });

    auto g = futures::Submit(pool, [] {
      return result::Ok(2);
    });

    auto both = futures::Both(std::move(f), std::move(g));

    auto r = std::move(both) | futures::Get();

    auto [x, y] = *r;

    ASSERT_EQ(x, 1);
    ASSERT_EQ(y, 2);
  }

  fmt::println("Iterations: {}", repeat.Iter());

  pool.Stop();
}

//////////////////////////////////////////////////////////////////////

TEST_SUITE(Futures) {
  TWIST_TEST(StressContract, 5s) {
    StressTestContract();
  }

  TWIST_TEST(StressPipeline, 5s) {
    StressTestPipeline();
  }

  TWIST_TEST(StressFirst, 5s) {
    StressTestFirstOf();
  }

  TWIST_TEST(StressBoth, 5s) {
    StressTestAll();
  }
}

RUN_ALL_TESTS()
