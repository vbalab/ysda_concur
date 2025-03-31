#pragma once

#include <exe/future/syntax/pipe.hpp>

#include <cstdlib>  // std::abort
#include <chrono>

namespace exe::future {

namespace pipe {

struct [[nodiscard]] After {
  std::chrono::milliseconds delay;

  explicit After(std::chrono::milliseconds d)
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
 * Delays computation
 *
 * Future<T> -> std::chrono::microseconds -> Future<T>
 *
 */

inline auto After(std::chrono::milliseconds delay) {
  return pipe::After{delay};
}

}  // namespace exe::future
