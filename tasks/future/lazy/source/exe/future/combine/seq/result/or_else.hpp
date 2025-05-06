#pragma once

#include <exe/future/type/result.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

#include <exe/result/trait/value_of.hpp>
#include <exe/result/trait/error_of.hpp>

namespace exe::future {

namespace pipe {

template <typename F>
struct [[nodiscard]] OrElse {
  F user;

  explicit OrElse(F u)
      : user(std::move(u)) {
  }

  // Non-copyable
  OrElse(const OrElse&) = delete;

  template <SomeTryFuture InputFuture>
  SomeTryFuture auto Pipe(InputFuture) {
    // Stub
    using ResultTE = trait::ValueOf<InputFuture>;
    using T = result::trait::ValueOf<ResultTE>;
    using E = result::trait::ErrorOf<ResultTE>;

    return thunk::Stub<Result<T, E>>{};
  }
};

}  // namespace pipe

/*
 * Asynchronous catch
 *
 * TryFuture<T, E> -> (E -> TryFuture<T, E>) -> TryFuture<T, E>
 *
 */

template <typename F>
auto OrElse(F user) {
  return pipe::OrElse{std::move(user)};
}

}  // namespace exe::future
