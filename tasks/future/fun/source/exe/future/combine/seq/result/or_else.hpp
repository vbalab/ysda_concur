#pragma once

#include <exe/future/type/result.hpp>

#include <cstdlib>  // std::abort
#include <utility>  // std::move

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

  template <typename T, typename E>
  TryFuture<T, E> Pipe(TryFuture<T, E>) {
    std::abort();  // Not implemented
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
