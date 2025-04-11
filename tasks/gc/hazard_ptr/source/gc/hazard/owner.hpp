#pragma once

#include "record.hpp"
#include "reset_guard.hpp"

#include <twist/trace/scope.hpp>

namespace gc::hazard {

class PtrOwner {
  friend class Mutator;

 public:
  // Non-copyable
  PtrOwner(const PtrOwner&) = delete;
  PtrOwner& operator=(const PtrOwner&) = delete;

  template <typename T>
  T* Protect(twist::ed::std::atomic<T*>& /*atomic_ptr*/,
             twist::trace::Scope = twist::trace::Scope(owner, "Protect")) {
    return nullptr;  // Not implemented
  }

  template <typename T>
  void Set(T* /*obj*/,
           twist::trace::Scope = twist::trace::Scope(owner, "Set")) {
    // Not implemented
  }

  void Reset(twist::trace::Scope = twist::trace::Scope(owner, "Reset")) {
    // Not implemented
  }

  auto ScopedReset() {
    return PtrResetGuard{*this};
  }

  ~PtrOwner() {
    Reset();
    Release();
  }

 private:
  explicit PtrOwner(PtrRecord* hp)
      : hazard_ptr_(hp) {
  }

  void Release() {
    // Not implemented
  }

 private:
  // Tracing
  static inline twist::trace::Domain owner{"HazardPtrOwner"};

 private:
  [[maybe_unused]] PtrRecord* hazard_ptr_;
  // ???
};

}  // namespace gc::hazard
