#pragma once

#include <cstdlib>  // std::abort
#include <variant>

namespace exe::fiber {

template <typename LeftClause, typename RightClause>
auto Select(LeftClause, RightClause) -> std::variant<typename LeftClause::ReturnType, typename RightClause::ReturnType> {
  std::abort();  // Not implemented
}

}  // namespace exe::fiber
