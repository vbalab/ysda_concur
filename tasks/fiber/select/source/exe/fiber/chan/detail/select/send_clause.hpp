#pragma once

namespace exe::fiber {

namespace detail {

template <typename T>
struct SendClause {
  using ValueType = T;

  T& value;
};

}  // namespace detail

}  // namespace exe::fiber
