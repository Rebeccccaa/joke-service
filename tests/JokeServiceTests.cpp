#include <gtest/gtest.h>

#include <memory>

#include "IJokeProvider.hpp"
#include "JokeService.hpp"
#include "Translator.hpp"

// 1. Создаем Fake-провайдер для тестов
class FakeJokeProvider : public IJokeProvider {
 public:
  std::string fetchJoke() const override { return "Stub joke from fake provider"; }
};

// 2. Тестируем, что сервис не падает при работе
TEST(JokeServiceTest, RunOnceExecuteWithoutCrashing) {
  auto fake_provider = std::make_unique<FakeJokeProvider>();
  // Переводчик пока оставим реальный (в идеале его тоже надо "фейковать")
  auto translator = std::make_unique<Translator>("https://translated.net", cpr::Timeout{1000});

  JokeService service(std::move(fake_provider), std::move(translator));

  // Проверяем, что выполнение метода не вызывает исключений
  EXPECT_NO_THROW({ service.runOnce(); });
}
