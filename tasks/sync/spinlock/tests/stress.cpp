#include "../source/spinlock.hpp"
#include "../source/hint.hpp"

// Testing

#include <wheels/test/framework.hpp>
#include <course/test/time_budget.hpp>

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

////////////////////////////////////////////////////////////////////////////////

using namespace std::chrono_literals;

////////////////////////////////////////////////////////////////////////////////

TEST_SUITE(SpinLock) {
  class Resource {
   public:
    void ExclusiveAccess() {
      bool exclusive = Enter();
      ASSERT_TRUE(exclusive);
      ++access_count_;
      Exit();
    }

    size_t AccessCount() const {
      return access_count_;
    }

   private:
    bool Enter() {
      // accessing_: false -> true
      return !(accessing_.exchange(true, std::memory_order::relaxed));
    }

    void Exit() {
      // accessing_: true -> false
      accessing_.store(false, std::memory_order::relaxed);
    }

   private:
    std::atomic<bool> accessing_{false};
    size_t access_count_{0};
  };

  void StressTest(size_t num_threads, bool try_lock) {
    Resource plate;  // Guarded by spinlock
    TASSpinLock spinlock;

    std::vector<std::thread> threads;

    for (size_t i = 0; i < num_threads; ++i) {
      threads.emplace_back([&] {
        course::test::TimeBudget budget;
        for (size_t k = 0; budget; ++k) {
          if (try_lock && (k % 3 == 0)) {
            // TryLock
            while (!spinlock.TryLock()) {
              SpinLoopHint();
            }
            plate.ExclusiveAccess();
            spinlock.Unlock();
          } else {
            // Lock
            spinlock.Lock();
            plate.ExclusiveAccess();
            spinlock.Unlock();
          }
        }
      });
    }

    for (auto& t : threads) {
      t.join();
    }
  }

  TEST(Stress1, wheels::test::TestOptions().TimeLimit(5s)) {
    StressTest(3, false);
  }

  TEST(Stress2, wheels::test::TestOptions().TimeLimit(5s)) {
    StressTest(5, false);
  }

  TEST(Stress3, wheels::test::TestOptions().TimeLimit(5s)) {
    StressTest(3, true);
  }

  TEST(Stress4, wheels::test::TestOptions().TimeLimit(5s)) {
    StressTest(5, true);
  }
}

RUN_ALL_TESTS()
