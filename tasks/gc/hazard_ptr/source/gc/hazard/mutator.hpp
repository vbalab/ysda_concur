#pragma once

#include "fwd.hpp"
#include "limits.hpp"
#include "managed.hpp"
#include "owner.hpp"

#include <array>
#include <cstdlib>

namespace gc::hazard {

class Mutator {
 public:
  explicit Mutator(Collector* collector)
      : collector_(collector) {
    //
  }

  PtrOwner GetHazardPtr(size_t index) {
    return PtrOwner{&(hazard_ptrs_[index])};
  }

  template <typename T>
  void Retire(T* /*obj*/) {
    static_assert(IsManaged<T>);

    // Not implemented
  }

  void Gc() {
    // Not implemented
  }

 private:
  [[maybe_unused]] Collector* collector_;

  std::array<PtrRecord, kNumHazardPtrsPerThread> hazard_ptrs_;
  // ???
};

}  // namespace gc::hazard
