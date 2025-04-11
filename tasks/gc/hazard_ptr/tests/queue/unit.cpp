#include "../../source/lock_free_queue.hpp"

#include <wheels/test/framework.hpp>

#include <string>

TEST_SUITE(LockFreeQueue) {
  SIMPLE_TEST(JustWorks) {
    LockFreeQueue<std::string> queue;

    {
      queue.Push("Payload");
      auto v = queue.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, "Payload");
    }

    {
      auto empty = queue.TryPop();
      ASSERT_FALSE(empty);
    }
  }

  SIMPLE_TEST(FIFO) {
    LockFreeQueue<int> queue;

    queue.Push(1);
    queue.Push(2);
    queue.Push(3);

    {
      auto v = queue.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 1);
    }

    {
      auto v = queue.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 2);
    }

    {
      auto v = queue.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 3);
    }

    ASSERT_FALSE(queue.TryPop());
  }

  SIMPLE_TEST(Dtor) {
    {
      LockFreeQueue<std::string> queue;

      queue.Push("Hello");
      queue.Push("World");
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
    LockFreeQueue<MoveOnly> queue;

    queue.Push(MoveOnly{});
    ASSERT_TRUE(queue.TryPop());
  }

  struct NonDefaultConstructible {
    NonDefaultConstructible(int) {}
  };

  SIMPLE_TEST(NonDefaultConstructibleValue) {
    LockFreeQueue<NonDefaultConstructible> queue;

    queue.Push(NonDefaultConstructible{7});
    ASSERT_TRUE(queue.TryPop());
  }

  SIMPLE_TEST(TwoQueues) {
    LockFreeQueue<int> queue_1;
    LockFreeQueue<int> queue_2;

    queue_1.Push(3);
    queue_2.Push(11);

    {
      auto v = queue_1.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 3);
    }

    {
      auto v = queue_2.TryPop();
      ASSERT_TRUE(v);
      ASSERT_EQ(*v, 11);
    }
  }
}

RUN_ALL_TESTS()
