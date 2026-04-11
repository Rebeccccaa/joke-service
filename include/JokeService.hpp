#pragma once

#include <memory>
#include <string>

#include "IJokeProvider.hpp"
#include "Translator.hpp"

// получить шутку -> перевести -> вывести.

class JokeService {
 public:
  // поле клиента может принимать любого наследника интерфейса
  JokeService(std::unique_ptr<IJokeProvider> client, std::unique_ptr<Translator> translator);

  ~JokeService() = default;  // деструктор не нужен, есть unique_ptr

  // запрещаем копирование
  JokeService(const JokeService&) = delete;
  JokeService& operator=(const JokeService&) = delete;

  // разрешаем перемещение
  JokeService(JokeService&&) = default;
  JokeService& operator=(JokeService&&) = default;

  // выполняет один цикл получения и перевода
  void runOnce();

 private:
  std::unique_ptr<IJokeProvider> client_;  // указатель на базовый интерфейс
  std::unique_ptr<Translator> translator_;
};
