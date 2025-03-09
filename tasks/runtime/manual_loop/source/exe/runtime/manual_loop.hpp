#pragma once

#include <exe/runtime/task/scheduler.hpp>

#include <cstddef>

namespace exe::runtime {

// Single-threaded task queue

class ManualLoop : public task::IScheduler {
 public:
  ManualLoop() = default;

  // Non-copyable
  ManualLoop(const ManualLoop&) = delete;
  ManualLoop& operator=(const ManualLoop&) = delete;

  // Non-movable
  ManualLoop(ManualLoop&&) = delete;
  ManualLoop& operator=(ManualLoop&&) = delete;

  // task::IScheduler
  void Submit(task::Task) override;

  // Run tasks

  // Run at most `limit` tasks from queue
  // Returns number of completed tasks
  size_t RunAtMostTasks(size_t limit);

  // Run next task if queue is not empty
  bool RunNextTask() {
    return RunAtMostTasks(1) == 1;
  }

  // Run tasks until queue is empty
  // Returns number of completed tasks
  // Post-condition: IsEmpty() == true
  size_t RunTasks();

  bool IsEmpty() const {
    return false;  // Not implemented
  }

  bool NonEmpty() const {
    return !IsEmpty();
  }

 private:
  //
};

}  // namespace exe::runtime
