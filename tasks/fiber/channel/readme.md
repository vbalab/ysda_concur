# Каналы

## Пререквизиты

- [fiber/mutex](/tasks/fiber/mutex)

---

## Go

> _Do not communicate by sharing memory; instead, share memory by communicating._

[Go Concurrency Patterns](https://www.youtube.com/watch?v=f6kdp27TYZs) by Rob Pike (+ [слайды](https://go.dev/talks/2012/concurrency.slide#1))

## Канал

Канал – линия коммуникации, по которой файберы передают друг другу типизированные сообщения.

Операции:

- `void Send(T)` – отправить сообщение
- `T Receive()` – получить сообщение

Для простоты мы обойдемся без метода `Close`.

### Buffered

[A Tour of Go: Buffered Channels](https://go.dev/tour/concurrency/3)

[`BufferedChannel<T>`](source/exe/fiber/chan/buffered.hpp) – канал с буфером фиксированного размера.

Паттерн доступа – MPMC, порядок доставки сообщений – FIFO.

`Send` останавливает файбер если буфер канала заполнен, `Receive` – если буфер пуст.

#### Пример

```cpp
void BufferedChannelExample() {
  using namespace exe;
  
  runtime::MultiThread rt{4};
  rt.Start();
  
  thread::WaitGroup example;
  example.Add(1);
  
  fiber::Go(rt, [&example] {
    // Main
    
    fiber::BufferedChannel<int> messages{4};
    
    static constexpr int kPoisonPill = -1;
    
    fiber::WaitGroup wg;
    wg.Add(2);
    
    // Producer
    fiber::Go([&wg, messages] mutable {  // Захватываем канал по значению,
                                         // владение каналом – разделяемое
      for (int i = 0; i < 128; ++i) {
        messages.Send(i);
      }
      
      messages.Send(kPoisonPill);  // ~ Закрываем канал
      
      wg.Done();
    });
    
    // Consumer
    fiber::Go([&wg, messages] mutable {
      while (true) {
        int v = messages.Receive();
        if (v == kPoisonPill) {
          break;
        }
        fmt::println("Receive -> {}", v);
      }
      
      wg.Done();
    });
    
    wg.Wait();
    
    example.Done();
  });
  
  example.Wait();
  
  rt.Stop();
}
```

### `Rendezvous`

[A Tour of Go: (Rendezvous) Channels ](https://go.dev/tour/concurrency/2)

В [`RendezvousChannel`](source/exe/fiber/chan/rendezvous.hpp) нет внутреннего буфера для данных, продьюсер завершает вызов `Send` / консьюмер завершает вызов `Receive` когда состоялось рандеву с симметричной операцией.

Паттерн доступа – MPMC, порядок доставки сообщений – FIFO.

#### Пример

```cpp
void RendezvousChannelExample() {
  runtime::MultiThread rt{4};
  rt.Start();

  thread::WaitGroup example;
  example.Add(1);

  fiber::Go(rt, [&example] {
    // Main
    
    fiber::RendezvousChannel<int> messages;

    fiber::WaitGroup wg;
    wg.Add(2);
    
    // Producer
    fiber::Go([&wg, messages] mutable {
      messages.Send(7);  // Будет ждать Receive
      // Рандеву состоялось!
      
      wg.Done();
    });

    // Consumer
    fiber::Go([&wg, messages] mutable {
      auto v = messages.Receive();  // Будет ждать Send
      // Рандеву состоялось!
      
      fmt::println("Message = {}", v);

      wg.Done();
    });

    wg.Wait();

    example.Done();
  });

  example.Wait();

  rt.Stop();
}
```

## Задание

0) Посмотрите [Go Concurrency Patterns](https://www.youtube.com/watch?v=f6kdp27TYZs)
1) Реализуйте [`RendezvousChannel`](source/exe/fiber/chan/rendezvous.hpp)
2) Реализуйте [`BufferedChannel`](source/exe/fiber/chan/buffered.hpp)


## Реализация

### Синхронизация

Для синхронизации продьюсеров и консьюмеров используйте спинлок.

### Рандеву

Если в канале есть ждущие консьюмеры, то в `Send` передавайте сообщение консьюмеру напрямую, со стека на стек, минуя буфер канала.

### Аллокации

Методы `Send` / `Receive` не должны аллоцировать динамическую память:

- Для списка остановленных продьюсеров / консьюмеров используйте интрузивные списки
- Для буфера сообщений в `BufferedChannel` используйте циклический буфер
