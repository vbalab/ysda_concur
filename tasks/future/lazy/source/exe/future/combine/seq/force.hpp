#pragma once

#include "start.hpp"

namespace exe::future {

/*
 * Forces thunk evaluation
 *
 * Synonym for future::Start
 *
 */

inline auto Force(runtime::View rt) {
  return Start(rt);
}

}  // namespace exe::future
