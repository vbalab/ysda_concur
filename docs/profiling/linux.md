# Профилирование на Linux

## Шаг 0

Нам потребуется пересобрать докер-контейнер курса

**Важно:** обязательно закройте IDE до начала пересборки докер-контейнера, чтобы (иметь шанс) не сломать её. Если вы заметите странное поведение, то повторите настройку с нуля (`docs/ide/`).

Узнайте свою версию ядра при помощи следующей команды:

```bash
uname -r
```

Перед новой сборкой необходимо добавить capability в конфигурацию докер-контейнера:

- Если ваша версия ядра как минимум `v5.8`, то необходимо добавить capability `PERFMON`
- Если ваша версия ядра ниже, то необходимо добавить capability `SYS_ADMIN`

Получится что-то похожее:

```yaml
services:
  wrapper:
    cap_add:
      - SYS_PTRACE
      - PERFMON
```

После этого вы готовы к пересборке. Необходимо удалить старый докер-контейнер (`docker/client/bin/remove`) и произвести точно такую же сборку, как и в начале курса.

### Шаг 1

`perf` - это утилита Linux, позволяющая получать подробную информацию об исполнении программы.

В этом шаге мы установим `perf` внутрь докер-контейнера.

Зайдите в докер-контейнер как `root` пользователь (`docker/client/bin/root`).

Перейдите в корень репозитория курса.

Исполните следующую команду:

````bash
./docker/profililng/install_perf.sh
````

Когда команда отработает успешно, перезайдите в докер-контейнер как обычный пользователь (`docker/client/bin/login`).

Проверьте, что `perf` присутствует:

```bash
$ whereis perf
perf: /usr/local/bin/perf /usr/share/man/man1/perf.1.gz  # Должно присутствовать /usr/local/bin/perf
$ perf --version
perf version 6.15.rc2.g6fea5fabd332  # Версия может отличаться от примера
```

## Шаг 2

Мы будем визуализировать полученные данные как [flame graph'ы](https://www.brendangregg.com/FlameGraphs/cpuflamegraphs.html). Чтобы это сделать, нам потребуются инструменты из репозитория [FlameGraph](https://github.com/brendangregg/FlameGraph).

Зайдите в докер-контейнер как обычный пользователь (`docker/client/bin/login`).

Перейдите в корень репозитория курса.

Исполните следующую команду:

```bash
./docker/profiling/install_flamegraph.sh
```

Перезайдите в докер-контейнер (под тем же пользователем).

Проверьте, что следующая команда выводит хотя бы 1 путь:

```bash
whereis flamegraph
```

## Шаг 3

Изучите [пример профилирования](./linux_example.md).

## Шаг 4

Данные, полученные после `perf script`, представляют собой набор стеков исполнения, собранных в разные моменты времени.

Команда `stackcollapse-perf` позволяет сжать их воедино, что даёт общую картину для исполнения:

```bash
stackcollapse-perf out.perf > out.folded
```

Для визуализации можно использовать следующие инструменты:

- `flamegraph` - уже установленная в контейнер утилита. Генерирует SVG по сжатым данным

  ```bash
  flamegraph out.folded > flame.svg
  ```

- [Speedscope](https://www.speedscope.app) - веб-приложение для отрисовки flame graph'ов. Поддерживает как исходные, так и сжатые данные

- `perf script record flamegraph` - встроенная в `perf` команда. Генерирует HTML по исходным данным

## Советы

- При работе с `perf` и `stackcollapse-perf` данные переходят из одной формы в другую. Используйте следующие соглашения, чтобы понимать что к чему относится:
  - `<filename>.raw` - результат `perf record`
  - `<filename>.perf` - результат `perf script`
  - `<filename>.folded` - результат `stackcollapse-perf`

## Полезные ссылки

- [Примеры использования `perf`](https://www.brendangregg.com/perf.html)
- [`perf` man pages](https://perfwiki.github.io/main/man-pages/)
- [Speedscope](https://www.speedscope.app)
- [Репозиторий FlameGraph](https://github.com/brendangregg/FlameGraph)

