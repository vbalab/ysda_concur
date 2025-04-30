#pragma once

namespace exe::fiber {

namespace detail {

template <typename T>
struct ReceiveClause {
  using ReturnType = T;
};

}  // namespace detail

}  // namespace exe::fiber
