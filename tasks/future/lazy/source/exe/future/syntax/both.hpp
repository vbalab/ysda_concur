#pragma once

#include <exe/future/combine/concur/all.hpp>

#include <exe/future/type/future.hpp>

/*
 * Syntactic sugar for future::Both combinator
 *
 * Future<A> * Future<B> -> Future<std::tuple<A, B>>
 * https://en.wikipedia.org/wiki/Product_type
 *
 * Usage:
 *
 * auto both = std::move(lhs) * std::move(rhs);
 *
 */

template <exe::future::SomeFuture L, exe::future::SomeFuture R>
exe::future::SomeFuture auto operator*(L lhs, R rhs) {
  return exe::future::Both(std::move(lhs), std::move(rhs));
}
