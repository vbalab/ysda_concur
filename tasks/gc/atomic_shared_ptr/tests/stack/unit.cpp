#include "../../source/lock_free_stack.hpp"

#include <wheels/test/framework.hpp>

#include <string>

TEST_SUITE(LockFreeStack) {
  SIMPLE_TEST(JustWorks) {
    LockFreeStack<std::string> stack;

    {
      stack.Push("Data");
      auto v = stack.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, "Data");
    }

    {
      auto empty = stack.TryPop();
      ASSERT_FALSE(empty);
    }
  }

  SIMPLE_TEST(LIFO) {
    LockFreeStack<int> stack;

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    {
      auto v = stack.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 3);
    }

    {
      auto v = stack.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 2);
    }

    {
      auto v = stack.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 1);
    }

    ASSERT_FALSE(stack.TryPop());
  }

  SIMPLE_TEST(Dtor) {
    {
      LockFreeStack<std::string> stack;

      stack.Push("Hello");
      stack.Push("World");
    }
  }

  struct MoveOnly {
    MoveOnly() = default;

    // Movable
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;

    // Non-copyable
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;
  };

  SIMPLE_TEST(MoveOnlyValue) {
    LockFreeStack<MoveOnly> stack;

    stack.Push(MoveOnly{});
    ASSERT_TRUE(stack.TryPop());
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(NonDefaultConstructibleValue) {
    LockFreeStack<NonDefaultConstructible> stack;

    stack.Push(NonDefaultConstructible{7});
    ASSERT_TRUE(stack.TryPop());
  }

  SIMPLE_TEST(TwoStacks) {
    LockFreeStack<int> stack_1;
    LockFreeStack<int> stack_2;

    stack_1.Push(3);
    stack_2.Push(11);

    {
      auto v = stack_1.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 3);
    }

    {
      auto v = stack_2.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 11);
    }
  }
}

RUN_ALL_TESTS()
