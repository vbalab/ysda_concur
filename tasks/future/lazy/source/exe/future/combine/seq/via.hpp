#pragma once

#include <exe/future/type/future.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

#include <exe/runtime/view.hpp>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] Via {
  runtime::View runtime;

  explicit Via(runtime::View rt)
      : runtime(rt) {
  }

  // Non-copyable
  Via(const Via&) = delete;

  template <SomeFuture InputFuture>
  Future<trait::ValueOf<InputFuture>> auto Pipe(InputFuture) {
    // Stub
    using T = trait::ValueOf<InputFuture>;
    return thunk::Stub<T>{};
  }
};

}  // namespace pipe

/*
 * Set runtime
 *
 * Future<T> -> Runtime -> Future<T>
 *
 */

inline auto Via(runtime::View runtime) {
  return pipe::Via{runtime};
}

}  // namespace exe::future
