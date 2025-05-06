#pragma once

#include <exe/runtime/view.hpp>

#include <twist/ed/std/mutex.hpp>
#include <twist/ed/std/condition_variable.hpp>

namespace exe::runtime::run_loop {

class Runtime {
 public:
  Runtime() = default;

  // NOLINTNEXTLINE
  operator View() {
    return {nullptr, nullptr};  // Not implemented
  }

  void Run();
  void Stop();

 private:
  //
};

}  // namespace exe::runtime::run_loop
