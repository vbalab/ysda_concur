#pragma once

#include "hazard_ptr.hpp"
#include "retired_ptr.hpp"

#include <array>

namespace hazard {

static constexpr size_t kMaxHazardPtrs = 4;  // Arbitrary

struct ThreadState {
  std::array<HazardPtr, kMaxHazardPtrs> hazard_ptrs;
  // ???
};

}  // namespace hazard
