# RunLoop

## Пререквизиты

- [runtime/intrusive](/tasks/runtime/intrusive)
- [fiber/mutex](/tasks/fiber/mutex) 
- [future/fun](/tasks/future/fun)

---

В этой задаче мы напишем служебный рантайм для `future::Get`:

```cpp
void GetExample() {
  auto f = future::Just() 
            | future::After(1s) 
            | future::Map([](Unit) {
                fmt::println("Hello");
                return unit;
              });
  
  future::Get(std::move(f));
  // <- Через 1s напечатано `Hello`
}
```

## `RunLoop`

`RunLoop` – рантайм.

Запускается вызовом `Run`.

Вызов `Run` – цикл, в котором выполняется вся работа (задачи, обработчики таймеров, IO, ...)

`RunLoop` не заводит дополнительных потоков, для выполнения задач (и вообще для всех предоставляемых сервисов)
он использует поток, в котором вызван `Run`.

Вызов `Run` на `RunLoop` возвращает управление когда выполнены два условия:
1) в рантайме закончилась работа,
2) был вызван метод `Stop`.

`Run` вызывается ровно один раз.

Задачи / таймеры / etc могут планироваться в `RunLoop` из произвольных потоков.

Метод `Stop` может быть вызван из произвольного потока.

После `Stop` пользователь не должен планировать в рантайм новую работу (UB).

### Пример

```cpp
void FiberExample() {
  runtime::RunLoop loop;
  
  fiber::Go(loop, [&] {
    for (size_t i = 0; i < 5; ++i) {
      fiber::SleepFor(1s);
    }
    loop.Stop();
  });
  
  loop.Run();
  // <- Прошло 5 (настоящих) секунд
}
```

## Задание

- Перенесите интрузивные `MultiThread` и `Sandbox`
- Перенесите реализацию файберов и примитивы синхронизации для них
- Реализуйте `RunLoop`

### Требования

- Интрузивность
- Реализация не должна запускать дополнительные потоки

## References

- [exec.run.loop](http://www.eel.is/c%2B%2Bdraft/exec.run.loop.general)