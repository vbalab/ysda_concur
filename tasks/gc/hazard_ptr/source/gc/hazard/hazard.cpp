#include "collector.hpp"

#include <twist/ed/static/var.hpp>

namespace gc::hazard {

//////////////////////////////////////////////////////////////////////

PtrResetGuard::~PtrResetGuard() {
  owner_.Reset();
}

//////////////////////////////////////////////////////////////////////

Collector& Collector::Instance() {
  TWISTED_STATIC(Collector, instance);
  return *instance;
}

Collector::~Collector() {
  // Not implemented
}

Mutator* Collector::GetMutator() {
  std::abort();  // Not implemented
}

//////////////////////////////////////////////////////////////////////

Mutator* GetMutator() {
  return Collector::Instance().GetMutator();
}

}  // namespace gc::hazard
