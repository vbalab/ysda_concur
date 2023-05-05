#pragma once

#include <exe/futures/model/thunk.hpp>

namespace exe::futures {

template <typename F>
concept SomeFuture = Thunk<F>;

template <typename F, typename V>
concept Future = SomeFuture<F> && std::same_as<typename F::ValueType, V>;

}  // namespace exe::futures
