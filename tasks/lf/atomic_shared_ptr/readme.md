# `AtomicSharedPtr`

## Пререквизиты

- [lf/stack](/tasks/lf/stack)

----

В задаче [lf/stack](/tasks/lf/stack) подсчет ссылок был встроен прямо в реализацию лок-фри контейнера.

В этой задаче мы разделим реализацию лок-фри стека и механизм подсчета ссылок и получим универсальный механизм для управления памятью для лок-фри.

## `atomic_shared_ptr`

[`atomic_shared_ptr`](https://en.cppreference.com/w/cpp/experimental/atomic_shared_ptr) держит сильную ссылку на разделяемый объект и позволяет выполнять над ней стандартные атомарные операции: `store`, `load`, `compare_exchange_weak` и т.д.

Можно представлять, что `atomic_shared_ptr` – это `atomic<shared_ptr>`.

Атомарность операций в `atomic_shared_ptr` обеспечивается уже не на уровне процессора, а с помощью специального лок-фри алгоритма.

### References

- [Implementing a Lock-free `atomic_shared_ptr`](https://github.com/brycelelbach/cppnow_presentations_2016/blob/master/01_wednesday/implementing_a_lock_free_atomic_shared_ptr.pdf)
- [A Lock-Free Atomic Shared Pointer in Modern Cpp](https://www.youtube.com/watch?v=gTpubZ8N0no)
- [`folly::AtomicSharedPtr`](https://github.com/facebook/folly/blob/main/folly/concurrency/AtomicSharedPtr.h)
- [`atomic_shared_ptr`](https://github.com/anthonywilliams/atomic_shared_ptr) by Anthony Williams


## Задание

Вам дана [реализация лок-фри стека](lock_free_stack.hpp). Напишите для нее классы [`SharedPtr<T>` и `AtomicSharedPtr<T>`](shared_ptr.hpp).

Реализация `AtomicSharedPtr<T>` должна быть лок-фри.

Сравните накладные расходы на управление памятью в реализации стека с помощью `AtomicSharedPtr` и в реализации из [lf/stack](/tasks/lf/stack).
