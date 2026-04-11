#pragma once
#include <string>

// интерфейс
class IJokeProvider {
 public:
  virtual ~IJokeProvider() = default;

  // запрещаем копирование и перемещение интерфейса
  IJokeProvider(const IJokeProvider&) = delete;
  IJokeProvider& operator=(const IJokeProvider&) = delete;
  IJokeProvider(IJokeProvider&&) = delete;
  IJokeProvider& operator=(IJokeProvider&&) = delete;

  // метод для получения текста шутки
  virtual std::string fetchJoke() const = 0;
};
