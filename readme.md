# Joke Translator Service v1.1

**Joke Translator Service** — это высокопроизводительный микросервис на C++, предназначенный для автоматического получения IT-юмора через **JokeAPI** и его мгновенного перевода на любой язык мира с использованием **MyMemory API**.

## Основные возможности
*   **Modular Architecture:** Четкое разделение на бизнес-логику (`JokeClient`, `Translator`) и инфраструктурный слой.
*   **Production Logging:** Использование `spdlog` с поддержкой уровней логирования и разделением потоков (`stdout` для данных, `stderr` для системных логов).
*   **Zero-Dependency Start:** Полная контейнеризация. Приложение готово к работе сразу после загрузки образа.
*   **Modern Build System:** Использование CMake Presets и менеджера пакетов vcpkg.

---

## Технологический стек
*   **Core:** C++17 (ISO Standard)
*   **Networking:** [CPR](https://github.com/libcpr/cpr) (C++ Requests)
*   **Serialization:** [nlohmann/json](https://github.com/nlohmann/json)
*   **Logging:** [spdlog](https://github.com/gabime/spdlog)
*   **DevOps:** Docker (Multi-stage build), vcpkg, CMake 3.19

---

## Таблица конфигурации приложения

Приложение настраивается исключительно через переменные окружения.

| Переменная    | Описание                                           | Допустимые значения                          | По умолчанию |
| ------------- | -------------------------------------------------- | -------------------------------------------- | ------------ |
| `TARGET_LANG` | Целевой язык для перевода шутки (ISO 639-1)        | `ru`, `en`, `de`, `fr`, `ja`, `it`           | `ru`         |
| `LOG_LEVEL`   | Уровень детализации системных логов в `stderr`     | `info`, `warn`, `error`, `critical`, `off`   | `info`       |

---

## Быстрый запуск (Docker)
Вы можете запустить сервис одной командой, передав настройки через переменные окружения:
```bash
docker run --rm \
  -e TARGET_LANG=ru \
  -e LOG_LEVEL=info \
  genghiam/joke-service:v1.1 > result.txt

```

## Запуск через cmake из проекта (требуется vcpkg, путь указан в CMakePresets.json)
```bash
cmake --preset default
cmake --build build
TARGET_LANG=ru \
    LOG_LEVEL=info \
    build/translator_app > result.txt

```

## Запуск через cmake из любого места, предварительно скопировав исполняемый файл в /usr/local/bin
```bash
# Внутри проекта 
cmake --preset default
sudo cmake --build build --target install
# Из любой директории
TARGET_LANG=ru LOG_LEVEL=info translator_app > result.txt

```

