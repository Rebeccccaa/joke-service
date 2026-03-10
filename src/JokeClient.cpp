#include "JokeClient.hpp"

#include <spdlog/spdlog.h>

#include <stdexcept>

JokeClient::JokeClient(std::string url, cpr::Timeout timeout) : url_(std::move(url)), timeout_(timeout) {}

std::string JokeClient::fetchJoke() const {
  // Получаем шутку
  spdlog::info("Fetching joke from JokeAPI...");  // Аналог: std::clog << "[INFO] Fetching joke..." << std::endl;
  cpr::Response r =
      cpr::Get(cpr::Url{url_}, timeout_);  // делаем запрос на сервер и заполняем объект r_joke класса cpr::Response

  // Ошибка сети (красный цвет в логах)
  if (r.error) {
    throw std::runtime_error("Network error: " + r.error.message);
  }

  if (r.status_code != 200) {
    throw std::runtime_error("API returned status code: " + std::to_string(r.status_code));
  }

  if (r.text.empty()) {
    throw std::runtime_error("Received empty joke body");
  }

  return r.text;
}
