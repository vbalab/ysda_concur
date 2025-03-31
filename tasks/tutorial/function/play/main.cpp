#include "../source/unique_function.hpp"

#include <fmt/core.h>

int main() {
  int x = 1;
  int y = 2;

  UniqueFunction f([x, y] {
    fmt::println("{}", x + y);
  });

  UniqueFunction g([x] {
    fmt::println("{}", x);
  });

  auto h = std::move(g);

  f();
  h();

  return 0;
}
