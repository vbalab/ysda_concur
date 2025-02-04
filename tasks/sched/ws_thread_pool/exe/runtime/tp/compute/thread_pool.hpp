#pragma once

#include <exe/runtime/task/scheduler.hpp>

#include <cstddef>

namespace exe::runtime::tp::compute {

class ThreadPool : public task::IScheduler {
 public:
  explicit ThreadPool(size_t threads);
  ~ThreadPool();

  // Non-copyable
  ThreadPool(const ThreadPool&) = delete;
  ThreadPool& operator=(const ThreadPool&) = delete;

  // Non-movable
  ThreadPool(ThreadPool&&) = delete;
  ThreadPool& operator=(ThreadPool&&) = delete;

  void Start();

  // task::IScheduler
  void Submit(task::TaskBase*, task::SchedulerHint) override;

  static ThreadPool* Current();

  void Stop();

 private:
  //
};

}  // namespace exe::runtime::tp::compute
