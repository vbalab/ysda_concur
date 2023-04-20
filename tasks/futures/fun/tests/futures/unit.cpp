#include <exe/executors/thread_pool.hpp>
#include <exe/executors/manual.hpp>

#include <exe/futures/make/contract.hpp>
#include <exe/futures/make/value.hpp>
#include <exe/futures/make/failure.hpp>
#include <exe/futures/make/submit.hpp>

#include <exe/futures/combine/seq/map.hpp>
#include <exe/futures/combine/seq/and_then.hpp>
#include <exe/futures/combine/seq/or_else.hpp>
#include <exe/futures/combine/seq/via.hpp>
#include <exe/futures/combine/seq/flatten.hpp>

#include <exe/futures/terminate/get.hpp>
#include <exe/futures/terminate/forget.hpp>

#include <exe/result/make/value.hpp>
#include <exe/result/make/failure.hpp>

#include <wheels/test/framework.hpp>

using namespace exe;

std::error_code TimeoutError() {
  return std::make_error_code(std::errc::timed_out);
}

TEST_SUITE(Futures) {
  SIMPLE_TEST(ContractValue) {
    auto [f, p] = futures::Contract<int>();

    std::move(p).SetValue(7);
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(r.has_value());
    ASSERT_EQ(*r, 7);
  }

  SIMPLE_TEST(ContractError) {
    auto [f, p] = futures::Contract<int>();

    auto timeout = TimeoutError();

    std::move(p).SetError(timeout);
    auto r = std::move(f) | futures::Get();

    ASSERT_TRUE(!r.has_value());
    ASSERT_EQ(r.error(), timeout);
  }

  SIMPLE_TEST(Value) {
    auto r = futures::Value(std::string("Hi")) |
             futures::Get();

    ASSERT_TRUE(r.has_value());
    ASSERT_EQ(*r, "Hi");
  }

  SIMPLE_TEST(Failure) {
    auto timeout = TimeoutError();
    auto r = futures::Error<int>(timeout) | futures::Get();

    ASSERT_TRUE(!r.has_value());
    ASSERT_EQ(r.error(), timeout);
  }

  SIMPLE_TEST(Submit) {
    executors::ManualExecutor manual;

    auto f = futures::Submit(manual, []() {
      return result::Value(7);
    });
  }
}
