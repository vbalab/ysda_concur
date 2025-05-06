#pragma once

#include <exe/future/type/future.hpp>
#include <exe/future/thunk/stub.hpp>

#include <cstdlib>  // std::abort

namespace exe::future {

/*
 * Ready value
 *
 * Usage:
 *
 * auto f = future::Ready(result::Ok<int, ExampleError>(42));
 *
 */

template <typename T>
Future<T> auto Ready(T) {
  return thunk::Stub<T>{};  // Not implemented
}

}  // namespace exe::future
