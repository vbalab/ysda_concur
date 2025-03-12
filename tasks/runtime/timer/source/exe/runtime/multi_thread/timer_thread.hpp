#pragma once

#include <exe/runtime/timer/scheduler.hpp>
#include <exe/runtime/task/scheduler.hpp>

#include <twist/ed/std/thread.hpp>

namespace exe::runtime::multi_thread {

class TimerThread final : public timer::IScheduler {
 public:
  explicit TimerThread(task::IScheduler*);

  // timer::IScheduler
  void Set(timer::Duration /*delay*/, timer::Handler) override;

  void Start();
  void Stop();

 private:
  // ???
};

}  // namespace exe::runtime::multi_thread
