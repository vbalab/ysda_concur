# Каналы

## Пререквизиты

- [fiber/mutex](/tasks/fiber/mutex)

## Go Proverb

> _Do not communicate by sharing memory; instead, share memory by communicating._

[Share Memory By Communicating](https://go.dev/blog/codelab-share)

## Канал

Канал – примитив коммуникации, с помощью которого файберы могут передавать данные друг другу.

### Buffered

[A Tour of Go / Buffered Channels](https://go.dev/tour/concurrency/3)

[`BufferedChannel<T>`](exe/fiber/sync/channel/buffered.hpp) – MPMC канал с буфером фиксированного размера.

Метод `Send` останавливает файбер если буфер канала заполнен, метод `Recv` – если пуст.

Чтобы упростить сигнатуры методов, мы обойдемся без метода `Close`. 

#### Пример

```cpp
void ChannelExample() {
  using namespace exe;
  
  sched::ThreadPool pool{4};
  pool.Start();
  
  thread::WaitGroup wg;
  
  wg.Add(2);
  
  fiber::BufferedChannel<int> messages{4};

  // Захватываем канал по значению, владение каналом – разделяемое
  fiber::Go(pool, [&wg, messages] mutable {
    // Producer
    for (int i = 0; i < 128; ++i) {
      messages.Send(i);
    }
    
    // Отправляем poison pill
    messages.Send(-1);
    
    wg.Done();
  });  

  fiber::Go(pool, [&wg, messages] mutable {
    // Consumer
    while (true) {
      int v = messages.Recv();
      if (v == -1) {
        break;  // Poison pill
      }
      fmt::println("Recv -> {}", v);
    }
    
    wg.Done();
  });

  wg.Wait();
  
  pool.Stop();
}
```

## Реализация

### Синхронизация

Для синхронизации продьюсеров и консьюмеров используйте спинлок (так делают в Golang). Лок-фри реализация не требуется.

### Рандеву

Если в канале есть ждущие консьюмеры, то в `Send` передавайте сообщение консьюмеру напрямую, со стека на стек, минуя буфер канала.

### Аллокации

Методы `Send` / `Recv` не должны выполнять динамических аллокаций памяти:

- Для списка остановленных продьюсеров / консьюмеров используйте интрузивные списки
- (Опционально) Для буфера сообщений используйте циклический буфер
