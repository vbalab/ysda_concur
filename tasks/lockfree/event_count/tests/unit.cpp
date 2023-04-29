#include "../lock_free_queue.hpp"

#include <wheels/test/framework.hpp>
#include <wheels/test/util/cpu_timer.hpp>

#include <atomic>
#include <chrono>
#include <deque>
#include <string>
#include <thread>

using namespace std::chrono_literals;

////////////////////////////////////////////////////////////////////////////////

TEST_SUITE(LockFreeQueue) {
  SIMPLE_TEST(JustWorks) {
    LockFreeQueue<int> queue;

    queue.Push(1);
    ASSERT_EQ(queue.Pop(), 1);

    queue.Push(2);
    ASSERT_EQ(queue.Pop(), 2);
    queue.Push(3);
    ASSERT_EQ(queue.Pop(), 3);
  }

  SIMPLE_TEST(Blocking) {
    LockFreeQueue<int> queue;

    wheels::ProcessCPUTimer timer;

    std::thread consumer([&] {
      int x = queue.Pop();
      ASSERT_EQ(x, 7);
    });

    std::this_thread::sleep_for(1s);

    queue.Push(7);

    consumer.join();

    ASSERT_TRUE(timer.Spent() < 100ms);
  }
}

RUN_ALL_TESTS()
