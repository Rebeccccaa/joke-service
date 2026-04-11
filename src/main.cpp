#include <spdlog/spdlog.h>

#include <iostream>

#include "Config.hpp"
#include "JokeClient.hpp"
#include "JokeService.hpp"
#include "LocalJokeProvider.hpp"
#include "LogUtils.hpp"
#include "Translator.hpp"

int main() {
  // инициализация инфраструктуры (логирование)
  logger::Initialize(Config::GetLogLevel());

  // инициализация клиентов (все настройки берем из Config)
  // ВАРИАНТ А: Работаем через интернет (JokeAPI)
  // auto provider = std::make_shared<JokeClient>(Config::kJokeApiUrl, Config::kDefaultTimeout);

  // ВАРИАНТ Б: Работаем локально (без интернета)
  // auto provider = std::make_shared<LocalJokeProvider>();

  // используем интерфейс для того, чтобы JokeService мог принимать любого его наследника в качестве параметра, будь то
  // онлайн ресурс или же локально вшитый текст
  std::unique_ptr<IJokeProvider> provider;

  // в зависимости от значения переменной окружения (локально ли мы работаем с начальным текстом или же берем его с
  // ресурса), инициализируем (присваиваем) указатель с помощью make_shared
  if (Config::IsLocalMode()) {
    spdlog::info("Starting in LOCAL mode (offline jokes)");
    provider = std::make_unique<LocalJokeProvider>();
  } else {
    spdlog::info("Starting in ONLINE mode (JokeAPI)");
    provider = std::make_unique<JokeClient>(Config::kJokeApiUrl, Config::kDefaultTimeout);
  }

  // подключаем сервис перевода
  auto translator = std::make_unique<Translator>(Config::kTranslateApiUrl, Config::kDefaultTimeout);

  // создаем объект, который будет служить сердцем проекта
  JokeService service(std::move(provider), std::move(translator));

  try {
    // запускаем процесс получения шутки его перевода и вывод
    service.runOnce();
  } catch (const std::exception& e) {
    spdlog::critical("Application failed: {}", e.what());
    return 1;
  }

  return 0;
}