# Каналы II 
(Fast & Scalable)

## Пререквизиты

- [fiber/channel](/tasks/fiber/channel)
- [runtime/ws_thread_pool](/tasks/runtime/ws_thread_pool)
- [gc/hazard_ptr](/tasks/gc/hazard_ptr)
- [gc/atomic_shared_ptr](/tasks/gc/atomic_shared_ptr)

---

Используя идеи из статьи [Fast and Scalable Channels in Kotlin Coroutines](https://arxiv.org/abs/2211.04986), реализуйте
быстрые и масштабируемые каналы без взаимного исключения на быстром пути.

![Rendezvous](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/tasks/fiber/channel_2/rendezvous.png)

Для управления памятью используйте любые известные вам методы.

Цель: 🏎️ **обогнать** (в разных сценариях) Go-like каналы на спинлоках.

## Реализации

- [kotlin.coroutines](https://github.com/Kotlin/kotlinx.coroutines/tree/master/kotlinx-coroutines-core/common/src/channels)
- [jox](https://github.com/softwaremill/jox/tree/main/channels/src/main/java/com/softwaremill/jox)

## Задание

0) Прочитайте [Fast and Scalable Channels in Kotlin Coroutines](https://arxiv.org/abs/2211.04986)
1) Реализуйте [`kotlin_like::RendezvousChannel`](source/exe/fiber/chan/kotlin_like/rendezvous.hpp)
2) Реализуйте [`kotlin_like::BufferedChannel`](source/exe/fiber/chan/kotlin_like/buffered.hpp)
3) [Бонусный уровень] Реализуйте (fast & scalable) [`Semaphore`](source/exe/fiber/sync/semaphore.hpp)

## Тестирование

### Размер сегмента

Для тестов установите маленький размер сегмента:

```cpp
static constexpr size_t kSegmentSize = twist::build::kTwisted ? 2 : /*Arbitrary*/ 128;
```
