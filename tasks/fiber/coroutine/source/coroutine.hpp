#pragma once

#include <sure/context.hpp>
#include <sure/stack/mmap.hpp>

#include <function2/function2.hpp>

class Coroutine {
 public:
  class SuspendContext {
    friend class Coroutine;

   public:
    void Suspend() {
      self_->Suspend();
    }

   private:
    explicit SuspendContext(Coroutine* coro)
        : self_(coro) {
    }

   private:
    Coroutine* self_;
  };

 private:
  using Body = fu2::unique_function<void(SuspendContext)>;

 public:
  explicit Coroutine(Body);

  void Resume();
  void Suspend();

  bool IsCompleted() const;

 private:
  // ???
};
