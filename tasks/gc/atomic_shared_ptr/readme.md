# `AtomicSharedPtr`

## Пререквизиты

- [рекомендуется] [gc/hazard_ptr](/tasks/gc/hazard_ptr)

----

В этой задаче мы реализуем универсальный механизм подсчета ссылок, подходящий для произвольной лок-фри структуры данных.

Вам дана [реализация лок-фри стека](source/lock_free_stack.hpp). Напишите для нее классы [`SharedPtr<T>` и `AtomicSharedPtr<T>`](source/memory/shared_ptr.hpp).

## `AtomicSharedPtr`

[`AtomicSharedPtr<T>`](source/memory/shared_ptr.hpp) держит сильную ссылку (`SharedPtr<T>`) на разделяемый объект и позволяет выполнять над ней стандартные атомарные операции: `Store`, `Load`, `CompareExchangeWeak` и т.д.

Можно представлять, что `AtomicSharedPtr<T>` – это `atomic<SharedPtr<T>>`.

Атомарность операций в `AtomicSharedPtr<T>` обеспечивается уже не на уровне процессора, а с помощью специального лок-фри алгоритма.

### References

- [`std::atomic_shared_ptr`](https://en.cppreference.com/w/cpp/experimental/atomic_shared_ptr)

#### Talks

- [Implementing a Lock-free `atomic_shared_ptr`](https://github.com/brycelelbach/cppnow_presentations_2016/blob/master/01_wednesday/implementing_a_lock_free_atomic_shared_ptr.pdf)
- [A Lock-Free Atomic Shared Pointer in Modern Cpp](https://www.youtube.com/watch?v=gTpubZ8N0no)
- [Lock-free Atomic Shared Pointers Without a Split Reference Count? It Can Be Done!](https://www.youtube.com/watch?v=lNPZV9Iqo3U)

#### Реализации

- [`AtomicSharedPtr`](https://github.com/facebook/folly/blob/main/folly/concurrency/AtomicSharedPtr.h) из [Folly](https://github.com/facebook/folly)
- [`TAtomicPtr`](https://github.com/ytsaurus/ytsaurus/blob/main/yt/yt/core/misc/atomic_ptr.h) из [YTsaurus](https://github.com/ytsaurus/ytsaurus)
- [`atomic_shared_ptr`](https://github.com/anthonywilliams/atomic_shared_ptr) by Anthony Williams


## Задание

Напишите [`SharedPtr<T>` и `AtomicSharedPtr<T>`](source/memory/shared_ptr.hpp).

Реализация `AtomicSharedPtr<T>` должна быть
- лок-фри (?)
- устойчивой к переполнению счетчика в указателях.
