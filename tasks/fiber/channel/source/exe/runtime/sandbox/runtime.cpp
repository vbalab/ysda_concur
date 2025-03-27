#include "runtime.hpp"

namespace exe::runtime::sandbox {

// Run

// Tasks

size_t Runtime::RunAtMostTasks(size_t /*limit*/) {
  return 0;  // Not implemented
}

size_t Runtime::RunTasks() {
  return 0;  // Not implemented
}

// Timers

size_t Runtime::AdvanceClockBy(timer::Duration /*delta*/) {
  return 0;  // Not implemented
}

size_t Runtime::AdvanceClockToNextDeadline() {
  return 0;  // Not implemented
}

// Empty

bool Runtime::IsEmpty() const {
  return false;  // Not implemented
}

}  // namespace exe::runtime::sandbox
