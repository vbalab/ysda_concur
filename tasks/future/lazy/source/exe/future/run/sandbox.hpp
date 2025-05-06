#pragma once

#include <exe/future/type/future.hpp>

#include <exe/future/trait/value_of.hpp>

#include <exe/runtime/sandbox.hpp>

#include <cstdlib>  // std::abort
#include <utility>  // std::move

namespace exe::future {

/*
 * Runs Future on Sandbox runtime
 * For testing purposes
 *
 */

template <SomeFuture Future>
trait::ValueOf<Future> Sandbox(Future) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
