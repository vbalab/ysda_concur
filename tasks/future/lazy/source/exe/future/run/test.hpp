#pragma once

#include "sandbox.hpp"

#include <exe/future/trait/value_of.hpp>

namespace exe::future {

/*
 * Synonym for future::Sandbox
 *
 */

template <SomeFuture Future>
trait::ValueOf<Future> Test(Future f) {
  return Sandbox(std::move(f));
}

}  // namespace exe::future
