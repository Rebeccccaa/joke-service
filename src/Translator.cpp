#include "Translator.hpp"

#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

Translator::Translator(std::string url, cpr::Timeout timeout) : url_(std::move(url)), timeout_(timeout) {}

std::string Translator::translateText(const std::string& text, const std::string& target_lang) const {
  if (text.empty()) return "";

  // создание пары перевода откуда|куда
  std::string lang_pair = "en|" + target_lang;

  // перевод
  spdlog::info("Translating joke to {}...",
               target_lang);  // аналог: std::clog << "[INFO] Translating to " << target << std::endl;
  cpr::Response r = cpr::Get(cpr::Url{url_}, cpr::Parameters{{"q", text}, {"langpair", lang_pair}},
                             timeout_);  // аналогичный запрос первому, только с параметрами

  // ошибка сети
  if (r.error) {
    throw std::runtime_error("Translation network error: " + r.error.message);
  }

  // обработка ошибки получения запроса
  if (r.status_code != 200) {
    throw std::runtime_error("Translation API returned code: " + std::to_string(r.status_code));
  }

  try {
    // получаем json текст с сервера
    json data = json::parse(r.text);

    // проверяем лежит ли готовый переведенный текст по пути data["responseData"]["translatedText"]
    if (data.contains("responseData") && data["responseData"].contains("translatedText")) {
      spdlog::info("Translation successful");  // Аналог: std::clog << "[INFO] Success" << std::endl;
      // возвращаем перевод
      return data["responseData"]["translatedText"].get<std::string>();
    } else {
      // Критическая ошибка не найден ["responseData"]["translatedText"] вjson инъекции
      throw std::runtime_error("Invalid JSON structure from MyMemory API");
    }
  } catch (const json::exception& e) {
    throw std::runtime_error("JSON error: " + std::string(e.what()));
  }
}
