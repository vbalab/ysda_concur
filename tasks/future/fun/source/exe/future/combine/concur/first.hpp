#pragma once

#include <exe/future/type/future.hpp>

#include <cstdlib>  // std::abort

namespace exe::future {

template <typename T>
Future<T> First(Future<T>, Future<T>) {
  std::abort();  // Not implemented
}

}  // namespace exe::future
