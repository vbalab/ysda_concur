# Michael-Scott Queue

Реализуйте MPMC лок-фри очередь [Michael-Scott](https://google.com/).

## Управление памятью

Для управления памятью используйте [Hazard Pointers](https://habr.com/ru/articles/202190/).

Пример использования: [`LockFreeStack<T>`](lock_free_stack.hpp). 

## Задание

1) Реализуйте [лок-фри очередь Michael-Scott](lock_free_queue.hpp) без управления памятью (пайплайн [queue/lf.json](pipelines/queue/lf.json))
2) Реализуйте [hazard pointers](hazard.hpp) (пайплайн [stack/lf_mm.json](pipelines/stack/lf_mm.json))
3) Добавьте hazard pointers в очередь (пайплайн [queue/lf_mm.json](pipelines/queue/lf_mm.json))

## References

- [Схемы управления памятью для лок-фри структур данных](https://habr.com/ru/articles/202190/)

### Реализации HP

- [YT](https://github.com/ytsaurus/ytsaurus/blob/main/yt/yt/core/misc/hazard_ptr.h)
- [YDB](https://github.com/ydb-platform/ydb/blob/main/ydb/core/util/hazard.h)
