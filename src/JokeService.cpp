#include "JokeService.hpp"

#include <spdlog/spdlog.h>

#include <iostream>

#include "Config.hpp"

JokeService::JokeService(std::unique_ptr<IJokeProvider> client, std::unique_ptr<Translator> translator)
    : client_(std::move(client)), translator_(std::move(translator)) {}

void JokeService::runOnce() {
  try {
    // вызываем метод интерфейса для получения текста шутки
    std::string joke = client_->fetchJoke();

    std::cout << "\n--- ORIGINAL ---\n" << joke << "\n----------------\n\n";

    std::string lang = Config::GetTargetLanguage();
    std::string translated;

    // "Тихий отказ": если переводчик упал, показываем оригинал
    try {
      translated = translator_->translateText(joke, lang);
      std::cout << "--- TRANSLATED (" << lang << ") ---\n" << translated << "\n-------------------\n\n";
    } catch (const std::exception& e) {
      spdlog::warn("Translation failed (using original): {}", e.what());
      std::cout << "--- TRANSLATED (" << lang << ") is failed ---\n\n";
    }

  } catch (const std::exception& e) {
    spdlog::error("Service execution error: {}", e.what());
    throw;
  }
}
