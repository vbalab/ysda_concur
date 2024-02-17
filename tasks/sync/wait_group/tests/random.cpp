#include "../wait_group.hpp"

#include <course/test/twist.hpp>

#include <twist/ed/std/thread.hpp>

#include <twist/assist/random.hpp>
#include <twist/assist/shared.hpp>
#include <twist/assist/assert.hpp>

#include <array>
#include <vector>

TEST_SUITE(WaitGroup) {
  TWIST_RANDOM_CHECK(Jobs, 5s) {
    twist::ed::std::random_device rd{};
    twist::assist::Choice choice{rd};

    size_t workers = choice(1, 5);
    size_t waiters = choice(1, 5);

    WaitGroup wg;

    std::array<twist::assist::Shared<bool>, 5> jobs;

    for (size_t i = 0; i < 5; ++i) {
      jobs[i].Write(false);
    }

    std::vector<twist::ed::std::thread> threads;

    for (size_t i = 0; i < workers; ++i) {
      wg.Add(1);

      threads.emplace_back([&, i] {
        jobs[i].Write(true);
        wg.Done();
      });
    }

    for (size_t j = 0; j < waiters; ++j) {
      threads.emplace_back([&] {
        wg.Wait();

        for (size_t i = 0; i < workers; ++i) {
          TWIST_ASSERT(jobs[i], "Unfinished work");
        }
      });
    }

    for (auto& t : threads) {
      t.join();
    }
  }
}

RUN_ALL_TESTS();
