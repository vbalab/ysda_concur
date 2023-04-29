#pragma once

#include <twist/ed/stdlike/atomic.hpp>
#include <twist/ed/wait/futex.hpp>

class EventCount {
 public:
  using WaitKey = uint32_t;

  // Consumer

  WaitKey PrepareWait() {
    return 0;  // Not implemented
  }

  void Wait(WaitKey) {
    // Not implemented
  }

  void CancelWait(WaitKey) {
    // Not implemented
  }

  // Producer

  void NotifyOne() {
    // Not implemented
  }

  void NotifyAll() {
    // Not implemented
  }
};
