# Профилирование на MacOS

**Instruments** - это инструменты профилирования, являющийся частью [Xcode](https://developer.apple.com/xcode/) (среды разработки Apple).

**Замечание:** это руководство не подойдёт тем, кто использует докер-контейнер на MacOS: бинарные файлы, собранные в контейнере, зависят от библиотек, которых не будет в хост-системе. Если вы сможете найти способ для организации профилирования в такой ситуации, то, пожалуйста, сообщите об этом в чат поддержки.

### Шаг 0

Установите **Xcode** через **App Store**.

### Шаг 1

Откройте **Instruments** с помощью **Spotlight** (`Cmd + Space`) → введите `Instruments` → нажмите `Enter`.

### Шаг 2

Из `profiling templates` выберите `Time profiler`:

![Select Time Profiler](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/select_time_profiler.png)

### Шаг 3

Выберите исполняемый файл (`Target`) для профилирования:

![Open Targets Selector](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/open_targets_selector.png)

![Select Target](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/select_target.png)

![Open Time Profiler](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/open_time_profiler.png)

### Шаг 4

Соберите профиль:

![Start](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/start.png)

Перейдите к флеймграфу:

![Select Flamegraph](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/select_flamegraph.png)

### Шаг 5

Исследуйте!

![Investigate](https://gitlab.com/Lipovsky/concurrency-course-media/-/raw/main/profiling/macos/investigate.png)

