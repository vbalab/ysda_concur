#include "manual_loop.hpp"

namespace exe::runtime {

void ManualLoop::Submit(task::Task /*task*/) {
  // Not implemented
}

// Run tasks

size_t ManualLoop::RunAtMostTasks(size_t /*limit*/) {
  return 0;  // Not implemented
}

size_t ManualLoop::RunTasks() {
  return 0;  // Not implemented
}

bool ManualLoop::IsEmpty() const {
  return false;  // Not implemented
}

}  // namespace exe::runtime
