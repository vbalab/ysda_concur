#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/sandbox.hpp>

#include <exe/future/make/contract.hpp>
#include <exe/future/make/value.hpp>
#include <exe/future/make/spawn.hpp>
#include <exe/future/make/run.hpp>
#include <exe/future/make/return.hpp>
#include <exe/future/make/just.hpp>

#include <exe/future/make/result/ok.hpp>
#include <exe/future/make/result/err.hpp>

#include <exe/future/combine/seq/map.hpp>
#include <exe/future/combine/seq/flatten.hpp>
#include <exe/future/combine/seq/flat_map.hpp>
#include <exe/future/combine/seq/via.hpp>
#include <exe/future/combine/seq/after.hpp>
#include <exe/future/combine/seq/box.hpp>
#include <exe/future/combine/seq/start.hpp>
#include <exe/future/combine/seq/sequence.hpp>

#include <exe/future/combine/seq/result/map_ok.hpp>
#include <exe/future/combine/seq/result/and_then.hpp>
#include <exe/future/combine/seq/result/or_else.hpp>

#include <exe/future/combine/concur/first.hpp>
#include <exe/future/combine/concur/all.hpp>

#include <exe/future/run/get.hpp>
#include <exe/future/run/sandbox.hpp>

#include <exe/result/make/ok.hpp>
#include <exe/result/make/err.hpp>

// Testing

#include <course/test/cpu.hpp>

#include <wheels/test/framework.hpp>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <tuple>

using namespace exe;  // NOLINT

