#pragma once

#include "hazard_ptr.hpp"

#include <twist/trace/scope.hpp>

namespace hazard {

template <typename T>
struct ProtectedPtr {
  friend class Mutator;

 public:
  // Non-copyable
  ProtectedPtr(const ProtectedPtr&) = delete;
  ProtectedPtr& operator=(const ProtectedPtr&) = delete;

  // Non-move-assignable
  ProtectedPtr& operator=(ProtectedPtr&&) = delete;

  // Move-constructible
  ProtectedPtr(ProtectedPtr&& that)
      : hazard_ptr_(that.hazard_ptr_),
        ptr_(that.ptr_) {
    that.hazard_ptr_ = nullptr;
    that.ptr_ = nullptr;
  }

  T* operator->() const {
    return ptr_;
  }

  T& operator*() const {
    return *ptr_;
  }

  explicit operator bool() const {
    return ptr_ != nullptr;
  }

  T* Get() const {
    return ptr_;
  }

  T* Release() {
    T* ptr = ptr_;
    ptr_ = nullptr;
    return ptr;
  }

  T* Reset(twist::trace::Scope = twist::trace::Scope(protected_ptr, "Reset")) {
    T* ptr = Get();
    DoReset();
    return ptr;
  }

  ~ProtectedPtr() {
    DoReset();
  }

 private:
  ProtectedPtr(HazardPtr* hazard_ptr, T* ptr)
      : hazard_ptr_(hazard_ptr),
        ptr_(ptr) {
  }

  void DoReset() {
    if (ptr_ != nullptr) {
      hazard_ptr_->Reset();
    }
  }

 private:
  // Tracing
  static inline twist::trace::Domain protected_ptr{"ProtectedPtr"};

 private:
  HazardPtr* hazard_ptr_;
  T* ptr_;
};

}  // namespace hazard
