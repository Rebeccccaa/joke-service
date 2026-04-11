#pragma once
#include <random>
#include <vector>

#include "IJokeProvider.hpp"

class LocalJokeProvider : public IJokeProvider {
 public:
  std::string fetchJoke() const override {
    // набор фиксированных шуток
    static const std::vector<std::string> local_jokes = {
        "Why do programmers prefer dark mode? Because light attracts bugs.",
        "There are only 10 kinds of people: those who understand binary, and those who don't.",
        "A SQL query walks into a bar, walks up to two tables, and asks... 'Can I join you?'"};

    // случайный выбор из списка
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, local_jokes.size() - 1);

    return local_jokes[dis(gen)];
  }
};
