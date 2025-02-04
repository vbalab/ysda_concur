#include "coordinator.hpp"

namespace exe::runtime::tp::fast {

bool Coordinator::ShouldWakeWorker() const {
  return false;  // Not implemented
}

void Coordinator::WakeWorker() {
  // Not implemented
}

}  // namespace exe::runtime::tp::fast
