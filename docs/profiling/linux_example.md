# Пример профилирования с `perf`

Пусть имеется `main.cpp` со следующим содержанием:

```cpp
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

std::uint64_t CalculateSumSlowly() {
  std::uint64_t result = 0;
  for (int i = 1; i <= 100'000'000; ++i) {
    result += i;
  }
  return result;
}

void ShuffleRandomArray() {
  std::vector<int> vec;
  for (int i = 0; i < 2'435'123; ++i) {
    vec.push_back(std::rand());
  }
  for (int i = 0; i < 20; ++i) {
    std::shuffle(vec.begin(), vec.end(), std::mt19937());
  }
}

void Work() {
  ShuffleRandomArray();
  std::cout << CalculateSumSlowly() << std::endl;
}

int main() {
  for (int i = 0; i < 10; ++i) {
    std::cout << "Iteration:" << i << " ";
    Work();
  }
  return 0;
}
```

Скомпилируем его с дебаг-символами:

```bash
clang++-19 -g -O3 -o workload.out ./main.cpp
```

Запустим полученный бинарный файл `workload.out` с помощью `perf`:

```bash
perf record -F 99 -g --call-graph dwarf,30000 -o workload.raw -- ./workload.out
```

После завершения исполнения, мы получаем от `perf` сырые данные в файле `workload.raw`. Чтобы их расшифровать, снова воспользуемся `perf`:

```bash
perf script -i workload.raw > workload.perf
```

Полученные данные уже можно использовать для визуализации.

