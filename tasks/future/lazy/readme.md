# (Lazy) Future

## Пререквизиты

- [future/fun](/tasks/future/fun)
- [runtime/intrusive](/tasks/runtime/intrusive)
- [runtime/run_loop](/tasks/runtime/run_loop)
- [рекомендуется] [runtime/ws_thread_pool](/tasks/runtime/ws_thread_pool)

---

В этой задаче мы напишем _ленивую_ (_lazy_) реализацию функциональных фьюч.

Ленивая реализация – это оптимизация: она избавит фьючи от лишней синхронизации / динамических аллокаций памяти / виртуальных вызовов, которые возникают в _энергичной_ (_eager_, _бодрой_, _жадной_) реализации.

Как и всякая оптимизация, ленивая реализация [сохранит поведение](https://en.wikipedia.org/wiki/Church%E2%80%93Rosser_theorem), но только для хорошо структурированных завершающихся программ, написанных в функциональном стиле.

## Пример

```cpp
// Здесь f – thunk, представляющий запуск лямбды в пуле потоков
future::Future<int> auto f = future::Run(rt, [] {
  return 7;
});

// <- Пока задача не была отправлена в рантайм

// Терминатор `Get` форсирует вычисление thunk-а / задача с лямбдой пользователя посылается в рантайм
auto v = future::Get(std::move(f));
fmt::println("v = {}", v);  // Печатает 7
```

## References

Сначала – полезная для понимания дизайна теория:

#### Haskell

- [A History of Haskell: being lazy with class](https://www.youtube.com/watch?v=06x8Wf2r2Mc) ([статья](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/history.pdf)) by [Simon Peyton Jones](https://en.wikipedia.org/wiki/Simon_Peyton_Jones)

##### Laziness

- [Lazy evaluation](https://wiki.haskell.org/Lazy_evaluation), [Thunk](https://wiki.haskell.org/Thunk)
- [The Incomplete Guide to Lazy Evaluation (in Haskell)](https://apfelmus.nfshost.com/articles/lazy-eval.html)

##### Semantics

- [Non-strict semantics](https://wiki.haskell.org/Non-strict_semantics)
- [Non-Strict Semantics of Haskell](https://apfelmus.nfshost.com/articles/non-strict-semantics.html)

#### λ-calculus
- [A Brief and Informal Introduction to the Lambda Calculus](https://www.cs.yale.edu/homes/hudak/CS201S08/lambda.pdf)
- [Church–Rosser theorem](https://en.wikipedia.org/wiki/Church%E2%80%93Rosser_theorem)

## Ленивые фьючи

### Ментальная модель

Фьюча – это _thunk_ (далее – просто _санк_, "замысел"), т.е. объект, который представляет еще не стартовавшую асинхронную операцию / будущее значение.

Санк _форсируется_ / асинхронная операция стартует только когда возникла _потребность_ (_demand_) в ее результате.

Потребность возникает когда поток / файбер / корутина хочет "развернуть" фьючу и получить настоящий результат.

Потребность представляется _продолжением_ (_continuation_). 

Продолжение – это объект, представляющий "хвост" вычисления (например, остановленный стек вызовов), для запуска которого требуется входное значение.

Форсирование санка – это:
1) _материализация_ (операция _materialize_) "замысла" в виде _вычисления_ (_computation_) и 
2) _запуск_ (операция _start_) вычисления:

При материализации _computation_ получает фиксированный адрес в памяти (_pinned_).

Материализованное вычисление можно стартовать только явно задав среду исполнения (рантайм).

С вычислением связано _мутабельное состояние_ (_mutable state_), в которое входит рантайм.

### Код

Все понятия модели явно [представлены](source/exe/future/model) в коде в виде [концептов](https://en.cppreference.com/w/cpp/language/constraints):

- [`Continuation<V>`](source/exe/future/model/cont.hpp)
- [`Thunk`](source/exe/future/model/thunk.hpp)
- [`Computation`](source/exe/future/model/comp.hpp)
- [`State`](source/exe/future/model/state.hpp)

### Фьючи

Теперь фьюча – не конкретный класс, а концепт [`SomeFuture`](source/exe/future/type/future.hpp) (синоним для [`Thunk`](source/exe/future/model/thunk.hpp)) + параметризованный `Future<T>`.

Планируя цепочку шагов с помощью комбинаторов, пользователь конструирует конкретную фьючу (санк):

```cpp
// В типе фьючи f закодированы все шаги вычисления: ~ Map<Map<Via<Just>>>
future::Future<int> auto f = future::Just()
    | future::Via(rt)
    | future::Map([](Unit) {
        return 1;
      })
    | future::Map([](int v) {
        return v + 2;
      });  
```

#### Fallible

Как и раньше, мы добавим `SomeTryFuture` + `TryFuture<T, E>` для сбойных операций.

### Терминаторы

В ленивой реализации раскрывается линейность фьюч / требование завершать каждую цепочку терминатором:

Терминатор – это шаг, на котором форсируется вычисление санка / запускается асинхронная операция.

Поэтому в ленивой реализации мы переименуем `exe/future/terminate` → `exe/future/run`.

### Оптимизации

#### Storage

**Интрузивность** в планировщиках позволяет пользователю (в данном контексте – фьючам) выбирать сторадж (стек или куча) для задачи (например, для `Spawn`).

**Лень** позволяет реализации фьюч отложить выбор стораджа для задачи до того момента, когда этот выбор можно будет сделать оптимально, т.е. до применения терминатора!

**Линейность** требует, чтобы этот терминатор непременно был в программе.

##### `Get`

Для синхронного терминатора (`Get` для потоков, `Await` для файберов и `co_await` для stackless корутин) достаточно
положить материализованное вычисление на стековый фрейм `Get` / `Await` / корутины. 

Таким образом, из исполнения стираются динамические аллокации памяти (причем без подсказок со стороны пользователя):

```cpp
// В этом сниппете нет динамических аллокаций памяти!

{
  auto f = future::Spawn(rt, [] {
    return 42;
  });

  auto v = future::Get(std::move(f));  // <- Разрушение состояния задачи упорядочено с ее завершением
}
```

#### Синхронизация

Запуск асинхронной операции выполняется после подписки на ее результат, 
а значит рандеву между продьюсером и консьюмером при последовательной композиции в ленивой реализации не требуется.

Таким образом, синхронизация в ленивой реализации фьюч остается **только** там, где есть недетерминизм на уровне логики пользователя:
- в параллельных комбинаторах,
- в асинхронных примитивах синхронизаци,
- в энергичных фьючах (см. `Start`).

#### Результат 

Мы получили **zero-cost** futures!

## Комбинаторы

Ленивым фьючам потребуются специальные комбинаторы:

---

### 👉 `Box`

Заголовок: [`combine/seq/box.hpp`](source/exe/future/combine/seq/box.hpp)

Стирает конкретный тип санка до `BoxedFuture<T>`.

Явно:

```cpp
future::BoxedFuture<int> f = future::Spawn(rt, [] { return 42; })
                                | future::Box();
```

Автоматически:

```cpp
// Auto-boxing
future::BoxedFuture<int> f = future::Value(7);
```

#### Интерфейсы

Боксинг необходим асинхронным интерфейсам:

```cpp
struct IAsyncReader {
  virtual ~IAsyncReader() = default;
  
  // Не можем использовать концепт Future<size_t>, должны указать конкретный тип
  virtual exe::future::BoxedFuture<exe::Result<size_t, IoError>> ReadSome(std::span<std::byte> buffer) = 0;
};
```

---

### 👉 `Start`

Заголовок: [`combine/seq/start.hpp`](source/exe/future/combine/seq/start.hpp)

Форсирует санк / трансформирует ленивую фьючу в энергичную / стартует асинхронную операцию.

```cpp
// f – энергичная фьюча
auto f = future::Just()
          | future::Map([](Unit) { return 7; }) 
          | future::Start(rt);  // <- Отправляем задачу в рантайм

// <- Задача уже запланирована в рантайм
```

Синоним: `future::Force`

Заданный рантайм наследуется далее.

Энергичная фьюча – это пусть и необычный, но thunk, и его можно строить дальше:

```cpp
// g – ленивая фьюча
auto g = std::move(f) 
          | future::Map([](int v) { return v + 1; });
```

---

### 👉 `Sequence`

Заголовок: [`combine/seq/sequence.hpp`](source/exe/future/combine/seq/sequence.hpp)

Последовательно выполняет две (в общем случае – серию) фьюч, возвращает результат последней.

```cpp
auto f = future::Sequence(
    future::Just() | future::After(1s), 
    future::Return(7));
```

#### `>>`

Заголовок: [`syntax/seq.hpp`](source/exe/future/syntax/seq.hpp)

Поддержим для `Sequence` специальный синтаксис:

```cpp
// Выполнить сначала f, затем g
auto h = std::move(f) >> std::move(g);
```

## Runtime

Ключевой инвариант: 

> код пользователя всегда запускается внутри рантайма

### Терминаторы

Ленивую фьючу (материализованное вычисление) можно стартовать только явно задав рантайм (см. контракт [`Computation`](source/exe/future/model/comp.hpp)).

#### 👉 `Get`

Заголовок: [`future/run/get.hpp`](source/exe/future/run/get.hpp)

Терминатор `Get` предоставляет фьюче рантайм по умолчанию, который задействует текущий поток: `runtime::RunLoop`.

```cpp
auto f = future::Just() 
          | future::Map([](Unit) { 
              fmt::println("Hello"); 
              return unit; 
            });

future::Get(std::move(f));  // Get "крутит" RunLoop::Run
                            // fmt::println исполняется в задаче внутри RunLoop
```

#### 👉 `Sandbox`

Заголовок: [`future/run/sandbox.hpp`](source/exe/future/run/sandbox.hpp)

Терминатор `Sandbox` выполняет фьючу в тестовом окружении `runtime::Sandbox`:

```cpp
auto f = future::Just() 
          | future::After(1s) 
          | future::Map([](Unit) {
              return 42;  
            });

auto v = future::Sandbox(std::move(f));  // 42
```

Синоним: `future::Test(SomeFuture)`

Цикл для `Sandbox` можно написать по-разному. Предлагается использовать следующую форму:

```cpp
// Внутри future::Sandbox

while (!sandbox.IsEmpty()) {
  sandbox.RunTasks();
  sandbox.AdvanceClockToNextDeadline();
}
```

### Propagation

Текущий рантайм должен автомагически передаваться во все запускаемые фьючи:

- в `Flatten`
- в `FlatMap`
- в `Sequence`

## References

- [Zero-cost futures in Rust](https://aturon.github.io/tech/2016/08/11/futures/), [Designing futures for Rust](https://aturon.github.io/tech/2016/09/07/futures-design/)
- [Senders (`std::execution`)](https://wg21.link/P2300)

---

## Задание

- Реализуйте `Ready` (`Value`, `Return`, `Just`)
- Реализуйте `Get`
- Реализуйте `Spawn`
- Реализуйте `Via`, `Map`, перепишите `Spawn`
- Реализуйте `After` 
- Реализуйте `Sandbox` (~ `Test`)
- Реализуйте `Flatten` и `FlatMap`
- Реализуйте `Sequence`
- Реализуйте `MapOk`, `AndThen` и `OrElse` для `TryFuture`
- Реализуйте `First` и `Both`
- Реализуйте `Box`, `Start`
- Реализуйте `Contract`
- (опционально) Реализуйте `FirstOk` и `BothOk`

### Дополнительно

#### `Materialize`

Избавьтесь от перемещений продолжений в `Materialize`.

#### Future-local / Mutable state 

Поддержите произвольный типизированный mutable state для пользователя.

#### Синхронизация

Реализуйте асинхронные примитивы синхронизации (`Event`, `Mutex`, `WaitGroup`),
которые можно использовать как со stackful файберами, так и со stackless корутинами.

### Замечания по реализации

- Маркируйте санки [`[[nodiscard]]`](https://en.cppreference.com/w/cpp/language/attributes/nodiscard)
- Запретите санкам копироваться

#### Типы

Для печати типов санков / вычислений используйте:

```cpp
template <typename T>
void PrintTypeOf(T&) {
  fmt::println("{}", __PRETTY_FUNCTION__);
}
```