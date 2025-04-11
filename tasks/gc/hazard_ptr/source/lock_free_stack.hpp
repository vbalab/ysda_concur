#pragma once

#include <gc/hazard/user.hpp>

#include <twist/ed/std/atomic.hpp>

#include <twist/assist/address.hpp>
#include <twist/trace/scope.hpp>
#include <twist/trace/log.hpp>

#include <optional>

// Treiber unbounded MPMC lock-free stack

template <typename T>
class LockFreeStack {
  struct Node : gc::hazard::Managed<Node> {
    T value;
    Node* next{nullptr};

    explicit Node(T v)
        : value(std::move(v)) {
    }
  };

 public:
  LockFreeStack() = default;

  void Push(T value) {
    twist::trace::Scope push{stack};

    Node* new_node = twist::assist::New<Node>(std::move(value));
    new_node->next = top_.load();

    while (!top_.compare_exchange_weak(new_node->next, new_node)) {
      ;
    }
  }

  std::optional<T> TryPop() {
    twist::trace::Scope try_pop{stack};

    auto* mutator = gc::hazard::GetMutator();

    while (true) {
      auto top_guard = mutator->GetHazardPtr(0);

      Node* curr_top = top_guard.Protect(top_);

      if (curr_top == nullptr) {
        return std::nullopt;
      }

      if (top_.compare_exchange_weak(curr_top,
                                     twist::assist::Ptr(curr_top)->next)) {
        T value = std::move(curr_top->value);
        mutator->Retire(curr_top);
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
  static inline twist::trace::Domain stack{"Stack"};
};
