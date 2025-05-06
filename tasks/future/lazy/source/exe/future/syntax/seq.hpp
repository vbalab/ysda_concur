#pragma once

#include <exe/future/combine/seq/seq.hpp>

template <exe::future::SomeFuture F, exe::future::SomeFuture S>
exe::future::SomeFuture auto operator>>(F f, S s) {
  return exe::future::Seq(std::move(f), std::move(s));
}
