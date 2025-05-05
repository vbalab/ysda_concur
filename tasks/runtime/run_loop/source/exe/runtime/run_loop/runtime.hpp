#pragma once

#include <exe/runtime/view.hpp>

#include <exe/runtime/timer/duration.hpp>

namespace exe::runtime::run_loop {

class Runtime {
 public:
  Runtime() = default;

  // NOLINTNEXTLINE
  operator View() {
    return {nullptr, nullptr};  // Not implemented
  }

  // Run

  void Run();
  void Stop();

 private:
  //
};

}  // namespace exe::runtime::run_loop
