#pragma once

#include <exe/future/type/future.hpp>
#include <exe/future/syntax/pipe.hpp>
#include <exe/future/trait/value_of.hpp>
#include <exe/future/thunk/stub.hpp>

namespace exe::future {

/*
 * Sequences two asynchronous actions
 *
 */

template <SomeFuture First, SomeFuture Second>
Future<trait::ValueOf<Second>> auto Sequence(First /*f*/, Second /*s*/) {
  return thunk::Stub<trait::ValueOf<Second>>{};
}

}  // namespace exe::future
