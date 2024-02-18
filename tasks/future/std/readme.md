# (std-like) Future

## Пререквизиты

- [sched/thread_pool](/tasks/sched/thread_pool)

---

В этой задаче мы напишем первые (наивные) фьючи для пула потоков, взяв за образец [`std::future`](https://en.cppreference.com/w/cpp/thread/future).

## Future ← Promise

Пара (`Future<T>`, `Promise<T>`) образует одноразовый канал для возврата результата из асинхронной операции.

Результат – значение типа `T` или исключение.

С каналом работают два потока:
- _Producer_ – поток, выполняющий асинхронную операцию
- _Consumer_ – поток, запускающий асинхронную операцию и потребляющий ее результат

Producer и consumer – это _роли_ потоков, один поток может совмещать разные роли (работая с разными каналами).

Канал – одноразовый, передать можно только один результат.

`Promise<T>` – конец канала для записи, предоставляет producer-у два метода:
- `SetValue` для передачи значения и
- `SetException` для передачи исключения (в виде [`std::exception_ptr`](https://en.cppreference.com/w/cpp/error/exception_ptr)).

`Future<T>` – конец канала для чтения, предоставляет consumer-у единственный метод `Get`, который блокирует поток до тех пор, пока через `Promise` не будет отправлен результат.  

Пара (`Future`, `Promise`) образует _контракт_: producer обязан выполнить его, отправив consumer-у либо значение, либо возникшую при выполнении операции значения ошибку.

### Пример

```cpp
ThreadPool pool{/*threads=*/4};
pool.Start();

// Создаем "канал" / "контракт"
Promise<int> p;
auto f = p.MakeFuture();

pool.Submit([p = std::move(p)]() mutable {
  std::this_thread::sleep_for(3s);  // <-- Выполняем полезную работу
  p.SetValue(42);  // <-- "Возвращаем" значение, исполняем контракт
});

int v = f.Get();  // <-- Дожидаемся значения
fmt::println("v = {}", v);

pool.Stop();
```

### Lifetimes 

Асинхронность приводит к несогласованности лайфтаймов:

- Consumer может не дожидаться значения на `Future`, вообще не вызывать метод `Get`. Так что `Future` может быть разрушена до того, как producer отправит результат через `Promise`.

- Producer может отправить результат и разрушить `Promise` до того, как consumer вызовет `Get` на `Future`.

### Unit

Для `T` = `void` шаблон `std::future` имеет специализацию:
- метод `get` у `std::future<void>` не возвращает значения,
- симметрично, метод `set_value` у `std::promise<void>` не принимает аргументов.

Мы не будем вслед за `std::future` поддерживать такую нерегулярность API и договоримся использовать для операций, не возвращающих значения, тип `T` = [`std::monostate`](https://en.cppreference.com/w/cpp/utility/variant/monostate) (_unit_-тип, тип с единственным значением).

## Указания по реализации

Используйте `tl::expected<T, E>`: 

- https://github.com/TartanLlama/expected
- [Документация](https://tl.tartanllama.xyz/en/latest/api/expected.html)

В этой задаче вы можете создавать новые файлы в директории `exe`.
