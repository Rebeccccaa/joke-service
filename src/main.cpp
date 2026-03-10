#include <spdlog/spdlog.h>

#include <iostream>

#include "Config.hpp"
#include "JokeClient.hpp"
#include "LoggerConfig.hpp"
#include "Translator.hpp"

int main() {
  // 1. Инициализация инфраструктуры
  logger::Initialize(Config::GetLogLevel());

  // 2. Инициализация клиентов (все настройки берем из Config)
  JokeClient joke_client(Config::kJokeApiUrl, Config::kDefaultTimeout);
  Translator translator(Config::kTranslateApiUrl, Config::kDefaultTimeout);

  try {
    spdlog::info("Application started");

    std::string joke = joke_client.fetchJoke();
    std::cout << "--- ORIGINAL ---\n" << joke << "\n----------------\n\n";

    std::string lang = Config::GetTargetLanguage();
    std::string translated = translator.translateText(joke, lang);

    std::cout << "--- TRANSLATED (" << lang << ") ---\n" << translated << "\n-------------------\n\n";

    spdlog::info("Application finished successfully");
  } catch (const std::exception& e) {
    spdlog::error("Fatal error: {}", e.what());
    return 1;
  }

  return 0;
}
