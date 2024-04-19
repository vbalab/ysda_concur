#pragma once

#include "fwd.hpp"
#include "thread.hpp"
#include "protected_ptr.hpp"

#include <twist/ed/std/atomic.hpp>

#include <twist/trace/scope.hpp>

#include <cstdlib>  // std::abort

namespace hazard {

class Mutator {
  friend class Manager;

 public:
  template <typename T>
  ProtectedPtr<T> Protect(
      size_t /*index*/, twist::ed::std::atomic<T*>& /*ptr*/,
      twist::trace::Scope = twist::trace::Scope(mutator, "Protect")) {
    std::abort();  // Not implemented
  }

  template <typename T>
  void Announce(size_t /*index*/, T* /*ptr*/) {
    // Not implemented
  }

  void Reset(size_t /*index*/) {
    // Not implemented
  }

  template <typename T>
  void Retire(T* /*ptr*/) {
    // Not implemented
  }

  ~Mutator() {
    // Not implemented
  }

 private:
  Mutator(Manager*, ThreadState*) {
    // Not implemented
  }

 private:
  // Tracing
  static inline twist::trace::Domain mutator{"Mutator"};

 private:
  // ???
};

}  // namespace hazard
