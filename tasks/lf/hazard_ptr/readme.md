# Hazard Pointers

Реализуйте MPMC лок-фри очередь [Michael-Scott](https://www.cs.rochester.edu/~scott/papers/1996_PODC_queues.pdf).

Для управления памятью используйте [Hazard Pointers](https://www.cs.otago.ac.nz/cosc440/readings/hazard-pointers.pdf).

## Hazard Pointers

### References

- [Hazard Pointers: Safe Memory Reclamation for Lock-Free Objects](https://www.cs.otago.ac.nz/cosc440/readings/hazard-pointers.pdf)
- [Схемы управления памятью для лок-фри структур данных](https://habr.com/ru/articles/202190/)


### API

#### `Manager`

– сборщик мусора.

Методы:
- `static Manager* Get()` – получить доступ к глобальному экземпляру (синглтону) `Manager`
- `Mutator MakeMutator()` – построить _мутатор_ для выполнения операции над лок-фри контейнером 

#### `Mutator`

_Мутатором_ (_mutator_) в алгоритмах [garbage collection](https://gchandbook.org/) называют поток программы, который меняет ссылки в графе объектов.

С помощью `Mutator` поток в операции над лок-фри контейнером
- защищает объекты в памяти от удаления и
- планирует удаление объектов.

`Mutator` создается для каждого **вызова операции** над лок-фри контейнером. 

Число мутаторов в программе, таким образом, не превосходит число потоков; для каждого потока может существовать не более одного мутатора.

Методы:
- `ProtectedPtr<T> Protect(size_t index, atomic<T*>& ptr)` – прочитать указатель на объект из атомика `ptr` и защитить этот объект от удаления для последующих обращений к нему, используя тред-локальный `HazardPtr` с индексом `index`.
- `void Announce(size_t index, T* ptr)` – анонсировать обращение к объекту для других потоков через тред-локальный `HazardPtr` с индексом `index`
- `void Reset(size_t index)` – вручную сбросить `HazardPtr`
- `void Retire(T* ptr)` – добавить объект в локальную очередь на удаление (_retire list_)

#### `ProtectedPtr<T>`

Защищает объект от удаления, запланированного через `Mutator::Retire` из другого потока.

Объект `T`, на который указывает `ProtectedPtr`, защищен данным потоком от удаления до разрушения `ProtectedPtr` или до вызова на нем `Reset`.

#### Пример использования 

[`LockFreeStack<T>`](lock_free_stack.hpp)

```cpp
template <typename T>
std::optional<T> LockFreeStack<T>::TryPop() {
  // Получаем Mutator для работы с hazard pointers текущего потока
  auto mutator = hazard::Manager::Get()->MakeMutator();

  while (true) {
    // Читаем  указатель на узел из атомика и защищаем его (узел) от удаления
    hazard::ProtectedPtr<Node> curr_top = mutator.Protect(0, top_);
    // Узел, на который указывает curr_top будет защищен данным потоком
    // до разрушения ProtectedPtr или до вызова на нем Reset
    
    // У ProtectedPtr определен explicit operator bool
    if (!curr_top) {
      return std::nullopt;
    }

    Node* expected_top = curr_top.Get();  // Получаем сырой указатель
    if (top_.compare_exchange_weak(expected_top, curr_top->next)) {
      T value = std::move(curr_top->value);
      // Вызов Reset на ProtectedPtr снимает защиту на удаление узла
      // mutator.Retire(T*) планирует удаление узла
      mutator.Retire(curr_top.Reset());
      return value;
    }
  }
}
```

### Промышленные реализации

- [Folly](https://github.com/facebook/folly/blob/main/folly/synchronization/Hazptr.h)
- [YTsaurus](https://github.com/ytsaurus/ytsaurus/blob/main/yt/yt/core/misc/hazard_ptr.h)
- [YDB](https://github.com/ydb-platform/ydb/blob/main/ydb/core/util/hazard.h)

### Требования к реализации

- Ограниченный расход памяти
- Гарантия прогресса – lock-free
- На быстром пути – wait-free и атомарные операции `load` / `store`

## Задание

1) Реализуйте [лок-фри очередь Michael-Scott](lock_free_queue.hpp) без управления памятью (тесты [queue/lf.json](pipelines/queue/lf.json))
2) Реализуйте [hazard pointers](hazard/) (тесты [stack.json](pipelines/stack.json))
3) Добавьте hazard pointers в очередь MS (тесты [queue/lf_mm.json](pipelines/queue/lf_mm.json))
