#pragma once

#include "mutator.hpp"

namespace gc::hazard {

class Collector {
  friend class Mutator;

 public:
  static Collector& Instance();

  ~Collector();

  Mutator* GetMutator();

 private:
  //
};

}  // namespace gc::hazard
