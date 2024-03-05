#pragma once

namespace exe::fiber {

struct IAwaiter {
  virtual ~IAwaiter() = default;

  virtual void AwaitSuspend() = 0;
};

}  // namespace exe::fiber
