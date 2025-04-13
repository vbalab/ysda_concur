# Интрузивные задачи

## Пререквизиты

- [runtime/timer](/tasks/runtime/timer) 
- [tutorial/function](/tasks/tutorial/function)
- [Рекомендуется] [fiber/mutex](/tasks/fiber/mutex)
- [Рекомендуется] [future/fun](/tasks/future/fun)

---

## Задачи

Пока планирование задачи в рантайм – это (в общем случае) динамическая аллокация контейнера для лямбды (назовем его _состоянием задачи_) внутри `fu2::unique_function`.

В рантайме объекты в памяти будут выложены так:

![Non-intrusive tasks](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/tasks/runtime/intrusive/non-intrusive-tasks.png)

### Файберы

При этом главным "пользователям" рантайма – stackful файберам – динамические аллокации при планировании задач не требуются, файберы могут управлять состоянием своих задач эффективнее.

Рассмотрим пример:

```cpp
fiber::Go(rt, [] {
  fiber::Yield();
}
```

В вызове `fiber::Yield()` в рантайм планируется служебная задача, в которой файбер возобновит исполнение корутины.

Пока эта задача не выполнится, сам файбер не может завершиться ⇒ разрушиться.

В общем случае: если задача файбера лежит в очереди планировщика, то этот файбер либо еще не стартовал, либо заморожен в **синхронном** системном вызове, а значит сам `Fiber` не может быть разрушен.

Из этого наблюдения следует, что сам файбер может быть состоянием задачи!

При этом вызов `fiber::Go(rt, [] { ... })` – не синхронный ⇒ в нем возникает динамическая аллокация.

## Интрузивные задачи

Мы избавимся от динамических аллокаций при планировании файберов, сделав задачи в рантайме _интрузивными_.

### `ITask`

Во-первых, спрячем состояние задачи (конкретный тип) от планировщика за интерфейсом `ITask`:

```cpp
// exe/runtime/task/task.hpp

namespace exe::runtime::task {

struct ITask {
  virtual void Run() noexcept = 0;  // Выполнить задачу

 protected:
  // Задачи не удаляются полиморфно (планировщиком)
  ~ITask() = default;
};

// ...

}  // namespace exe::runtime::task
```

#### Файберы

Класс `Fiber` может реализовать этот интерфейс и стать (повторяющейся) задачей для планировщика. Конкретный экземпляр `Fiber` – _состояние задачи_.

### `TaskBase`

Планировщикам нужно будет укладывать задачи в очереди, так что встроим в них (задачи) указатели:

```cpp
// exe/runtime/task/task.hpp

namespace exe::runtime::task {

// ...

struct TaskBase 
    : ITask,
      vvv::IntrusiveListNode<TaskBase> {
  //
};

}  // namespace exe::runtime::task
```

### `IScheduler`

Метод `Submit` у `IScheduler` будет получать задачу пользователя в виде `TaskBase*`:

```cpp
// exe/runtime/task/scheduler.hpp

namespace exe::runtime::task {

struct IScheduler {
  virtual ~IScheduler() = default;
  
  virtual void Submit(TaskBase* task) = 0;
};

}  // namespace exe::runtime::task
```

См. [`task::IScheduler`](source/exe/runtime/task/scheduler.hpp)

Таким образом, планировщик больше **не владеет** задачами!

Теперь ответственность за то, что состояние задачи не разрушится до завершения ее исполнения, лежит **на пользователе** планировщика!

### Примеры

#### Raw

```cpp
void IntrusiveTask() {
  using namespace exe;
  
  struct HelloTask final : runtime::task::TaskBase {
    void Run() noexcept override {
      fmt::println("Hello");
    }
  };
  
  // В этом примере нет динамических аллокаций памяти!
  
  runtime::ManualLoop loop;
  
  {
    // Аллоцируем задачу на стеке
    HelloTask hello{};
  
    // Отправляем интрузивную задачу напрямую:
    runtime::Tasks(loop).Submit(&hello);
    
    loop.RunTasks();
    // К этому моменту задача выполнилась 
  }
}
```

#### Файберы

```cpp
void YieldExample() {
  using namespace exe;
  
  // Единственные динамические аллокации в этом примере
  // - аллокации самих файберов в функции fiber::Go
  
  runtime::ManualLoop loop;
  
  for (size_t i = 0; i < 0; i < 4; ++i) {
    fiber::Go(loop, [] {
      for (size_t j = 0; j < 128; ++j) {
        fiber::Yield();  // Файберы перепланируются без аллокаций памяти
      }
    });
  }
  
  loop.RunTasks();
}
```

В памяти выстроится следующая конструкция:

![Intrusive fibers](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/tasks/runtime/intrusive/intrusive-fibers.png)

## Таймеры

Для таймеров можно провести аналогичные рассуждения.

Рассмотрим пример:

```cpp
fiber::Go(runtime, [] {
  fiber::SleepFor(1s);
});
```

В вызове `fiber::SleepFor(1s)` будет заведен таймер, но до запуска обработчика таймера сам системный вызов не завершится,
а значит динамическая аллокация для его обслуживания не требуется.

Так что таймеры тоже следует сделать интрузивными.

## Задание

1) Перепишите `MultiThread` и `Sandbox` через API с интрузивными задачами / таймерами
2) Сделайте файберы интрузивными задачами и избавьтесь от динамических аллокаций памяти при их планировании (`Go`, `Yield`)

### Замечания

#### Тесты

Тесты в этой задаче напрямую обращаются к планировщику задач, а значит лишают вас возможности
произвольно менять этот интерфейс.

Это ограничение – исключение и специфика тестов конкретной задачи. Можно полагаться на то, что в других 
задачах таких тестов не будет.
