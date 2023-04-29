# `EventCount`

## Пререквизиты

- [cond/condvar](/tasks/cond/condvar)

----

Реализуйте [лок-фри очередь](lock_free_queue.hpp) с парковкой потоков.

Парковку потоков реализуйте с помощью лок-фри кондвара – [`EventCount`](event_count.hpp).

Класс `EventCount` должен быть универсальным (т.е. подходить произвольной лок-фри структуре данных).

# References

- [Eventcounts](https://www.1024cores.net/home/lock-free-algorithms/eventcounts) by Dmitry Vyukov
- [`folly::EventCount`](https://github.com/facebook/folly/blob/main/folly/experimental/EventCount.h)
