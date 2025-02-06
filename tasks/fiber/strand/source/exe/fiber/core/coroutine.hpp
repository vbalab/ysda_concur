#pragma once

#include "stack.hpp"

#include <sure/context.hpp>

#include <function2/function2.hpp>

namespace exe::fiber {

class Coroutine {
  using Body = fu2::unique_function<void()>;

 public:
  explicit Coroutine(Body);

  void Resume();
  void Suspend();

  bool IsCompleted() const;

 private:
  //
};

}  // namespace exe::fiber
