# (Lazy) Future

## Пререквизиты

- [tasks/executors](/tasks/tasks/executors) + интрузивные задачи
- [futures/fun](/tasks/futures/fun)
- [tasks/scheduler](/tasks/tasks/scheduler) – рекомендуется

---

Напишите _ленивую_ реализацию функциональных фьюч, которая позволит стереть из исполнения избыточную синхронизацию и динамические аллокации, необходимые _энергичной_ реализации.

## Ленивая модель

Фьюча – это _thunk_.

_Thunk_ (далее – просто _санк_) – это объект, который представляет собой (в общем случае) отложенное вычисление.

В переложении на язык concurrency / модель фьюч под вычислением мы в общем случае понимаем некую асинхронную операцию.

Санк начинает вычисляться / асинхронная операция стартует только когда ее результат понадобился некоторому _потребителю_ (_consumer_).

Выполняясь, санк отправляет потребителю _output_ = _result_ + _context_.

### References

#### Haskell

- [Lazy evaluation](https://wiki.haskell.org/Lazy_evaluation)
- [Non-strict semantics](https://wiki.haskell.org/Non-strict_semantics)
- [Thunk](https://wiki.haskell.org/Thunk)
- [Performance & Strictness](https://wiki.haskell.org/Performance/Strictness)

### `futures/model`

- [`Context`](exe/futures/model/context.hpp)
- [`Output<T>`](exe/futures/model/output.hpp)
- [`IConsumer<T>`](exe/futures/model/consumer.hpp)
- [`Thunk`](exe/futures/model/thunk.hpp)
- [`SomeFuture` / `Future<T>`](exe/futures/types/naked.hpp)

### Терминаторы

В ленивой реализации в полной мере раскрывается линейность фьюч / требование завершать любую цепочку терминатором:

Терминатор – это шаг, на котором форсируется вычисление санка / запуск асинхронной операции.

Поэтому в ленивой реализации мы переименуем `exe/futures/terminate` в `exe/futures/run`.

### Рандеву

Запуск асинхронной операции упорядочивается с подпиской на результат этой операции, 
а значит рандеву между продьюсером и консьюмером больше не нужно!

Синхронизация во фьючах остается только там, где есть недетерминизм на уровне логики пользователя, 
т.е. в параллельных комбинаторах.

### Лайфтаймы

За время жизни санка отвечает код, который форсирует его вычисление, т.е. терминатор. 

Для синхронного терминатора (`Get` для потоков / `Await` для фьюч) достаточно
положить санк на стековый фрейм, таким образом, стираются динамические аллокации.

Для `Detach` нужно упаковать санк в самоутилизирующийся "контейнер" на куче.
   
### Примеры

#### `Submit`

```cpp
// Здесь f – thunk, представляющий запуск лямбды в пуле потоков
auto f = futures::Submit(pool, [] {
  return result::Ok(42);
});

// Текущий поток – это consumer

// <- Пока лямбда не была запланирована в пул потоков

// Поток-consumer форсирует вычисление thunk-а / лямбда пользователя отправляется в пул потоков
auto r = std::move(f) | futures::Get()
```

#### `FlatMap`

```cpp
auto f = futures::Submit(pool, [] { return result::Ok(7) }) 
    | futures::FlatMap([](int v) {
        return futures::Submit(pool, [v] {
          return result::Ok(v + 1);
        })
      })
    | futures::OrElse([](Error) {
        return result::Ok(42);
      });

// При исполнении этой цепочки не происходит
// 1) синхронизации (за исключением синхронизации в самом планировщике, а в хорошем планировщике ее тоже очень мало)
// 2) динамических аллокаций
auto r = std::move(f) | futures::Get();
```

## Комбинаторы

Ленивым фьючам потребуются новые комбинаторы:

---

### 👉  `Box`

Стирает конкретный тип санка до `BoxedFuture<T>`

```cpp
// Фьюча автоматически заворачивается в `Boxed`
futures::BoxedFuture<int> f = futures::Submit(pool, [] {
  return result::Ok(42);
}) | futures::Box();
```

Комбинатор `Box` опционален: любая голая фьюча должна упаковываться в `BoxedFuture` автоматически.

#### `BoxedFuture`

Типичное применение `BoxedFuture<T>` – асинхронные интерфейсы:

Пусть мы хотим написать интерфейс с асинхронным методом:

```cpp
struct IAsyncReader {
  virtual ~IAsyncReader() = default;
  
  virtual /* Future<size_t>? */ ReadSome(wheels::MutableMemView buffer) = 0;
};
```

Метод `ReadSome` должен возвращать конкретный тип, а не концепт, так что `Future<T>` в качестве возвращаемого значения мы не можем.

---

### 👉  `Start`

Трансформирует ленивую фьючу в энергичную, стартует асинхронную операцию.

```cpp
auto f = futures::Submit(pool, [] {
  return result::Ok(7);
}) | futures::Start();  // <- Отправляем задачу в пул потоков
```

#### Bang (!)

По аналогии с [bang patterns в Haskell](https://ghc.gitlab.haskell.org/ghc/doc/users_guide/exts/strict.html), поддержим для фьюч [оператор `!` (_bang_)](exe/futures/syntax/bang.hpp):

```cpp
// !f читается как bang f, означает f | Start()
auto f = !futures::Submit(pool, [] {
  return result::Ok(7);
});

f.IAmEager();  // Только у энергичных фьюч есть этот метод
```

---
