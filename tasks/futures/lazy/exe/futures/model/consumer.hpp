#pragma once

#include <exe/futures/model/output.hpp>

namespace exe::futures {

template <typename T>
struct IConsumer {
  virtual ~IConsumer() = default;

  // Invoked by producer

  void Complete(T v) noexcept {
    Consume({std::move(v), Context{}});
  }

  void Complete(Output<T> o) noexcept {
    Consume(std::move(o));
  }

  // Overriden by consumer
  virtual void Consume(Output<T>) noexcept = 0;
};

}  // namespace exe::futures
