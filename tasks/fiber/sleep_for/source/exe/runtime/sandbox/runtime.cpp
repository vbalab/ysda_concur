#include "runtime.hpp"

namespace exe::runtime::sandbox {

void Runtime::Submit(task::Task /*task*/) {
  // Not implemented
}

void Runtime::Set(timer::Duration /*delay*/, timer::Handler) {
  // Not implemented
}

// Run

// Tasks

size_t Runtime::RunAtMostTasks(size_t /*limit*/) {
  return 0;  // Not implemented
}

size_t Runtime::RunTasks() {
  return 0;  // Not implemented
}

// Timers

size_t Runtime::AdvanceClockBy(timer::Duration) {
  return 0;  // Not implemented
}

size_t AdvanceClockToNextDeadline() {
  return 0;  // Not implemented
}

// Empty

bool Runtime::IsEmpty() const {
  return false;  // Not implemented
}

}  // namespace exe::runtime::sandbox
