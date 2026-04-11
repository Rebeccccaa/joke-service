#pragma once
#include <string>

// интерфейс
class IJokeProvider {
 public:
  // виртуальный деструктор для корректного удаления наследников
  virtual ~IJokeProvider() = default;

  // ядро интерфейса
  virtual std::string fetchJoke() const = 0;

 protected:
  IJokeProvider() = default;

  // запрещаем копирование и перемещение
  IJokeProvider(const IJokeProvider&) = delete;
  IJokeProvider& operator=(const IJokeProvider&) = delete;
  IJokeProvider(IJokeProvider&&) = delete;
  IJokeProvider& operator=(IJokeProvider&&) = delete;
};