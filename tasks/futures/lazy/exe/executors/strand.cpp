#include <exe/executors/strand.hpp>

namespace exe::executors {

Strand::Strand(IExecutor& /*underlying*/) {
}

void Strand::Submit(TaskBase* /*task*/) {
  // Not implemented
}

}  // namespace exe::executors
