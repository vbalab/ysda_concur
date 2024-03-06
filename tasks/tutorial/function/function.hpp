#pragma once

class Function {
 private:
  // For type erasure
  struct IRunnable {
    virtual ~IRunnable() = default;

    virtual void Run() = 0;
  };

 public:
  template <typename F>
  explicit Function(F&&) {
    // Not implemented
  }

  void operator()() {
    // Not implemented
  }
};
