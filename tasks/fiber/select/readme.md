# Select

## Пререквизиты

- [fiber/channel](/tasks/fiber/select)
- [рекомендуется] [runtime/ws_thread_pool](/tasks/runtime/ws_thread_pool)

---

## `Select`

В этой задаче мы поддержим мультиплексирование для каналов.

### Golang

- [A Tour of Go: Select](https://go.dev/tour/concurrency/5)
- [Go By Example: Select](https://gobyexample.com/select)
- [Go Concurrency Patterns](https://go.dev/talks/2012/concurrency.slide#1)

### API

```cpp
// Пусть xs – fiber::RendezvousChannel<X>
//       ys - fiber::BufferedChannel<Y>

// Сообщение, которое хотим отправить в ys
Y y = /* ... */;

// s – std::variant<X, Unit>
auto s = fiber::Select(
            xs.ReceiveClause(), 
            ys.SendClause(y));  // по ссылке (Y&)
```

Операция `Select` получает на вход набор операций над отдельными каналами, ждет (если это нужно) и выполняет первую доступную операцию из набора, возвращает результат этой операции.

Входы (операции) для `Select` строятся с помощью специальных методов каналов:
- `SendClause` для отправки сообщения и 
- `ReceiveClause` для получения сообщения ([Clause](https://en.wikipedia.org/wiki/Clause_(logic))).

Входы для `Select` должны относиться к разным каналам.

Хотя бы один канал на входе `Select` должен быть валиден (`IsValid`).

`Select` выполняет **ровно одну** операцию из набора.

`Select` возвращает `std::variant` с альтернативой для каждого входа:
- `T` для `ReceiveClause` и 
- `Unit` для `SendClause`.

См. примеры в [Playground](play/main.cpp)

### Variadic

Для простоты зафиксируем число альтернатив, которые поддерживает `Select` – 2.

(Опционально) Поддержите произвольное количество альтернатив.

### Комбинации

Операция `Select` должна поддерживать произвольную комбинацию типов операций:

- `ReceiveClause` × `ReceiveClause`
- `ReceiveClause` × `SendClause` (в любом порядке)
- `SendClause` × `SendClause`

Операция `Select` должна поддерживать произвольную комбинацию типов каналов (сейчас – `RendezvousChannel` × `BufferedChannel`)

Вместе с `Select` пользователь может выполнять `Send` и `Receive` напрямую над каналами.

### Fairness

Реализация `Select` должна быть честной: ни одна из альтернатив не должна бесконечно голодать в пользу другой.

### `SendClause`

В отличие от операции `Send`, в которую пользователь передает сообщение по значению (`T`), `SendClause` получает **ссылку** на сообщение (`T&`)

Если `Select` выполнил `SendClause`, то сообщение было перемещено в канал / получателю.

Если `Select` выбрал другую альтернативу, то сообщение должно остаться нетронутым.

## Задание

1) Реализуйте [`Select`](source/exe/fiber/chan/select.hpp)
2) Изучите [реализацию](https://go.dev/src/runtime/select.go) `select` в Golang

### Требования

#### Аллокации

Реализация `Select` не должна выполнять динамических аллокаций памяти.

### Тестирование

Реализуйте fault injection на уровне планирования задач в work-stealing пуле потоков и убедитесь, что `Select` выдерживает тестирование с ним.
