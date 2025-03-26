# `Contract`
(или Rendezvous)

## Пререквизиты

- [future/std_like](/tasks/future/std_like)

---

Напишите wait-free реализацию асинхронного one-shot контракта.

## `Contract`

```cpp
void ContractExample() {
  // Вызов Contract<T>() создает пару (Future<T>, Promise<T>)
  auto [f, p] = future::Contract<int>();

  // Передаем Promise во владение потоку `producer`
  std::thread producer([p = std::move(p)] mutable {
    // Поток-producer _обязан_ выполнить Promise _ровно один раз_
    // Метод `Set` "потребляет" Promise, он определен для rvalue reference
    std::move(p).Set(7);
  });

  // Поток-consumer _обязан_ потребить фьючу (также _ровно один раз_)
  // Синхронно дожидаемся значения с помощью свободной функции future::Get
  int v = future::Get(std::move(f));
  
  fmt::println("v -> {}", v);
  
  producer.join();
}
```

### `Consume`

Функция `Get` реализуется через неблокирующую подписку на будущее значение (метод `Consume`):

```cpp
void ConsumeExample() {
  auto [f, p] = future::Contract<std::string>();

  // "Подписываемся" на f = потребляем Future
  std::move(f).Consume([](std::string message) {
    fmt::println("{}", message);
  });

  // Выполняем контракт (и в данном сценарии вызываем callback)
  std::move(p).Set("Hello");
}
``` 

## Задание

Реализуйте [`Contract<T>`](source/exe/future/contract.hpp)
