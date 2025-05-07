#pragma once

#include <exe/future/combine/seq/sequence.hpp>

template <exe::future::SomeFuture F, exe::future::SomeFuture S>
exe::future::SomeFuture auto operator>>(F f, S s) {
  return exe::future::Sequence(std::move(f), std::move(s));
}
