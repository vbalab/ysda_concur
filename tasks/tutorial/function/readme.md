# Unique Function

Реализуйте [`UniqueFunction`](source/unique_function.hpp) – контейнер для функции, стирающий ее тип.

Для простоты `UniqueFunction` будет поддерживать только функции без аргументов и возвращаемого значения.

## Пример

```cpp
void UniqueFunctionExample() {
  int x = 1;
  int y = 2;

  UniqueFunction f([x, y] {
    fmt::println("{}", x + y);
  });

  UniqueFunction g([x] {
    fmt::println("{}", x);
  });
  
  auto h = std::move(g);

  f();  // Печатает 3
  h();  // Печатает 1
}
```
