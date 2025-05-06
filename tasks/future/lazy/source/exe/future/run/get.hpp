#pragma once

#include <exe/future/trait/value_of.hpp>

#include <exe/runtime/run_loop.hpp>

#include <cstdlib>  // std::abort
#include <utility>  // std::move

namespace exe::future {

/*
 * Unwraps Future synchronously (blocking current thread)
 *
 * Usage:
 *
 * auto f = future::Spawn(runtime, [] { return 7; }));
 * auto v = future::Get(std::move(f));
 *
 */

template <SomeFuture Future>
trait::ValueOf<Future> Get(Future) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
