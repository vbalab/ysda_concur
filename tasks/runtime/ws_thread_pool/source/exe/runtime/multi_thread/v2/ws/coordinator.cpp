#include "coordinator.hpp"

namespace exe::runtime::multi_thread::v2 {

bool Coordinator::ShouldWakeWorker() const {
  return false;  // Not implemented
}

void Coordinator::WakeWorker() {
  // Not implemented
}

}  // namespace exe::runtime::multi_thread::v2
