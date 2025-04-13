#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/view/tasks.hpp>

#include <exe/thread/wait_group.hpp>

// Testing

#include <course/test/twist.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/sim.hpp>

#include <array>

using namespace exe;  // NOLINT

TEST_SUITE(Sandbox) {

  class SetFlag final : runtime::task::TaskBase {
   public:
    explicit SetFlag(bool& done)
        : done_(done) {
    }

    // runtime::task::ITask
    void Run() noexcept override {
      done_ = true;
    }

   private:
    bool& done_;
    char buf_[128];
  };

  TWIST_SIMULATION(NoAllocations1, "Fair") {
    runtime::Sandbox loop;

    bool done;
    SetFlag set{done};

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    runtime::Tasks(loop).Submit(&set);

    TWIST_TEST_ASSERT(!done, "Too early");

    // Run loop
    loop.RunTasks();

    TWIST_TEST_ASSERT(done, "Missing task");

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1, "Too many dynamic memory allocations");
  }

  class JustTask final : runtime::task::TaskBase {
   public:
    JustTask() = default;

    // runtime::task::ITask
    void Run() noexcept override {
      // Do nothing
    }
  };

  TWIST_SIMULATION(NoAllocations2, "Fair") {
    runtime::Sandbox loop;

    std::array<JustTask, 256> tasks;

    size_t alloc_count_1 = twist::sim::stat::AllocationCount();

    for (auto& task : tasks) {
      runtime::Tasks(loop).Submit(&task);
    }

    // Run loop
    loop.RunTasks();

    size_t alloc_count_2 = twist::sim::stat::AllocationCount();

    TWIST_TEST_ASSERT(alloc_count_2 == alloc_count_1, "Too many dynamic memory allocations");
  }
}

RUN_ALL_TESTS()
