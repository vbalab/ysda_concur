#pragma once

#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

#include <cstdlib>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] Start {
  runtime::View runtime;

  explicit Start(runtime::View rt)
      : runtime(rt) {
  }

  // Non-copyable
  Start(const Start&) = delete;

  template <SomeFuture InputFuture>
  Future<trait::ValueOf<InputFuture>> auto Pipe(InputFuture) {
    // Stub
    using T = trait::ValueOf<InputFuture>;
    return thunk::Stub<T>{};
  }
};

}  // namespace pipe

/*
 * Turns lazy future into eager one, forces thunk evaluation
 *
 */

inline auto Start(runtime::View rt) {
  return pipe::Start{rt};
}

}  // namespace exe::future
