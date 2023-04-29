# `EventCount`

## Пререквизиты

- [cond/condvar](/tasks/cond/condvar)

----

Реализуйте лок-фри [`Semaphore`](semaphore.hpp) с парковкой потоков.

Парковку потоков в семафоре реализуйте с помощью лок-фри кондвара – [`EventCount`](event_count.hpp).

Класс `EventCount` должен получиться универсальным (т.е. подходить произвольному лок-фри примитиву или структуре данных).

# References

- [Eventcounts](https://www.1024cores.net/home/lock-free-algorithms/eventcounts) by Dmitry Vyukov
- [`folly::EventCount`](https://github.com/facebook/folly/blob/main/folly/experimental/EventCount.h)
