# SpinLock

В этой задаче мы узнаем из чего сделаны [атомики](https://en.cppreference.com/w/cpp/atomic/atomic).

Вам дана [реализация простейшего Test-and-Set спинлока](spinlock.hpp), которая использует крафтовый [`Atomic`](atomic.hpp).

Но этому атомику не хватает реализации атомарных операций – `AtomicLoad`, `AtomicStore` и `AtomicExchange`.

Семантика этих операций такая же, как у `load`, `store` и `exchange` в [`std::atomic_int64_t`]((https://en.cppreference.com/w/cpp/atomic/atomic)).

Реализуйте их!

А заодно заполните реализацию метода `TryLock` у спинлока.

## Asm

Реализовать атомики непосредственно на языке C++ невозможно, придется писать код на ассемблере. Реализация получится платформо-зависимой, в нашем случае это x86-64 + Linux.

Заготовки для функций вы найдете в файле [atomic.S](atomic.S).

## Memory Ordering

Обратите внимание: у методов [`std::atomic`](https://en.cppreference.com/w/cpp/atomic/atomic) из стандартной библиотеки есть дополнительный параметр: [`std::memory_order`](https://en.cppreference.com/w/cpp/atomic/memory_order).

В операцию `store` корректно передавать лишь некоторые из его значений, а именно: `relaxed`, `release` и `seq_cst`.

Каждому из этих значений в общем случае может соответствовать собственная реализация метода `store`.

### Вопросы

- `store` для какого `std::memory_order` вы реализовали в функции `AtomicStore`?
- А какая версия нужна спинлоку?

## Полезные ссылки

- [System V AMD64 ABI](https://en.wikipedia.org/wiki/X86_calling_conventions#System_V_AMD64_ABI)
- [Introduction to X86-64 Assembly for Compiler Writers](https://web.archive.org/web/20160714182232/https://www3.nd.edu/~dthain/courses/cse40243/fall2015/intel-intro.html)  
- https://godbolt.org/ + обязательно установите флаг `-O2`.
