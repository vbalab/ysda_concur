#include "../lock_free_queue.hpp"

#include <twist/test/with/wheels/stress.hpp>

#include <twist/test/budget.hpp>
#include <twist/test/repeat.hpp>
#include <twist/test/lockfree.hpp>
#include <twist/test/race.hpp>
#include <twist/test/random.hpp>

#include <atomic>
#include <iostream>
#include <limits>

//////////////////////////////////////////////////////////////////////

template <typename T>
struct Counted {
  static std::atomic<size_t> count;
  static size_t limit;

  Counted() {
    IncrementCount();
  }

  Counted(const Counted&) {
    IncrementCount();
  }

  Counted(Counted&&) {
    IncrementCount();
  }

  Counted& operator=(const Counted&) {
    // No-op
  }

  Counted& operator=(Counted&&) {
    // No-op
  }

  ~Counted() {
    DecrementCount();
  }

  static void SetLimit(size_t value) {
    limit = value;
  }

  static size_t ObjectCount() {
    return count.load();
  }

 private:
  static void IncrementCount() {
    ASSERT_TRUE_M(
        count.fetch_add(1) + 1 < limit,
        "Too many alive test objects");
  }

  static void DecrementCount() {
    count.fetch_sub(1);
  }
};

template <typename T>
std::atomic<size_t> Counted<T>::count = 0;

template <typename T>
size_t Counted<T>::limit = std::numeric_limits<size_t>::max();

//////////////////////////////////////////////////////////////////////

struct Widget: public Counted<Widget> {
  int data;

  explicit Widget(int d)
      : data(d) {
  }
};

//////////////////////////////////////////////////////////////////////

void StressTest1(size_t pushes) {
  twist::test::SetLockFreeAdversary();

  twist::test::ReportProgressFor<LockFreeQueue<int>> queue{};

  twist::test::Repeat repeat;

  while (repeat()) {
    twist::test::Race race;

    for (size_t i = 0; i < pushes; ++i) {
      race.Add([&, i] {
        twist::test::EnablePark lf_here;
        queue->Push(i);
      });

      race.Add([&] {
        twist::test::EnablePark lf_here;
        int x = queue->Pop();
      });
    }

    race.Run();
  }

  std::cout << "Iterations: " << repeat.IterCount() << std::endl;
}

//////////////////////////////////////////////////////////////////////

void StressTest2(size_t producers, size_t consumers) {
  twist::test::SetLockFreeAdversary();

  {
    twist::test::ReportProgressFor<LockFreeQueue<Widget>> queue;

    std::atomic<size_t> ops{0};
    std::atomic<size_t> pushed{0};
    std::atomic<size_t> popped{0};

    Widget::SetLimit(1024);

    twist::test::Race race;

    std::atomic<size_t> producers_left{producers};

    for (size_t i = 0; i < producers; ++i) {
      race.Add([&] {
        for (twist::test::TimeBudget budget; budget; ) {
          Widget w{(int)twist::test::Random(1234567)};

          pushed.fetch_add(w.data);
          queue->Push(std::move(w));
          ++ops;
        }

        if (producers_left.fetch_sub(1) == 1) {
          for (size_t j = 0; j < consumers; ++j) {
            queue->Push(Widget{-1});
          }
        }
      });

      race.Add([&] {
        for (twist::test::TimeBudget budget; budget; ) {
          Widget w = queue->Pop();
          if (w.data == -1) {
            // Poison pill
            return;
          }
          popped.fetch_add(w.data);
        }
      });
    }

    race.Run();

    std::cout << "Operations: " << ops.load() << std::endl;
    std::cout << "Pushed: " << pushed.load() << std::endl;
    std::cout << "Popped: " << popped.load() << std::endl;

    ASSERT_EQ(pushed.load(), popped.load());
  }
}

//////////////////////////////////////////////////////////////////////

TEST_SUITE(LockFreeQueueWithMemoryManagement) {
  TWIST_TEST(Stress_1_4, 5s) {
    StressTest1(4);
  }

  TWIST_TEST(Stress_1_5, 5s) {
    StressTest1(5);
  }

  TWIST_TEST(Stress_1_6, 5s) {
    StressTest1(6);
  }

  TWIST_TEST(Stress_2_4_2, 5s) {
    StressTest2(4, 3);
  }

  TWIST_TEST(Stress_2_5_3, 5s) {
    StressTest2(5, 3);
  }
}

RUN_ALL_TESTS()
