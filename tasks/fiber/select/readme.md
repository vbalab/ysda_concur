# Select

## Пререквизиты

- [fiber/channel](/tasks/fiber/select)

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

// Отправляемое в ys значение
Y y = /* ... */;

// s – std::variant<X, Unit>
auto s = fiber::Select(
            xs.ReceiveClause(), 
            ys.SendClause(y));
```

Операция `Select` получает набор операций над каналами и останавливает файбер
до выполнения одной (первой доступной) из них.

Операции, которые подаются на вход `Select`, строятся самими каналами
с помощью методов `SendClause` и `ReceiveClause`.

Хотя бы один канал в `Select` должен быть валиден (`IsValid`).

`Select` выполняет **ровно одну** операцию из набора.

`Select` возвращает `std::variant` с альтернативой для каждого входа: `T` для `ReceiveClause` и `Unit` для `SendClause`.

Каждый вход для `Select` должен быть отдельным каналом.

См. [Playground](play/main.cpp)

### Variadic

Для простоты мы зафиксируем число альтернатив, которые поддерживает `Select` – 2.

(Продвинутый уровень) Поддержите произвольное количество альтернатив.

### Комбинации

Операция `Select` должна поддерживать произвольную комбинацию операций:

- _Receive_ x _Receive_
- _Receive_ x _Send_
- _Send_ x _Send_

Операция `Select` должна поддерживать произвольную комбинацию каналов (сейчас – `Rendezvous` и `Buffered`)

Вместе с `Select` пользователь может выполнять `Send` и `Receive` напрямую над каналами.

### Fairness

Реализация `Select` должна быть честной: ни одна из альтернатив не должна бесконечно голодать в пользу другой.

### `SendClause`

В отличие от операции `Send`, в которую пользователь передает сообщение в виде значения (`T`), `SendClause` получает **ссылку** на значение (`T&`)

Если `Select` выполнил `SendClause`, то значение будет перемещено в канал / получателю.

Если `Select` выбрал другую альтернативу, то значение должно остаться нетронутым.

Тип возвращаемого значения для `SendClause` – `Unit`.

## Задание

Реализуйте [`Select`](source/exe/fiber/chan/select.hpp).
