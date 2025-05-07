#pragma once

#include <exe/future/type/future.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] Flatten {
  Flatten() = default;

  // Non-copyable
  Flatten(const Flatten&) = delete;

  template <SomeFuture InputFuture>
  SomeFuture auto Pipe(InputFuture) {
    // Stub
    using FutureT = trait::ValueOf<InputFuture>;
    using T = trait::ValueOf<FutureT>;

    return thunk::Stub<T>{};  // Not implemented
  }
};

}  // namespace pipe

/*
 * Collapses nested Future-s
 *
 * Monadic join
 * https://wiki.haskell.org/Typeclassopedia
 *
 * LTL: ♢♢phi = ♢phi
 * https://lamport.azurewebsites.net/tla/science.pdf
 *
 * Future<Future<T>> -> Future<T>
 *
 */

inline auto Flatten() {
  return pipe::Flatten{};
}

}  // namespace exe::future
