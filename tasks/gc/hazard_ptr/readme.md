# Hazard Pointers

Реализуйте MPMC лок-фри очередь Майкла-Скотта:

- [Simple, Fast, and Practical Non-Blocking and Blocking Concurrent Queue Algorithms](https://www.cs.rochester.edu/~scott/papers/1996_PODC_queues.pdf)
- [Lock-free структуры данных. Очередной трактат](https://habr.com/ru/articles/219201/)

Для управления памятью используйте [Hazard Pointers](https://www.cs.otago.ac.nz/cosc440/readings/hazard-pointers.pdf).

## Hazard Pointers

### References

- [Hazard Pointers: Safe Memory Reclamation for Lock-Free Objects](https://www.cs.otago.ac.nz/cosc440/readings/hazard-pointers.pdf)
- [Схемы управления памятью для лок-фри структур данных](https://habr.com/ru/articles/202190/)

### Промышленные реализации

- [Folly](https://github.com/facebook/folly/blob/main/folly/synchronization/Hazptr.h)
- [YTsaurus](https://github.com/ytsaurus/ytsaurus/blob/main/yt/yt/core/misc/hazard_ptr.h)
- [YDB](https://github.com/ydb-platform/ydb/blob/main/ydb/core/util/hazard.h)


### Дизайн

#### `Collector`

– сборщик мусора.

Заголовок: [`gc/hazard/collector.hpp`](source/gc/hazard/collector.hpp)

Методы:
- `static Collector& Instance()` – получить доступ к глобальному экземпляру (синглтону) `Collector`
- `Mutator* GetMutator()` – получить _мутатор_ текущего потока для работы с объектами в памяти 

#### `Mutator`

Заголовок: [`gc/hazard/mutator.hpp`](source/gc/hazard/mutator.hpp)

_Мутатором_ (_mutator_) в алгоритмах [garbage collection](https://gchandbook.org/) называют поток программы, который меняет ссылки в графе объектов.

С помощью экземпляра `Mutator` поток
- защищает объекты в памяти от удаления и
- планирует удаление объектов.

Мутатор владеет ([статическим](source/gc/hazard/limits.hpp)) массивом HP (которые представлены в виде структур [`PtrRecord`](source/gc/hazard/record.hpp)).

Мутаторы поддерживаются сборщиком мусора, для каждого потока создается отдельный `Mutator`. 

Пользователь получает доступ к текущему мутатору с помощью метода `GetMutator` у `Collector` (или свободной функции `GetMutator`)

Методы:
 
- `PtrOwner GetHazardPtr(size_t index)` – получить HP (`PtrRecord`) в виде `PtrOwner` с заданным индексом
- `void Retire(T* obj)` – запланировать объект `obj` на удаление

(Как можно заметить, `Mutator` – еще один планировщик!)

#### `PtrRecord`

Заголовок: [`gc/hazard/record.hpp`](source/gc/hazard/record.hpp)

Hazard pointer.

Пользователь получает доступ к HP через `Mutator` в виде `PtrOwner`.

#### `PtrOwner`

Заголовок: [`gc/hazard/owner.hpp`](source/gc/hazard/owner.hpp)

`PtrOwner` – (тред-локальный) HP, находящийся во владении текущей операции.

Методы:
- `T* Protect(atomic<T*>& atomic_ptr)` – **атомарно** 
  - прочитать указатель на объект из `atomic_ptr` пользователя и 
  - защитить этот объект от удаления через данный HP
- `void Set(T* ptr)` – анонсировать обращение к объекту для других потоков через данный HP 
- `void Reset()` – вручную сбросить HP
- `PtrResetGuard ScopedReset()` – построить RAII guard для автоматического сброса данного HP при выходе из скоупа

Объект, ссылка на который получена через `Protect`, защищен от удаления до разрушения `PtrOwner` или до вызова на нем `Reset`.

#### `Managed<T>`

Заголовок: [`gc/hazard/managed.hpp`](source/gc/hazard/managed.hpp)

Объекты, которые поддерживают защиту / удаление с помощью механизма HP, должны наследоваться от базы `Managed<T>`:

```cpp
struct Widget : gc::hazard::Managed<Widget> {
  //
};
```

#### Пример использования 

[`LockFreeStack<T>`](source/lock_free_stack.hpp)

```cpp
template <typename T>
std::optional<T> LockFreeStack<T>::TryPop() {
  // Получаем Mutator текущего потока для защиты и удаления узлов
  auto* mutator = gc::hazard::GetMutator();

  while (true) {
    // Получаем HP (PtrRecord) в виде PtrOwner который будет защищать прочитанную вершину стека
    auto top_guard = mutator->GetHazardPtr(/*index=*/0);
    // При выходе из скоупа PtrOwner в деструкторе 1) сбросит HP и 2) отдаст HP мутатору
    
    // _Атомарно_ 1) читаем указатель на узел-вершину стека и
    // 2) защищаем этот узел от удаления с помощью публикации в HP
    Node* curr_top = top_guard.Protect(top_);

    if (curr_top == nullptr) {
      return std::nullopt;
    }

    if (top_.compare_exchange_weak(curr_top, curr_top->next)) {
      T value = std::move(curr_top->value);
      mutator->Retire(curr_top);  // Планируем удаление извлеченного узла
      return value;
    }
  }
}
```

#### Ограничения

Реализация может статически ограничить число HP для каждого потока. Сколько указателей требуется для поддержки стека и очереди?

Реализация должна поддерживать произвольное количество потоков.

#### Динамические HP

(Продвинутый уровень)

Метод `PtrOwner GetHazardPtr(size_t index)` подразумевает статический набор HP (`kNumHazardPtrsPerThread`) для каждого потока-мутатора.

Поддержите возможность создавать HP динамически.

На смену `GetHazardPtr` у мутатора придет `PtrOwner AcquireHazardPtr()` – аллоцировать HP для текущей операции

В деструкторе `PtrOwner` будет освобождать (`Release`) HP (`PtrRecord`) для других операций и других мутаторов.

#### `Mutator`

Нужно ли вводить в API сборщика мусора потоки в виде сущности `Mutator`?

### Требования к реализации HP

- Поддержка произвольного количество потоков
- Ограниченный расход памяти
- Гарантия прогресса – lock-free
- На быстром пути – только операции `load` / `store`

## Задание

1) Реализуйте [лок-фри очередь MS](source/lock_free_queue.hpp) с неограниченным потреблением памяти (тесты [queue/lf.json](pipelines/queue/lf.json))
2) Реализуйте [HP](source/gc/hazard/) (тесты [stack.json](pipelines/stack.json))
3) Добавьте HP в очередь MS (тесты [queue/lf_gc.json](pipelines/queue/lf_gc.json))
4) [Продвинутый уровень] Поддержите динамический набор HP
5) Изучите `memory_order` промышленных реализаций
6) Подумайте над интеграцией вашего сборщика мусора в (шардированный) рантайм
