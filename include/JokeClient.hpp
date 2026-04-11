#pragma once

#include <cpr/cpr.h>

#include <string>
#include <utility>  // std::move

#include "IJokeProvider.hpp"

class JokeClient : public IJokeProvider {
 public:
  explicit JokeClient(std::string url, cpr::Timeout timeout);

  std::string fetchJoke() const override;

 private:
  std::string url_;
  cpr::Timeout timeout_;
};
