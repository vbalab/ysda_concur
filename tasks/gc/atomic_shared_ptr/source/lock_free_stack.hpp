#pragma once

#include <gc/shared_ptr.hpp>

#include <optional>

// Treiber unbounded lock-free stack
// https://en.wikipedia.org/wiki/Treiber_stack

template <typename T>
class LockFreeStack {
  struct Node {
    explicit Node(T v) : value(std::move(v)) {
    }

    T value;
    gc::SharedPtr<Node> next;
  };

 public:
  void Push(T value) {
    auto new_node = gc::MakeShared<Node>(std::move(value));
    new_node->next = top_.Load();
    while (!top_.CompareExchangeWeak(new_node->next, new_node)) {
      ;
    }
  }

  std::optional<T> TryPop() {
    while (true) {
      gc::SharedPtr<Node> curr_top = top_.Load();
      if (!curr_top) {
        return std::nullopt;
      }
      if (top_.CompareExchangeWeak(curr_top, curr_top->next)) {
        return std::move(curr_top->value);
      }
    }
  }

 private:
  gc::AtomicSharedPtr<Node> top_;
};
