#pragma once

#include <cstddef>

namespace exe::runtime::multi_thread::v2 {

class Coordinator {
 public:
  explicit Coordinator(size_t /*num_threads*/) {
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

}  // namespace exe::runtime::multi_thread::v2
