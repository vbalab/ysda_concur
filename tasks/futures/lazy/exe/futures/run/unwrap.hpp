#pragma once

#include <exe/futures/syntax/pipe.hpp>

#include <exe/futures/traits/value_of.hpp>

#include <exe/result/types/result.hpp>

#include <optional>

namespace exe::futures {

namespace pipe {

struct [[nodiscard]] Unwrap {
  template <typename T>
  struct Consumer : IConsumer<T> {
    void Consume(Output<T> out) {
      result.emplace(std::move(out.result));
    }

    Result<T> Get() {
      assert(result);
      return std::move(*result);
    }

    std::optional<Result<T>> result;
  };

  template <SomeFuture InputFuture>
  auto Pipe(InputFuture f) {
    using T = traits::ValueOf<InputFuture>;

    Consumer<T> consumer;
    std::move(f).Start(&consumer);
    return consumer.Get();
  }
};

}  // namespace pipe

inline auto Unwrap() {
  return pipe::Unwrap{};
}

}  // namespace exe::futures
