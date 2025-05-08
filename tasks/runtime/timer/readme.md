# Таймеры

## Пререквизиты

- [runtime/manual_loop](/tasks/runtime/manual_loop)

В этой задаче мы поддержим в рантайме таймеры.

### `timer::IScheduler`

Добавим в рантайм новый тип планировщика – планировщик таймеров:

```cpp
// exe/runtime/timer/scheduler.hpp

namespace exe::runtime::timer {

struct IScheduler {
  // Запланировать запуск обработчика _по крайней мере_ через время delay
  virtual void Set(Duration delay, Handler handler) = 0;
  
 protected:
  ~IScheduler() = default; 
};

}  // namespace exe::runtime::timer
```

где
- `Duration` = `std::chrono::microseconds`
- `Handler` = `task::Task`

Обязанность планировщика: 

> выполнить обработчик `handler` через время (**по крайней мере**) `delay`.

## Runtime

С появлением второго планировщика мы явно выделим в `exe`  _среду исполнения_ или просто _рантайм_ (_runtime_).

Рантайм – это набор _сервисов_.

Сейчас у нас есть два сервиса:
- планировщик задач и 
- (новый) планировщик таймеров.

Мы напишем две реализации рантайма:

### `MultiThread`

Заголовок: [`exe/runtime/multi_thread.hpp`](source/exe/runtime/multi_thread/runtime.hpp)

`MultiThread` – многопоточный рантайм с заданным числом потоков-воркеров.

(продолжение линии `ThreadPool`)

```cpp
void MultiThreadExample() {
  using namespace exe;
  
  // Задаем число потоков-воркеров для исполнения задач
  runtime::MultiThread mt{4};
  mt.WithTimers()  // Явно включаем поддержку таймеров
    .Start();
  
  thread::WaitGroup wg;
  
  {
    // Планируем задачу
    wg.Add(1);
    runtime::SubmitTask(mt, [&] {
      assert(mt.Here());  // Проверяем, что находимся в потоке рантайма
      wg.Done();
    });
    wg.Wait();
  }
  
  {
    wg.Add(1);
    // Устанавливаем таймер
    runtime::SetTimer(mt, 1s, [&] {
      assert(mt.Here()); // Обработчик исполняется в одном из 4х потоков-воркеров
      wg.Done();
    });
    wg.Wait();  // Ждем ~1s
  }
  
  mt.Stop();
}
```

#### `WithTimers`

Мы сделаем планирование таймеров в `MultiThread` опциональным.

Если поддержка таймеров явно не включена, то рантайм не должен заводить новые потоки
и тратить дополнительные ресурсы на обслуживание таймеров.

#### `Here`

Для тестирования нам понадобится метод `Here`, который проверяет, что вызывающий
код исполняется как задача в потоке пула данного рантайма.

### `Sandbox`

Заголовок: [`exe/runtime/sandbox.hpp`](source/exe/runtime/sandbox/runtime.hpp)

`Sandbox` – рантайм для детерминированного тестирования с ручным управлением (исполнением задач, событиями):

```cpp
void SandboxExample() {
  using namespace exe;
  
  runtime::Sandbox sandbox;
  
  runtime::SetTimer(sandbox, 1s, [] {
    fmt::println("Alarm");
  });
  
  // Внутри Sandbox виртуальное время!
  sandbox.AdvanceClockBy(1s);
  // <- Теперь обработчик таймера лежит в очереди на исполнение
  sandbox.RunNextTask();  // Выполняем обработчик
  // <- На экране напечатано `Alarm`
  
  assert(sandbox.IsEmpty());
}
```

#### `AdvanceClock`

К уже существующим методам для запуска задач мы добавим:

- `size_t AdvanceClockBy(Duration delta)` – переводит часы (виртуальное время `Sandbox`) на `delta` вперед
- `size_t AdvanceClockToNextDeadline()` – переводит часы на ближайший дедлайн таймера

Методы не запускают обработчики таймеров, а лишь перекладывают их в очередь готовых выполниться задач.

Методы возвращают число готовых таймеров.

#### `IsEmpty`

Метод возвращает `true` когда в `Sandbox` не осталось ни задач, ни таймеров. 

#### Run Loop

Теперь можно писать циклы для моделирования исполнения:

```cpp
while (!sandbox.IsEmpty()) {
  sandbox.RunTasks();
  sandbox.AdvanceClockToNextDeadline();
}
```

Методы `Sandbox` позволяет собрать ad hoc цикл для конкретного тестового сценария.

### `View`

Для пользователя рантайм выглядит как набор сервисов – [`runtime::View`](source/exe/runtime/view.hpp):

```cpp
// exe/runtime/view.hpp

namespace exe::runtime {

using View = std::tuple<
    task::IScheduler*,
    timer::IScheduler*
    /*, новые сервисы */
    >;

}  // namespace exe::runtime
```

Сигнатура `fiber::Go` будет выглядеть так:

```cpp
// exe/fiber/sched/go.hpp

namespace exe::fiber {

void fiber::Go(runtime::View rt, Body user);

}  // namespace exe::fiber
```

#### Геттеры

Для обращения к конкретному сервису нужно воспользоваться геттером:

```cpp
// Из exe/runtime/view/tasks.hpp

runtime::Tasks(rt).Submit([] { /* ... */ });
```

- [`runtime::Tasks`](source/exe/runtime/view/tasks.hpp)
- [`runtime::Timers`](source/exe/runtime/view/timers.hpp)

## Задание

0) Продлите `ThreadPool` до `MultiThread`, `ManualLoop` до `Sandbox`
1) Поддержите таймеры в `Sandbox`
2) Поддержите таймеры в `MultiThread`
3) ([следующая задача](/tasks/fiber/sleep_for)) Реализуйте `fiber::SleepFor`

## Реализация

### `MultiThread`

#### Точность таймеров

Чем ближе к дедлайну срабатывает таймер – тем лучше, но реализация может позволить себе разумную неточность.

Таймеры в рантайме – это таймауты на уровне пользователя, высокая точность им
не требуется.

Предлагаемый параметр: `50us`

#### Обработчики

Обработчики таймеров должны выполняться параллельно в потоках-воркерах. 

#### Twist

Работа со временем должна быть аннотирована для Twist.

Вам доступны:

- часы из `twist::ed::std::chrono::`
- `wait_for` / `wait_until` у `twist::ed::std::condition_variable`
- `sleep_for` из `twist::ed::std::this_thread::`
- `WaitTimed` из `twist::ed::futex`

#### Лок-фри `TimerThread`

(продвинутый уровень)

Сразу несколько потоков могут добавлять таймеры в очередь `TimerThread` (`Set`), но разбирать эту очередь будет только один поток.

Воспользуйтесь этим наблюдением и напишите лок-фри реализацию `Set` без использования взаимного исключения.