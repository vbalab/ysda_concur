# Профилирование на Linux

## Перед началом

Берегите логи установки до ее завершения и проверки инструментов.

## Шаг 0

Нам потребуется пересобрать докер-контейнер курса.

### Шаг 0.1

Если вы читаете эту инструкцию в IDE, то откройте ее в браузере ([ссылка](https://gitlab.com/Lipovsky/concurrency-course/-/blob/master/docs/profiling/linux.md))

**Закройте IDE до начала пересборки докер-контейнера**, чтобы (иметь шанс) не сломать её.

Если пересборка контейнера повлияет на корректность работы IDE, то повторите настройку последней с нуля (`docs/ide/`).

### Шаг 0.2

Узнайте версию ядра своей хост-системы при помощи следующей команды:

```bash
uname -r
```

Перед новой сборкой необходимо добавить capability в [`docker/docker-compose.yml`](/docker/docker-compose.yml):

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

### Шаг 0.3

Теперь вы готовы к пересборке докер-контейнера. 

Удалите старый контейнер (команда `docker/client/bin/remove`) и создайте его заново, как в начале курса.

## Шаг 1

`perf` – это утилита Linux, позволяющая получать подробную информацию об исполнении программы.

В этом шаге мы установим `perf` в докер-контейнере.

Зайдите в докер-контейнер как `root` пользователь (`docker/client/bin/root`).

Перейдите в корень репозитория курса:

```bash
cd /workspace/concurrency-course
```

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

- `flamegraph` – уже установленная в контейнер утилита. Генерирует SVG по сжатым данным

  ```bash
  flamegraph out.folded > flame.svg
  ```

- [Speedscope](https://www.speedscope.app) – веб-приложение для отрисовки flame graph'ов. Поддерживает как исходные, так и сжатые данные

- `perf script record flamegraph` – встроенная в `perf` команда. Генерирует HTML по исходным данным

## Советы

### Имена

При работе с `perf` и `stackcollapse-perf` данные переходят из одной формы в другую. Используйте следующие соглашения об именовании:
- `<filename>.raw` – результат `perf record`
- `<filename>.perf` – результат `perf script`
- `<filename>.folded` – результат `stackcollapse-perf`

## Полезные ссылки

- [Примеры использования `perf`](https://www.brendangregg.com/perf.html)
- [`perf` man pages](https://perfwiki.github.io/main/man-pages/)
- [Speedscope](https://www.speedscope.app)
- [Репозиторий FlameGraph](https://github.com/brendangregg/FlameGraph)

