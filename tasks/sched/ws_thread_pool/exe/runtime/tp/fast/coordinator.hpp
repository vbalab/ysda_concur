#pragma once

#include <cstddef>

namespace exe::runtime::tp::fast {

class Coordinator {
 public:
  explicit Coordinator(size_t /*threads*/) {
    // Not implemented
  }

  void NotifyOnSubmit() {
    if (ShouldWakeWorker()) {
      WakeWorker();
    }
  }

  // ???

 private:
  bool ShouldWakeWorker() const;
  void WakeWorker();

 private:
  // ???
};

}  // namespace exe::runtime::tp::fast
