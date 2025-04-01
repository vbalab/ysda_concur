#pragma once

#include <exe/future/type/future.hpp>

#include <exe/runtime/view.hpp>

#include <cstdlib>  // std::abort
#include <type_traits>

namespace exe::future {

/*
 * Computation (to be) scheduled to the given runtime
 *
 * Usage:
 *
 * auto f = future::Spawn(runtime, [] {
 *   return 42;  // ~ computation
 * });
 *
 */

template <typename F>
Future<std::invoke_result_t<F>> Spawn(runtime::View /*runtime*/, F /*user*/) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
