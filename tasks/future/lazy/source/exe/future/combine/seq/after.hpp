#pragma once

#include <exe/future/type/future.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

#include <chrono>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] After {
  std::chrono::microseconds delay;

  explicit After(std::chrono::microseconds d)
      : delay(d) {
  }

  // Non-copyable
  After(const After&) = delete;

  template <SomeFuture InputFuture>
  Future<trait::ValueOf<InputFuture>> auto Pipe(InputFuture) {
    // Stub
    using T = trait::ValueOf<InputFuture>;
    return thunk::Stub<T>{};
  }
};

}  // namespace pipe

/*
 * Delays asynchronous computation
 *
 * Future<T> -> std::chrono::microseconds -> Future<T>
 *
 */

inline auto After(std::chrono::microseconds delay) {
  return pipe::After{delay};
}

}  // namespace exe::future
