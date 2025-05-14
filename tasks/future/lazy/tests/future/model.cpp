#include <exe/runtime/run_loop.hpp>

#include <exe/future/make/contract.hpp>
#include <exe/future/make/just.hpp>

#include <exe/future/combine/seq/map.hpp>
#include <exe/future/combine/seq/start.hpp>
#include <exe/future/combine/concur/all.hpp>
#include <exe/future/combine/concur/first.hpp>

#include <exe/future/run/get.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/ed/std/thread.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/message.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace exe;  // NOLINT

TEST_SUITE(ModelLazyFutures) {
  using TestMessage = twist::test::body::Message<int>;

  TWIST_MODEL(Contract, {}) {
    auto [f, p] = future::Contract<TestMessage>();

    twist::ed::std::thread t([&, p = std::move(p)] mutable {
      std::move(p).Set(TestMessage::New(1));
    });

    auto m = future::Get(std::move(f));
    auto v = m.Read();
    TWIST_TEST_ASSERT(v == 1, "Unexpected message");

    t.join();
  }

  TWIST_MODEL(First, {.max_preempts = 8}) {
    auto [f1, p1] = future::Contract<TestMessage>();
    auto [f2, p2] = future::Contract<TestMessage>();

    twist::ed::std::thread t1([p = std::move(p1)] mutable {
      std::move(p).Set(TestMessage::New(1));
    });

    twist::ed::std::thread t2([p = std::move(p2)] mutable {
      std::move(p).Set(TestMessage::New(2));
    });

    auto first = future::First(std::move(f1), std::move(f2));

    auto m = future::Get(std::move(first));
    [[maybe_unused]] auto v = m.Read();

    t1.join();
    t2.join();
  }

  TWIST_MODEL(Both, {}) {
    auto [f1, p1] = future::Contract<TestMessage>();
    auto [f2, p2] = future::Contract<TestMessage>();

    twist::ed::std::thread t1([p = std::move(p1)] mutable {
      std::move(p).Set(TestMessage::New(1));
    });

    twist::ed::std::thread t2([p = std::move(p2)] mutable {
      std::move(p).Set(TestMessage::New(2));
    });

    auto both = future::Both(std::move(f1), std::move(f2));

    auto [m1, m2] = future::Get(std::move(both));
    int v1 = m1.Read();
    TWIST_TEST_ASSERT(v1 == 1, "Broken Both");
    int v2 = m2.Read();
    TWIST_TEST_ASSERT(v2 == 2, "Broken Both");

    t1.join();
    t2.join();
  }

  TWIST_MODEL(Start, {.max_preempts = 4}) {
    runtime::RunLoop loop;

    twist::ed::std::thread t([&] {
      loop.Run();
    });

    auto f = future::Just()
             | future::Map([](Unit) { return TestMessage::New(7); })
             | future::Start(loop);

    auto g = std::move(f)
             | future::Map([](auto m) { return std::move(m); });

    auto m = future::Get(std::move(g));

    int v = m.Read();
    TWIST_TEST_ASSERT(v == 7, "Broken futures");

    // Shutdown
    loop.Stop();
    t.join();
  }
}

RUN_ALL_TESTS()
