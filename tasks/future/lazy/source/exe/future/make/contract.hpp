#pragma once

#include <exe/future/type/future.hpp>

#include <exe/future/thunk/stub.hpp>

#include <cassert>
#include <cstdlib>  // std::abort
#include <tuple>

namespace exe::future {

// Producer

template <typename T>
class Promise {
 public:
  // Promise
  Promise(/* ??? */) {
    // Not implemented
  }

  // Move-constructible
  Promise(Promise&&) {
    // Not implemented
  }

  // Non-copyable
  Promise(const Promise&) = delete;
  Promise& operator=(const Promise&) = delete;

  // Non-move-assignable
  Promise& operator=(Promise&&) = delete;

  ~Promise() {
    // Not implemented
  }

  // One-shot
  void Set(T) && {
    // Not implemented
  }

 private:
  //
};

/*
 * Asynchronous one-shot contract
 *
 * Usage:
 *
 * auto [f, p] = future::Contract<int>();
 *
 * std::thread producer([p = std::move(p)] mutable {  // clippy-no-censor
 *   // Producer
 *   std::move(p).Set(7);
 * });
 *
 * // Consumer
 * auto v = future::Get(std::move(f));  // 7
 *
 * producer.join();
 *
 */

template <typename T>
std::tuple<thunk::Stub<T>, Promise<T>> Contract() {
  return {thunk::Stub<T>{}, Promise<T>{}};
}

}  // namespace exe::future
