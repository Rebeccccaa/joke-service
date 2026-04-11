cmake_minimum_required(VERSION 3.24)
project(JokeTranslatorApp VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Флаги компиляции
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wfatal-errors)
endif()

# 2. Поиск зависимостей
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED) # Добавлен поиск Google Test

# 3. Разделение исходников
file(GLOB_RECURSE LIB_SOURCES "src/*.cpp")
# Убираем main.cpp из списка библиотечных файлов, чтобы не было конфликта двух main
list(FILTER LIB_SOURCES EXCLUDE REGEX "src/main.cpp")

# 4. Создание логической библиотеки (Сердце проекта)
# Это позволяет тестам "видеть" твои классы, не запуская main()
add_library(joke_logic ${LIB_SOURCES})
target_include_directories(joke_logic PUBLIC include)
target_link_libraries(joke_logic 
    PUBLIC 
        cpr::cpr 
        nlohmann_json::nlohmann_json 
        spdlog::spdlog
)

# 5. Сборка основного приложения
add_executable(translator_app src/main.cpp)
target_link_libraries(translator_app PRIVATE joke_logic)

# 6. Конфигурация тестов
enable_testing()
# Ищем все файлы в папке tests
file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
add_executable(unit_tests ${TEST_SOURCES})

# Линкуем тесты с нашей логикой и GTest
# gtest_main — это встроенная в GTest функция main(), чтобы нам не писать её самим
target_link_libraries(unit_tests 
    PRIVATE 
        joke_logic 
        GTest::gtest_main
)

# Позволяет запускать тесты через команду 'ctest'
include(GoogleTest)
gtest_discover_tests(unit_tests)

# 7. Установка (только для основного приложения)
install(TARGETS translator_app RUNTIME DESTINATION bin)
