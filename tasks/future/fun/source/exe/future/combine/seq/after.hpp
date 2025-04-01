#pragma once

#include <exe/future/syntax/pipe.hpp>

#include <cstdlib>  // std::abort
#include <chrono>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] After {
  std::chrono::microseconds delay;

  explicit After(std::chrono::microseconds d)
      : delay(d) {
  }

  // Non-copyable
  After(const After&) = delete;

  template <typename T>
  Future<T> Pipe(Future<T>) {
    std::abort();  // Not implemented
  }
};

}  // namespace pipe

/*
 * Delays asynchronous computation
 *
 * Future<T> -> std::chrono::microseconds -> Future<T>
 *
 */

inline auto After(std::chrono::microseconds delay) {
  return pipe::After{delay};
}

}  // namespace exe::future
