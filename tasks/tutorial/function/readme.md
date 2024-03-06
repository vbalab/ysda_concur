# Function

Реализуйте [`Function`](function.hpp) – контейнер для функций.

Для простоты `Function` будет поддерживать только функции без аргументов и возвращаемого значения.

```cpp
int x = 1;
int y = 2;

Function f([x, y] {
  fmt::println("{}", x + y);
});

Function g([x] {
  fmt::println("{}", x);
});

f();  // Печатает 3
g();  // Печатает 1
```
