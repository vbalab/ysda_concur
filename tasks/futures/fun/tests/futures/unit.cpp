#include <exe/executors/thread_pool.hpp>
#include <exe/executors/manual.hpp>

#include <exe/futures/make/contract.hpp>
#include <exe/futures/make/value.hpp>
#include <exe/futures/make/failure.hpp>
#include <exe/futures/make/submit.hpp>
#include <exe/futures/make/just.hpp>

#include <exe/futures/combine/seq/map.hpp>
#include <exe/futures/combine/seq/and_then.hpp>
#include <exe/futures/combine/seq/or_else.hpp>
#include <exe/futures/combine/seq/flatten.hpp>
#include <exe/futures/combine/seq/flat_map.hpp>
#include <exe/futures/combine/seq/via.hpp>

#include <exe/futures/combine/par/first.hpp>
#include <exe/futures/combine/par/all.hpp>

#include <exe/futures/terminate/get.hpp>
#include <exe/futures/terminate/detach.hpp>

#include <exe/result/make/ok.hpp>
#include <exe/result/make/err.hpp>

#include <wheels/test/framework.hpp>
#include <wheels/test/util/cpu_timer.hpp>

#include <thread>
#include <chrono>

using namespace exe;

using namespace std::chrono_literals;

std::error_code TimeoutError() {
  return std::make_error_code(std::errc::timed_out);
}

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) {};
};

struct NonDefaultConstructible {
  NonDefaultConstructible(int) {};
};

