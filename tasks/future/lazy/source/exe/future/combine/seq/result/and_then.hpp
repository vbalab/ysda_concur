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
struct [[nodiscard]] AndThen {
  F user;

  explicit AndThen(F u)
      : user(std::move(u)) {
  }

  // Non-copyable
  AndThen(const AndThen&) = delete;

  template <SomeTryFuture InputFuture>
  SomeTryFuture auto Pipe(InputFuture) {
    // Stub
    using ResultTE = trait::ValueOf<InputFuture>;
    using T = result::trait::ValueOf<ResultTE>;
    using E = result::trait::ErrorOf<ResultTE>;

    using FutureUE = std::invoke_result_t<F, T>;
    using ResultUE = trait::ValueOf<FutureUE>;
    using U = result::trait::ValueOf<ResultUE>;

    return thunk::Stub<Result<U, E>>{};
  }
};

}  // namespace pipe

/*
 * Asynchronous try-catch / happy path
 *
 * TryFuture<T, E> -> (T -> TryFuture<U, E>) -> TryFuture<U, E>
 *
 */

template <typename F>
auto AndThen(F user) {
  return pipe::AndThen{std::move(user)};
}

}  // namespace exe::future
