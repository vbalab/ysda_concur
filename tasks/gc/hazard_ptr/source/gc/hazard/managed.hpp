#pragma once

#include <concepts>

namespace gc::hazard {

template <typename T>
struct Managed {
  // Not implemented
};

template <typename T>
concept IsManaged = std::derived_from<T, Managed<T>>;

}  // namespace gc::hazard
