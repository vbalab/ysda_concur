#include "table.hpp"
#include "philosopher.hpp"

#include <course/test/twist.hpp>

#include <twist/test/inject_fault.hpp>
#include <twist/test/wg.hpp>
#include <twist/test/budget.hpp>

#include <vector>

using namespace dining;

TEST_SUITE(DiningPhilosophers) {
  TWIST_STRESS_TEST(Stress4, 10s) {
    static const size_t kSeats = 5;
    Table table_{kSeats};
    std::vector<Philosopher> philosophers_;

    for (size_t seat = 0; seat < kSeats; ++seat) {
      philosophers_.emplace_back(table_, seat);
    }

    twist::test::WaitGroup wg;

    wg.Add(kSeats, [&](size_t seat) {
      auto& plato = philosophers_.at(seat);

      course::test::TimeBudget budget;
      while (budget()) {
        plato.Eat();
        plato.Think();
      }
    });

    wg.Join();
  }
}

RUN_ALL_TESTS()
