#pragma once

namespace exe::fiber {

namespace detail {

template <typename T>
struct ReceiveClause {
  using ValueType = T;
};

}  // namespace detail

}  // namespace exe::fiber
