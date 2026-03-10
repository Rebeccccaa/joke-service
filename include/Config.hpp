#pragma once

#include <cpr/cpr.h>

#include <string>

// Static Utility Class (Утилитный класс)
struct Config {
  // Удаляем возможность создать объект класса (нам он не нужен)
  Config() = delete;

  // Константы API
  static inline const std::string kJokeApiUrl = "https://v2.jokeapi.dev/joke/Programming?format=txt";
  static inline const std::string kTranslateApiUrl = "https://api.mymemory.translated.net";

  // Настройки сети
  static inline const cpr::Timeout kDefaultTimeout = cpr::Timeout{10000};

  // Метод для получения целевого языка из окружения
  static std::string GetTargetLanguage() {
    const char* env = std::getenv("TARGET_LANG");
    return (env != nullptr) ? env : "ru";
  }

  // Метод для получения уровня логов
  static std::string GetLogLevel() {
    const char* env = std::getenv("LOG_LEVEL");
    return (env != nullptr) ? env : "info";
  }
};
