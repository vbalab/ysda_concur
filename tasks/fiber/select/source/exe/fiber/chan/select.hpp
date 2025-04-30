#pragma once

#include <cstdlib>  // std::abort
#include <variant>

namespace exe::fiber {

template <typename L, typename R>
std::variant<typename L::ReturnType, typename R::ReturnType> Select(L, R) {
  std::abort();  // Not implemented
}

}  // namespace exe::fiber
