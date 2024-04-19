#pragma once

#include <function2/function2.hpp>

namespace hazard {

using Deleter = fu2::function_view<void(void*)>;

struct RetiredPtr {
  void* ptr;
  Deleter deleter;
};

template <typename T>
RetiredPtr Retired(T* /*ptr*/) {
  // Not implemented
}

}  // namespace hazard
