#pragma once

#include <exe/future/type/result.hpp>

#include <cstdlib>  // std::abort

namespace exe::future {

// First success / last error

template <typename T, typename E>
TryFuture<T, E> FirstOk(TryFuture<T, E>, TryFuture<T, E>) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
