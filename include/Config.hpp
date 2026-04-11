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

  /**
   * @brief Проверяет, включен ли локальный режим (без интернета).
   * Переменная окружения: USE_LOCAL (1 или true для включения)
   */
  static bool IsLocalMode() {
    const char* env = std::getenv("USE_LOCAL");
    if (env == nullptr) {
      return false;  // Если переменной нет — всегда онлайн-режим
    }
    std::string val = env;
    // Только если явно написано "1" или "true"
    return (val == "1" || val == "true");
  }

  /**
   * @brief Получает целевой язык из окружения. По умолчанию: ru
   */
  static std::string GetTargetLanguage() {
    const char* env = std::getenv("TARGET_LANG");
    return (env != nullptr) ? env : "ru";
  }

  /**
   * @brief Получает уровень логирования из окружения. По умолчанию: info
   */
  static std::string GetLogLevel() {
    const char* env = std::getenv("LOG_LEVEL");
    return (env != nullptr) ? env : "info";
  }
};