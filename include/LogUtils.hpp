#pragma once

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <memory>
#include <string>

namespace logger {
inline void Initialize(const std::string& level) {
  try {
    // проверяем, не инициализирован ли уже логгер (защита от повторного вызова)
    if (spdlog::get("global")) {
      return;
    }

    // тспользуем удобную функцию-помощник из файла
    // spdlog::stderr_color_mt создаст нужный sink (ansi или win) и обернет его в логгер
    auto logger = spdlog::stderr_color_mt("global");

    // регистрируем его как дефолтный
    spdlog::set_default_logger(logger);

    // настраиваем уровень и формат
    spdlog::set_level(spdlog::level::from_str(level));
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S] [%^%l%$] %v");

    spdlog::info("Logging system initialized (Level: {})", level);
  } catch (const spdlog::spdlog_ex& ex) {
    // если что-то пошло не так, выводим ошибку через printf
    printf("Log initialization failed: %s\n", ex.what());
  }
}
}  // namespace logger
