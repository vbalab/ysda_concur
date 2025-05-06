#pragma once

#include <exe/future/type/result.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

#include <exe/result/trait/value_of.hpp>
#include <exe/result/trait/error_of.hpp>

#include <type_traits>

namespace exe::future {

namespace pipe {

template <typename F>
struct [[nodiscard]] MapOk {
  F user;

  explicit MapOk(F u)
      : user(std::move(u)) {
  }

  // Non-copyable
  MapOk(const MapOk&) = delete;

  template <typename T>
  using U = std::invoke_result_t<F, T>;

  template <SomeTryFuture InputFuture>
  SomeTryFuture auto Pipe(InputFuture) {
    // Stub
    using ResultTE = trait::ValueOf<InputFuture>;
    using T = result::trait::ValueOf<ResultTE>;
    using E = result::trait::ErrorOf<ResultTE>;
    using U = std::invoke_result_t<F, T>;

    return thunk::Stub<Result<U, E>>{};
  }
};

}  // namespace pipe

// TryFuture<T, E> -> (T -> U) -> TryFuture<U, E>

template <typename F>
auto MapOk(F user) {
  return pipe::MapOk(std::move(user));
}

}  // namespace exe::future
