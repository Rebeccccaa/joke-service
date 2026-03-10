#pragma once

#include <cpr/cpr.h>

#include <string>
#include <utility>  // Для std::move

class JokeClient {
 public:
  // Конструктор: инициализируем URL и таймаут
  explicit JokeClient(std::string url, cpr::Timeout timeout);

  // Метод, который вернет готовую строку с шуткой
  std::string fetchJoke() const;

 private:
  std::string url_;
  cpr::Timeout timeout_;
};
