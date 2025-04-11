#pragma once

#include <twist/ed/std/atomic.hpp>

#include <optional>

// Michael-Scott unbounded lock-free queue

template <typename T>
class LockFreeQueue {
  struct Node {
    std::optional<T> value;
    twist::ed::std::atomic<Node*> next{nullptr};

    Node() {
      //
    }

    explicit Node(T v)
        : value(std::move(v)) {
    }
  };

 public:
  LockFreeQueue() {
    Node* dummy = new Node{};

    head_.store(dummy);
    tail_.store(dummy);
  }

  void Push(T /*value*/) {
    // Not implemented
  }

  std::optional<T> TryPop() {
    return std::nullopt;  // Not implemented
  }

  ~LockFreeQueue() {
    // Not implemented
  }

 private:
  twist::ed::std::atomic<Node*> head_{nullptr};
  twist::ed::std::atomic<Node*> tail_{nullptr};
};
