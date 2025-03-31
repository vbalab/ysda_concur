#pragma once

#include "first.hpp"

namespace exe::future {

// Synonym for First

template <typename T>
Future<T> Race(Future<T> lhs, Future<T> rhs) {
  return First(std::move(lhs), std::move(rhs));
}

}  // namespace exe::future
