#pragma once

#include <twist/ed/std/atomic.hpp>

#include <hazard/manager.hpp>

#include <twist/assist/memory.hpp>
#include <twist/trace/scope.hpp>

#include <optional>

// Treiber unbounded MPMC lock-free stack

template <typename T>
class LockFreeStack {
  struct Node {
    T value;
    Node* next{nullptr};
  };

 public:
  LockFreeStack() = default;

  void Push(T value) {
    Node* new_node = new Node{std::move(value)};
    new_node->next = top_.load();

    while (!top_.compare_exchange_weak(new_node->next, new_node)) {
      ;
    }
  }

  std::optional<T> TryPop() {
    auto mutator = hazard::Manager::Get()->MakeMutator();

    while (true) {
      hazard::ProtectedPtr<Node> curr_top = mutator.Protect(0, top_);

      if (!curr_top) {
        return std::nullopt;
      }

      Node* expected_top = curr_top.Get();
      if (top_.compare_exchange_weak(expected_top, curr_top->next)) {
        T value = std::move(curr_top->value);
        mutator.Retire(curr_top.Reset());
        return value;
      }
    }
  }

  ~LockFreeStack() {
    Node* curr = top_.load();
    while (curr != nullptr) {
      Node* next = curr->next;
      delete curr;
      curr = next;
    }
  }

 private:
  twist::ed::std::atomic<Node*> top_{nullptr};
};
