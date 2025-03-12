#pragma once

#include "clock.hpp"

#include <exe/runtime/timer/handler.hpp>

#include <optional>

namespace exe::runtime::sandbox {

class TimerQueue {
 public:
  void Push(Instant /*deadline*/, timer::Handler /*handler*/) {
    // Not implemented
  }

  bool IsEmpty() const {
    return true;  // Not implemented
  }

  std::optional<Instant> NextDeadline() const {
    return std::nullopt;  // Not implemented
  }

  // PopReadyTimers
};

}  // namespace exe::runtime::sandbox
