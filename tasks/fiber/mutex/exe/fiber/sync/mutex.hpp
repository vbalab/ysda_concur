#pragma once

#include <exe/fiber/sched/suspend.hpp>

namespace exe::fiber {

class Mutex {
 public:
  void Lock() {
    // Not implemented
  }

  void Unlock() {
    // Not implemented
  }

  // BasicLockable

  void lock() {  // NOLINT
    Lock();
  }

  void unlock() {  // NOLINT
    Unlock();
  }

 private:
  //
};

}  // namespace exe::fiber
