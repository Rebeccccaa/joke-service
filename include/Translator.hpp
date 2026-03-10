#pragma once

#include <cpr/cpr.h>

#include <string>
#include <utility>

class Translator {
 public:
  explicit Translator(std::string url, cpr::Timeout timeout);
  std::string translateText(const std::string& text, const std::string& target_lang) const;

 private:
  std::string url_;
  cpr::Timeout timeout_;
};