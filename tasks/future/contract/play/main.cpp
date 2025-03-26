#include <exe/future/contract.hpp>
#include <exe/future/get.hpp>

#include <fmt/core.h>

#include <string>
#include <thread>

using namespace exe;  // NOLINT

void GetSetExample() {
  // Contract
  auto [f, p] = future::Contract<std::string>();

  // Producer
  std::thread producer([p = std::move(p)] mutable {
    std::move(p).Set("Hello");
  });

  // Consumer
  auto msg = future::Get(std::move(f));
  fmt::println("Message = {}", msg);

  producer.join();
}

void ConsumeExample() {
  auto [f, p] = future::Contract<std::string>();

  std::move(f).Consume([](std::string msg) {
    fmt::println("Message = {}", msg);
  });

  std::move(p).Set("Hello");
}

int main() {
  GetSetExample();
  ConsumeExample();

  return 0;
}
