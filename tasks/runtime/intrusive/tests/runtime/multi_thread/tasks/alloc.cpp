#include <exe/runtime/multi_thread.hpp>
#include <exe/runtime/view/tasks.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/sim.hpp>

#include <vector>

using namespace exe;  // NOLINT

TEST_SUITE(MultiThread) {

  class Work final : runtime::task::TaskBase {
   public:
    Work(thread::WaitGroup& wg)
        : wg_(wg) {
    }

    void Run() noexcept override {
      wg_.Done();
    }

   private:
    thread::WaitGroup& wg_;
  };

  TWIST_SIMULATION(NoAllocations1, "Fair") {
    runtime::MultiThread mt{4};
    mt.Start();

    thread::WaitGroup wg;
    Work work{wg};

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    wg.Add(1);
    runtime::Tasks(mt).Submit(&work);

    wg.Wait();

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1, "Too many dynamic memory allocations");

    mt.Stop();
  }

  TWIST_SIMULATION(NoAllocations2, "Fair") {
    runtime::MultiThread mt{4};
    mt.Start();

    std::vector<Work> tasks;

    thread::WaitGroup wg;

    for (size_t i = 0; i < 256; ++i) {
      tasks.emplace_back(wg);
    }

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    for (auto& task : tasks) {
      wg.Add(1);
      runtime::Tasks(mt).Submit(&task);
    }

    wg.Wait();

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1, "Too many dynamic memory allocations");

    mt.Stop();
  }
}

RUN_ALL_TESTS()