TEST_SUITE(Futures) {
  SIMPLE_TEST(ContractValue) {
    auto [f, p] = futures::Contract<std::string>();

    std::move(p).SetValue("Hi");
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r.has_value());
    ASSERT_EQ(*r, "Hi");
  }

  SIMPLE_TEST(ContractError) {
    auto [f, p] = futures::Contract<int>();

    auto timeout = TimeoutError();

    std::move(p).SetError(timeout);
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(!r);
    ASSERT_EQ(r.error(), timeout);
  }

  SIMPLE_TEST(ContractMoveOnly) {
    auto [f, p] = futures::Contract<MoveOnly>();

    std::move(p).SetValue(MoveOnly{});
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r);
  }

  SIMPLE_TEST(ContractNonDefaultConstructible) {
    auto [f, p] = futures::Contract<NonDefaultConstructible>();

    std::move(p).SetValue({128});
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r);
  }

  SIMPLE_TEST(Value) {
    auto r = futures::Value(std::string("Hi")) |
             futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "Hi");
  }

  SIMPLE_TEST(Just) {
    auto r = futures::Just() | futures::Get();
    ASSERT_TRUE(r);
    ASSERT_EQ(*r, Unit{});
  }

  SIMPLE_TEST(Failure) {
    auto timeout = TimeoutError();
    auto r = futures::Failure<int>(timeout) | futures::Get();

    ASSERT_FALSE(r);
    ASSERT_EQ(r.error(), timeout);
  }

  SIMPLE_TEST(SubmitManual) {
    executors::ManualExecutor manual;

    bool done = false;

    auto f = futures::Submit(manual, [&] {
      done = true;
      return result::Ok(7);
    });

    ASSERT_FALSE(done);

    manual.RunNext();

    ASSERT_TRUE(done);

    ASSERT_FALSE(manual.RunNext());

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 7);
  }

  SIMPLE_TEST(SubmitPool) {
    executors::ThreadPool pool{4};
    pool.Start();

    auto f = futures::Submit(pool, [] {
      return result::Ok(11);
    });

    auto r = std::move(f) | futures::Get();

    pool.Stop();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 11);
  }

  SIMPLE_TEST(SubmitPoolError) {
    executors::ThreadPool pool{4};
    pool.Start();

    auto f = futures::Submit(pool, []() -> Result<int> {
      return result::Err(TimeoutError());
    });

    auto r = std::move(f) | futures::Get();

    pool.Stop();

    ASSERT_TRUE(!r);
    ASSERT_EQ(r.error(), TimeoutError());
  }

  SIMPLE_TEST(SubmitPoolWait) {
    executors::ThreadPool pool{4};
    pool.Start();

    auto f = futures::Submit(pool, [] {
      std::this_thread::sleep_for(1s);
      return result::Ok(11);
    });

    wheels::ProcessCPUTimer timer;

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(timer.Spent() < 100ms);

    pool.Stop();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 11);
  }

  SIMPLE_TEST(Detach) {
    executors::ThreadPool pool{4};
    pool.Start();

    bool done = false;

    futures::Submit(pool, [&] {
      std::this_thread::sleep_for(1s);
      done = true;
      return result::Ok();
    }) | futures::Detach();

    pool.WaitIdle();

    ASSERT_TRUE(done);

    pool.Stop();
  }

  SIMPLE_TEST(MapValue) {
    auto f = futures::Value(1) | futures::Map([](int v) {
               return v + 1;
             });

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 2);
  }

  SIMPLE_TEST(MapError) {
    auto f = futures::Failure<int>(TimeoutError()) | futures::Map([](int) {
               FAIL_TEST("Skip this mapper");
               return Unit{};
             });

    auto r = std::move(f) | futures::Get();

    ASSERT_FALSE(r);
    ASSERT_EQ(r.error(), TimeoutError());
  }

  SIMPLE_TEST(AndThen) {
    auto f = futures::Value<std::string>("ok")
             | futures::AndThen([](std::string s) {
                 return result::Ok(s + "!");
               })
             | futures::AndThen([](std::string s) {
                 return result::Ok(s + "!");
               });

    auto r = std::move(f) | futures::Get();
    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "ok!!");
  }

  SIMPLE_TEST(OrElse) {
    auto f = futures::Failure<std::string>(TimeoutError()) | futures::OrElse([](Error e) {
               ASSERT_EQ(e, TimeoutError());
               return result::Ok("fallback");
             });

    auto r = std::move(f) | futures::Get();
    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "fallback");
  }

  SIMPLE_TEST(Pipeline) {
    auto [f, p] = futures::Contract<int>();

    auto g = std::move(f) | futures::Map([](int v) {
               return v + 1;
             }) | futures::Map([](int v) {
               return v + 2;
             }) | futures::OrElse([](Error) {
               FAIL_TEST("Skip this");
               return result::Ok(111);
             }) | futures::AndThen([](int) -> Result<int> {
               return result::Err(TimeoutError());
             }) | futures::AndThen([](int v) {
               FAIL_TEST("Skip this");
               return result::Ok(v + 3);
             }) | futures::Map([](int v) {
               FAIL_TEST("Skip this");
               return v + 4;
             }) | futures::OrElse([](Error) -> Result<int> {
               return 17;
             }) | futures::Map([](int v) {
               return v + 1;
             });

    std::move(p).Set(3);

    auto r = std::move(g) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 18);
  }

  SIMPLE_TEST(Flatten) {
    executors::ManualExecutor manual;

    auto ff = futures::Submit(manual, [&manual]() -> Result<futures::Future<int>> {
      return futures::Submit(manual, [] {
        return result::Ok(7);
      });
    });

    futures::Future<int> f = std::move(ff) | futures::Flatten();

    bool done = false;

    std::move(f) | futures::Map([&done](int v) -> Unit {
      ASSERT_EQ(v, 7);
      done = true;
      return {};
    }) | futures::Detach();

    ASSERT_FALSE(done);

    manual.Drain();

    ASSERT_TRUE(done);
  }

  SIMPLE_TEST(FlatMap) {
    executors::ManualExecutor manual;

    futures::Future<int> f = futures::Submit(manual, [] {
                               return result::Ok(23);
                             })
                             | futures::FlatMap([&](int v) {
                                 return futures::Submit(manual, [v] {
                                   return result::Ok(v + 5);
                                 });
                               })
                             | futures::Map([](int v) {
                                 return v + 1;
                               });

    manual.Drain();

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 29);
  }

  SIMPLE_TEST(Via1) {
    executors::ManualExecutor manual1;
    executors::ManualExecutor manual2;

    size_t steps = 0;

    futures::Just()
        | futures::Via(manual1)
        | futures::Map([&](Unit) {
            ++steps;
            return Unit{};
          })
        | futures::AndThen([&](Unit) -> Status {
            ++steps;
            return result::Ok();
          })
        | futures::Via(manual2)
        | futures::Map([&](Unit) {
            ++steps;
            return Unit{};
          })
        | futures::OrElse([&](Error) -> Status {
            FAIL_TEST("Skip this");
            return result::Ok();
          })
        | futures::Map([&](Unit) {
            ++steps;
            return Unit{};
          })
        | futures::Via(manual1)
        | futures::Map([&](Unit) {
            ++steps;
            return Unit{};
          })
        | futures::Detach();

    ASSERT_EQ(manual1.Drain(), 2);
    ASSERT_EQ(steps, 2);
    ASSERT_GE(manual2.Drain(), 2);
    ASSERT_EQ(steps, 4);
    ASSERT_GE(manual1.Drain(), 1);
    ASSERT_EQ(steps, 5);
  }

  SIMPLE_TEST(Via2) {
    executors::ManualExecutor manual1;
    executors::ManualExecutor manual2;

    auto [f, p] = futures::Contract<int>();

    int step = 0;

    auto f2 = std::move(f)
              | futures::Via(manual1)
              | futures::Map([&](int v) {
                  step = 1;
                  return v + 1;
                })
              | futures::Map([&](int v) {
                  step = 2;
                  return v + 2;
                })
              | futures::Via(manual2)
              | futures::Map([&](int v) {
                  step = 3;
                  return v + 3;
                });

    std::move(p).SetValue(0);

    ASSERT_EQ(manual1.Drain(), 2);
    ASSERT_EQ(step, 2);
    ASSERT_EQ(manual2.Drain(), 1);
    ASSERT_EQ(step, 3);

    auto f3 = std::move(f2)
              | futures::Map([&](int v) {
                  step = 4;
                  return v + 4;
                })
              | futures::Via(manual1)
              | futures::Map([&](int v) {
                  step = 5;
                  return v + 5;
                });

    ASSERT_EQ(manual2.Drain(), 1);
    ASSERT_EQ(step, 4);

    ASSERT_EQ(manual1.Drain(), 1);
    ASSERT_EQ(step, 5);

    auto r = std::move(f3) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 1 + 2 + 3 + 4 + 5);
  }

  SIMPLE_TEST(FirstOk1) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto first = futures::First(std::move(f1), std::move(f2));

    std::move(p1).SetError(TimeoutError());
    std::move(p2).SetValue(29);

    auto r = std::move(first) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 29);
  }

  SIMPLE_TEST(FirstOk2) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto first = futures::First(std::move(f1), std::move(f2));

    std::move(p2).SetError(TimeoutError());
    std::move(p1).SetValue(31);

    auto r = std::move(first) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 31);
  }

  SIMPLE_TEST(FirstFailure) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto first = futures::First(std::move(f1), std::move(f2));

    std::move(p2).SetError(TimeoutError());
    std::move(p1).SetError(TimeoutError());

    auto r = std::move(first) | futures::Get();

    ASSERT_FALSE(r);
    ASSERT_EQ(r.error(), TimeoutError());
  }

  SIMPLE_TEST(FirstMap) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto first = futures::First(std::move(f1), std::move(f2));

    auto map = std::move(first)
               | futures::Map([](int v) {
                   return v + 3;
                 });

    std::move(p2).SetError(TimeoutError());
    std::move(p1).SetValue(12);

    auto r = std::move(map) | futures::Get();

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 15);
  }

  SIMPLE_TEST(BothOk) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto both = futures::Both(std::move(f1), std::move(f2));

    std::move(p2).SetValue(1);
    std::move(p1).SetValue(2);

    auto r = std::move(both) | futures::Get();

    ASSERT_TRUE(r);

    auto [x, y] = r.value();

    ASSERT_EQ(x, 2);
    ASSERT_EQ(y, 1);
  }

  SIMPLE_TEST(BothFailure1) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto both = futures::Both(std::move(f1), std::move(f2));

    std::move(p1).SetError(TimeoutError());

    auto r = std::move(both) | futures::Get();

    ASSERT_FALSE(r);
    ASSERT_EQ(r.error(), TimeoutError());

    std::move(p2).SetValue(7);
  }

  SIMPLE_TEST(BothFailure2) {
    auto [f1, p1] = futures::Contract<int>();
    auto [f2, p2] = futures::Contract<int>();

    auto both = futures::Both(std::move(f1), std::move(f2));

    std::move(p2).SetError(TimeoutError());

    auto r = std::move(both) | futures::Get();

    ASSERT_FALSE(r);
    ASSERT_EQ(r.error(), TimeoutError());

    std::move(p1).SetValue(4);
  }

  SIMPLE_TEST(DoNotWait1) {
    executors::ThreadPool pool{4};
    pool.Start();

    bool submit = false;

    auto f = futures::Submit(pool,
                             [&] {
                               std::this_thread::sleep_for(1s);
                               submit = true;
                               return result::Ok(11);
                             })
             | futures::Map([](int v) {
                 return v + 1;
               });

    ASSERT_FALSE(submit);

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(submit);

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 12);

    pool.Stop();
  }

  SIMPLE_TEST(DoNotWait2) {
    executors::ThreadPool pool{4};
    pool.Start();

    bool submit = false;

    auto f = futures::Submit(pool,
                             [&] {
                               std::this_thread::sleep_for(1s);
                               submit = true;
                               return result::Ok(31);
                             })
             | futures::FlatMap([&](int v) {
                 return futures::Submit(pool, [v] {
                   return result::Ok(v + 1);
                 });
               });

    ASSERT_FALSE(submit);

    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(submit);

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, 32);

    pool.Stop();
  }
}

RUN_ALL_TESTS()
