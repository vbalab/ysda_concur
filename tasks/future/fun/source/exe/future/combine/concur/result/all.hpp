#pragma once

#include <exe/future/type/result.hpp>

#include <cstdlib>  // std::abort
#include <tuple>

namespace exe::future {

template <typename A, typename B, typename E>
TryFuture<std::tuple<A, B>, E> BothOk(TryFuture<A, E>, TryFuture<B, E>) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
