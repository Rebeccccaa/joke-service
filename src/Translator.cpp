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
    // Парсим ответ сервера
    auto data = json::parse(r.text);

    // Извлекаем перевод. Метод .at() выбросит исключение, если путь не найден.
    std::string translated = data.at("responseData").at("translatedText").get<std::string>();

    spdlog::info("Translation successful");
    return translated;

  } catch (const json::parse_error& e) {
    // Ошибка самого синтаксиса JSON
    throw std::runtime_error("JSON parse error: пришел битый текст. " + std::string(e.what()));
  } catch (const json::out_of_range& e) {
    // Ошибка структуры
    throw std::runtime_error("Ключи responseData или translatedText отсутствуют");
  } catch (const std::exception& e) {
    // любая другая непредвиденная ошибка
    throw std::runtime_error("непредвиденная JSON std::exception ошибка: " + std::string(e.what()));
  } catch (...) {
    // ловит вообще всё int, char, неизвестные типы
    throw std::runtime_error("Uнеизвестная критическая ошибка JSON, вернувшая не std::exception");
  }
}