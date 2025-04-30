#pragma once

#include "select/receive_clause.hpp"
#include "select/send_clause.hpp"

#include <cassert>
#include <cstdlib>  // std::abort

namespace exe::fiber {

namespace detail {

template <typename T>
class BufferedChannelState {
 public:
  explicit BufferedChannelState(size_t capacity) {
    assert(capacity > 0);
    // Not implemented
  }

  ~BufferedChannelState() {
    // Not implemented
  }

  void Send(T) {
    // Not implemented
  }

  T Receive() {
    std::abort();  // Not implemented
  }

  // Select

  SendClause<T> SendClause(T& value) {
    return {value};  // Not implemented
  }

  ReceiveClause<T> ReceiveClause() {
    return {};  // Not implemented
  }

 private:
  //
};

}  // namespace detail

}  // namespace exe::fiber
