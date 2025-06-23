#include "thread_pool.hpp"

namespace exe::runtime::multi_thread {

ThreadPool::ThreadPool(size_t /*num_threads*/) {
  // Not implemented
}

void ThreadPool::Start() {
  // Not implemented
}

ThreadPool::~ThreadPool() {
  // Not implemented
}

void ThreadPool::Submit(task::Task) {
  // Not implemented
}

ThreadPool* ThreadPool::Current() {
  return nullptr;  // Not implemented
}

void ThreadPool::Stop() {
  // Not implemented
}

}  // namespace exe::runtime::multi_thread
