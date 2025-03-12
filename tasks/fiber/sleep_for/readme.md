# SleepFor

## Пререквизиты

- [runtime/timer](/tasks/runtime/timer)

---

В этой задаче мы научим файберы спать 😴

## `MultiThread`

В многопоточном рантайме:

```cpp
void MultiThreadExample() {
  using namespace exe;
  
  runtime::MultiThread mt{4};
  mt.WithTimers()
    .Start();
  
  thread::WaitGroup wg;
  
  for (size_t i = 0; i < 128; ++i) {
    wg.Add(1);
    fiber::Go(mt, [&wg] {
      fiber::SleepFor(1s);
      wg.Done();
    });
  }
  
  wg.Wait();  // ~1s
  
  mt.Stop();
}
```

## `Sandbox`

В песочнице для тестирования:

```cpp
void SandboxExample() {
  using namespace exe;
  
  runtime::Sandbox sandbox;
  
  fiber::Go(sandbox, [] {
    bool flag = false;
    
    fiber::Go([&flag] {
      fiber::SleepFor(3s);
      flag = true;
    });
    
    while (!flag) {
      fmt::println("Waiting");
      fiber::Yield();
    }
    
    fmt::println("Done");
  });
  
  {
    // Run loop
    while (!sandbox.IsEmpty()) {
      sandbox.RunAtMostTasks(7);
      sandbox.AdvanceClockBy(1s);  // Tick
    }
  }
}
```

## Задание

0) Перенесите рантайм из задачи [`runtime/timer`](/tasks/runtime/timer)
1) Адаптируйте файберы к новому рантайму
2) Реализуйте [`fiber::SleepFor`](source/exe/fiber/sched/sleep_for.cpp).

## Реализация

### `SleepFor(0s)`

Вызов `SleepFor(0s)` должен запланировать таймер.
