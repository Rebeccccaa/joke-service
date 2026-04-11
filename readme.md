# Joke Translator Service

Современный микросервис на **C++20**, предназначенный для получения случайных программных шуток через внешнее REST API с последующим автоматическим переводом на выбранный язык.  
Проект демонстрирует применение современных инженерных практик: **Dependency Inversion Principle (DIP)**, манифестное управление зависимостями через **vcpkg**, контейнеризацию и покрытие бизнес-логики unit-тестами.

---

## Технологический стек и библиотеки

| Библиотека | Назначение | Ключевые возможности |
|---|---|---|
| **CPR** | HTTP-клиент | `cpr::Get`, `cpr::Parameters`, `cpr::Timeout` |
| **nlohmann/json** | Парсинг JSON | `json::parse`, `data.at().get<std::string>()` |
| **spdlog** | Логирование | `spdlog::info`, `spdlog::warn`, `stderr_color_sink` |
| **Google Test** | Unit-тестирование | `TEST()`, `EXPECT_NO_THROW()`, `gtest_main` |

---

## Архитектура и структура проекта

### Описание компонентов

- **IJokeProvider.hpp** — интерфейс (абстрактный класс), определяющий контракт для получения шуток
- **JokeClient** — сетевая реализация провайдера, взаимодействующая с внешним Joke API
- **LocalJokeProvider** — локальная mock-реализация для офлайн-режима и тестирования
- **Translator** — модуль взаимодействия с API перевода, включающий JSON parsing и graceful fallback
- **JokeService** — основной orchestrator-сервис, использующий Dependency Injection для связи источника шуток и переводчика
- **LogUtils.hpp** — header-only утилита для конфигурации вывода логов в `stderr`

### Файлы сборки и инфраструктуры

- **vcpkg.json** — манифест зависимостей с автоматической установкой нужных библиотек
- **CMakeLists.txt** — сценарий сборки, разделяющий проект на библиотеку логики (`joke_logic`) и исполняемые файлы
- **CMakePresets.json** — конфигурация путей к `vcpkg`, стандарту C++20 и режимам сборки
- **Dockerfile** — multi-stage сборка на базе Ubuntu 24.04, оптимизированная под минимальный runtime image
- **docker-compose.yml** — быстрый orchestration-сценарий запуска через Docker Compose

---

## Конфигурация (Environment Variables)

| Переменная | Назначение | Значение по умолчанию |
|---|---|---|
| `TARGET_LANG` | Целевой язык перевода (`ru`, `en`, `de`) | `ru` |
| `USE_LOCAL` | Использовать локальные встроенные шутки (`1`) или REST API (`0`) | `0` |
| `LOG_LEVEL` | Уровень детализации логирования (`debug`, `info`, `warn`, `error`) | `info` |

---

## Инструкции по запуску

### Ручной запуск (Modern CMake)

Требуется установленный **vcpkg** и заданная переменная окружения `VCPKG_ROOT`.

```bash
cmake --preset default
cmake --build build
TARGET_LANG=ru USE_LOCAL=0 LOG_LEVEL=debug build/translator_app > result.txt
```

### Запуск через Docker Compose

```bash
docker compose up --build
```

---

## Управление выводом и логами

Проект разделяет потоки вывода:

- **stderr** — системные логи и диагностическая информация
- **stdout** — только итоговый текст шутки

```bash
./build/translator_app > result.txt
./build/translator_app >> history.txt
```

---

## Тестирование (Unit Tests)

Для проверки стабильности и бизнес-логики используется **Google Test**.

```bash
cd build
ctest --output-on-failure
```

---

## Используемые протоколы и внешние API

### JokeAPI
- **Endpoint:** `https://v2.jokeapi.dev/joke/Programming?format=txt`
- **Протокол:** HTTP GET
- **Формат:** JSON

### MyMemory Translation API
- **Endpoint:** `https://api.mymemory.translated.net/get?q=test+text&langpair=en%7Cru`
- **Протокол:** HTTP GET
- **Формат:** JSON
- **Параметры:** `q`, `langpair`

---

## Ключевые инженерные практики

- **Rule of Zero** — безопасное управление ресурсами через `std::unique_ptr`
- **Dependency Inversion Principle (DIP)** — слабая связанность между модулями
- **Graceful Degradation** — при недоступности сервиса перевода возвращается оригинальный текст
- **Testability-first design** — архитектура, ориентированная на unit-тестирование

---

## Практическая ценность проекта

Проект представляет собой готовый архитектурный шаблон для построения **C++ микросервисов** с REST API integration, JSON processing, containerized deployment и unit testing.