#pragma once

#include <exe/runtime/view/timers.hpp>

namespace exe::runtime {

template <typename F>
void SetTimer(View /*rt*/, timer::Duration /*delay*/, F /*handler*/) {
  // Not implemented
}

}  // namespace exe::runtime
