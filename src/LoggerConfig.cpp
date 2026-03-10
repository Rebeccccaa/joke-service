#include "LoggerConfig.hpp"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <memory>

void logger::Initialize(const std::string& level) {
  auto console_sink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>();
  console_sink->set_color_mode(spdlog::color_mode::always);

  auto default_logger = std::make_shared<spdlog::logger>("terminal", console_sink);
  spdlog::set_default_logger(default_logger);
  spdlog::set_pattern("[%n] [%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");

  // Устанавливаем уровень из переданной строки info/warn/error/critical/off
  spdlog::set_level(spdlog::level::from_str(level));
}