TEST_SUITE(LazyFutures) {
  struct MoveOnly {
    MoveOnly() = default;

    // Movable
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;

    // Non-copyable
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;
  };

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {};
  };

  SIMPLE_TEST(Value) {
    auto f = future::Value(std::string("Hello"));
    auto s = future::Get(std::move(f));

    ASSERT_EQ(s, "Hello");
  }

  SIMPLE_TEST(ValueMoveOnly) {
    auto f = future::Value(MoveOnly{});
    [[maybe_unused]] auto v = future::Get(std::move(f));
  }

  SIMPLE_TEST(ValueNonDefaultConstructible) {
    auto f = future::Value(NonDefaultConstructible{1});
    [[maybe_unused]] auto v = future::Get(std::move(f));
  }

  SIMPLE_TEST(Return) {
    auto f = future::Return(16);
    auto v = future::Get(std::move(f));

    ASSERT_EQ(v, 16);
  }

  SIMPLE_TEST(Just) {
    auto f = future::Just();
    [[maybe_unused]] Unit u = future::Get(std::move(f));
  }

  SIMPLE_TEST(Spawn) {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto f = future::Spawn(mt, [&] {
        ASSERT_TRUE(mt.Here());
        return 42;
      });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 42);
    }

    mt.Stop();
  }

  SIMPLE_TEST(Run) {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto f = future::Run(mt, [&] {
        ASSERT_TRUE(mt.Here());
        return 42;
      });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 42);
    }

    mt.Stop();
  }

  SIMPLE_TEST(JustMap1) {
    auto f = future::Just()
             | future::Map([](Unit) {
                 return 3;
               });

    auto v = future::Get(std::move(f));

    ASSERT_EQ(v, 3);
  }

  SIMPLE_TEST(JustMap2) {
    auto f = future::Just()
             | future::Map([](Unit) {
                 return 1;
               })
             | future::Map([](int v) {
                 return v + 2;
               });

    auto v = future::Get(std::move(f));

    ASSERT_EQ(v, 3);
  }

  SIMPLE_TEST(JustViaMap1) {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto f = future::Just()
               | future::Via(mt)
               | future::Map([&](Unit) {
                   ASSERT_TRUE(mt.Here());
                   return 7;
                 });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 7);
    }

    mt.Stop();
  }

  SIMPLE_TEST(JustViaMap2) {
    runtime::MultiThread mt{4};
    mt.Start();

    {
      auto f = future::Just()
               | future::Via(mt)
               | future::Map([&](Unit) {
                   ASSERT_TRUE(mt.Here());
                   return 7;
                 })
               | future::Map([&](int v) {
                   ASSERT_TRUE(mt.Here());
                   return v + 4;
                 });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 11);
    }

    mt.Stop();
  }

  SIMPLE_TEST(After) {
    runtime::MultiThread mt{4};
    mt.WithTimers().Start();

    {
      auto f = future::Just()
               | future::Via(mt)
               | future::After(1s)
               | future::Map([](Unit) { return 43; });

      auto v = future::Get(std::move(f));

      ASSERT_EQ(v, 43);
    }

    mt.Stop();
  }

  SIMPLE_TEST(Sandbox1) {
    auto f = future::Just();

    [[maybe_unused]] Unit u = future::Sandbox(std::move(f));
  }

  SIMPLE_TEST(Sandbox2) {
    auto f = future::Value(42);

    int v = future::Sandbox(std::move(f));
    ASSERT_EQ(v, 42);
  }

  SIMPLE_TEST(Sandbox3) {
    auto f = future::Just()
             | future::Map([](Unit) { return 1; })
             | future::Map([](int v) { return v + 2; });

    int v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 3);
  }

  SIMPLE_TEST(Sandbox4) {
    auto f = future::Just()
             | future::Map([](Unit) { return 1; })
             | future::After(1s)
             | future::Map([](int v) { return v + 3; });

    int v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 4);
  }

  SIMPLE_TEST(Flatten1) {
    auto f = future::Just()
             | future::Map([](Unit) {
                 return future::Value(5);
               })
             | future::Flatten();

    int v = future::Get(std::move(f));

    ASSERT_EQ(v, 5);
  }

  SIMPLE_TEST(Flatten2) {
    auto f = future::Just()
             | future::Map([](Unit) {
                 return future::Just()
                        | future::After(1s)
                        | future::Map([](Unit) { return 7; });
               })
             | future::Flatten();

    int v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 7);
  }

  SIMPLE_TEST(FlatMap1) {
    auto f = future::Just()
             | future::FlatMap([](Unit) {
                 return future::Value(4);
               });

    int v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 4);
  }

  SIMPLE_TEST(FlatMap2) {
    auto f = future::Just()
             | future::FlatMap([](Unit) {
                 return future::Just()
                        | future::After(5s)
                        | future::Map([](Unit) { return 8; });
               });

    int v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 8);
  }

  SIMPLE_TEST(Sequence1) {
    auto f = future::Sequence(
                future::Just() | future::After(1s),
                future::Return(42));

    auto v = future::Sandbox(std::move(f));

    ASSERT_EQ(v, 42);
  }

  SIMPLE_TEST(Sequence2) {
    bool first = false;

    auto f = future::Sequence(
        future::Just() | future::Map([&](Unit) { first = true; return unit; }),
        future::Return(42));

    auto v = future::Sandbox(std::move(f));

    ASSERT_TRUE(first);  // Side effect
    ASSERT_EQ(v, 42);
  }

  SIMPLE_TEST(MoveOnly2) {
    auto f = future::Value(MoveOnly{})
             | future::Map([](MoveOnly v) {
                 return v;
               })
             | future::FlatMap([](MoveOnly v) {
                 return future::Value(std::move(v));
               })
             | future::Map([](MoveOnly v) {
                 return v;
               });

    future::Get(std::move(f));
  }

  const auto kTimeoutError =
      std::make_error_code(std::errc::timed_out);

  const auto kIoError =
    std::make_error_code(std::errc::io_error);


  SIMPLE_TEST(MapOk) {
    {
      auto f = future::Ok<int, std::error_code>(1)
               | future::MapOk([](int v) {
                   return v + 1;
                 });

      auto r = future::Get(std::move(f));
      ASSERT_TRUE(r);
      ASSERT_EQ(*r, 2);
    }

    {
      auto f = future::Err<int, std::error_code>(kTimeoutError)
               | future::MapOk([](int) {
                   FAIL_TEST("Unreachable");
                   return unit;
                 });

      auto r = future::Get(std::move(f));
      ASSERT_FALSE(r);
    }
  }

  SIMPLE_TEST(AndThen) {
    auto f = future::Ok<std::string, std::error_code>(std::string("ok"))
             | future::AndThen([](std::string s) {
                 return future::Ok<std::string, std::error_code>(s + "a");
               })
             | future::AndThen([](std::string s) {
                 return future::Ok<std::string, std::error_code>(s + "y");
               });

    auto r = future::Get(std::move(f));

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "okay");
  }

  SIMPLE_TEST(AndThen2) {
    auto f = future::Ok<std::string, std::error_code>(std::string("ok"))
             | future::AndThen([](std::string s) {
                 return future::Just()
                        | future::Map([s](Unit) mutable {
                            return result::Ok<std::string, std::error_code>(std::move(s));
                          });
               });

    auto r = future::Get(std::move(f));

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "ok");
  }

  SIMPLE_TEST(OrElse) {
    auto failure = [] {
      return future::Err<std::string, std::error_code>(kIoError);
    };

    auto f = failure()
             | future::OrElse([](std::error_code e) {
                 ASSERT_EQ(e, kIoError);
                 return future::Ok<std::string, std::error_code>(std::string("fallback"));
               });

    auto r = future::Get(std::move(f));

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "fallback");
  }

  SIMPLE_TEST(OrElse2) {
    auto failure = [] {
      return future::Err<std::string, std::error_code>(kIoError);
    };

    auto f = failure()
             | future::OrElse([](std::error_code e) {
                 ASSERT_EQ(e, kIoError);
                 return future::Just()
                        | future::Map([](Unit) {
                            return result::Ok<std::string, std::error_code>(std::string("fallback"));
                          });
               });

    auto r = future::Get(std::move(f));

    ASSERT_TRUE(r);
    ASSERT_EQ(*r, "fallback");
  }

  SIMPLE_TEST(MoveOnly3) {
    auto f = future::Ok<MoveOnly, int>({})
             | future::MapOk([](MoveOnly) {
                 return MoveOnly{};
               })
             | future::AndThen([](MoveOnly) {
                 return future::Err<MoveOnly, int>({});
               })
             | future::OrElse([](int) {
                 return future::Ok<MoveOnly, int>({});
               });

    future::Get(std::move(f));
  }

  SIMPLE_TEST(MoveOnly4) {
    auto f = future::Value<MoveOnly>({})
             | future::Map([m = MoveOnly{}](MoveOnly) mutable {
                 return std::move(m);
               })
             | future::FlatMap([m = MoveOnly{}](MoveOnly) mutable {
                 return future::Value(std::move(m));
               })
             | future::Map([](MoveOnly m) {
                 return result::Ok<MoveOnly, std::error_code>(std::move(m));
               })
             | future::MapOk([m = MoveOnly{}](MoveOnly) mutable {
                 return std::move(m);
               })
             | future::AndThen([m = MoveOnly{}](MoveOnly) mutable {
                 [[maybe_unused]] auto u = std::move(m);
                 return future::Err<MoveOnly, std::error_code>(kTimeoutError);
               })
             | future::OrElse([m = MoveOnly{}](std::error_code) mutable {
                 return future::Ok<MoveOnly, std::error_code>(std::move(m));
               });

    future::Get(std::move(f));
  }

  SIMPLE_TEST(First1) {
    auto fast = future::Just()
                | future::Map([](Unit) { return 1; });

    auto slow = future::Just()
                | future::After(3s)
                | future::Map([](Unit) { return 2; });

    auto first = future::First(std::move(fast), std::move(slow));

    auto v = future::Sandbox(std::move(first));

    ASSERT_EQ(v, 1);
  }

  SIMPLE_TEST(FirstMoveOnly) {
    auto fast = future::Just()
                | future::Map([](Unit) { return MoveOnly{}; });

    auto slow = future::Just()
                | future::After(3s)
                | future::Map([](Unit) { return MoveOnly{}; });

    auto first = future::First(std::move(fast), std::move(slow));

    [[maybe_unused]] auto v = future::Sandbox(std::move(first));
  }

  SIMPLE_TEST(First2) {
    auto slow = future::Just()
                | future::After(3s)
                | future::Map([](Unit) { return 1; });

    auto fast = future::Just()
                | future::Map([](Unit) { return 2; });

    auto first = future::First(std::move(slow), std::move(fast));

    auto v = future::Sandbox(std::move(first));

    ASSERT_EQ(v, 2);
  }

  SIMPLE_TEST(Both) {
    auto fast = future::Just()
                | future::Map([](Unit) { return 1; });

    auto slow = future::Just()
                | future::After(3s)
                | future::Map([](Unit) { return 2; });

    auto both = future::Both(std::move(fast), std::move(slow));

    auto [x, y] = future::Sandbox(std::move(both));

    ASSERT_EQ(x, 1);
    ASSERT_EQ(y, 2);
  }

  SIMPLE_TEST(BothMoveOnly) {
    auto fast = future::Just()
                | future::Map([](Unit) { return MoveOnly{}; });

    auto slow = future::Just()
                | future::After(3s)
                | future::Map([](Unit) { return MoveOnly{}; });

    auto both = future::Both(std::move(fast), std::move(slow));

    [[maybe_unused]] auto [x, y] = future::Sandbox(std::move(both));
  }

  SIMPLE_TEST(Box) {
    future::BoxedFuture<int> f = future::Value(11) | future::Box();
    int v = future::Sandbox(std::move(f));
    ASSERT_EQ(v, 11);
  }

  SIMPLE_TEST(Box2) {
    future::BoxedFuture<int> f = future::Just()
                                 | future::After(1s)
                                 | future::Map([](Unit) { return 4; })
                                 | future::Box();

    int v = future::Sandbox(std::move(f));
    ASSERT_EQ(v, 4);
  }

  SIMPLE_TEST(Box3) {
    // Auto-boxing
    future::BoxedFuture<int> f = future::Value(42) | future::Map([](int v) { return v + 7; });

    int v = future::Sandbox(std::move(f));
    ASSERT_EQ(v, 49);
  }

  SIMPLE_TEST(Start) {
    runtime::MultiThread mt{4};
    mt.Start();

    std::atomic<bool> map1{false};

    auto f = future::Just()
             | future::Map([&](Unit) {
                 map1 = true;
                 return unit;
               })
             | future::Start(mt);

    while (!map1.load()) {
      //
    }

    std::atomic<bool> map2{false};

    auto g = std::move(f)
             | future::Map([&](Unit) {
                 map2 = true;
                 return unit;
               });

    std::this_thread::sleep_for(1s);

    ASSERT_FALSE(map2.load());

    future::Get(std::move(g));

    mt.Stop();
  }

  SIMPLE_TEST(Contract) {
    auto [f, p] = future::Contract<int>();

    std::move(p).Set(4);
    int v = future::Get(std::move(f));

    ASSERT_EQ(v, 4);
  }

  SIMPLE_TEST(ContractMoveOnlyValue) {
    auto [f, p] = future::Contract<MoveOnly>();

    std::move(p).Set(MoveOnly{});
    [[maybe_unused]] auto v = future::Get(std::move(f));
  }

  SIMPLE_TEST(ContractNonDefaultConstructibleValue) {
    auto [f, p] = future::Contract<NonDefaultConstructible>();

    std::move(p).Set({128});
    future::Get(std::move(f));
  }
}

RUN_ALL_TESTS()
