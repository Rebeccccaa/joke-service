cmake_minimum_required(VERSION 3.19)
project(JokeTranslatorApp VERSION 1.1.0 LANGUAGES CXX)

# 1. СТАНДАРТ И БЕЗОПАСНОСТЬ
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем строгие предупреждения
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 2. ЗАВИСИМОСТИ
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

# 3. ИСХОДНЫЙ КОД
# Используем переменную для списка файлов (удобно для поддержки)
set(SOURCES
    src/main.cpp 
    src/JokeClient.cpp 
    src/Translator.cpp 
    src/LoggerConfig.cpp
)

add_executable(translator_app ${SOURCES})

# 4. ИНКЛЮДЫ И ЛИНКОВКА
target_include_directories(translator_app PRIVATE include)

target_link_libraries(translator_app 
    PRIVATE 
        cpr::cpr 
        nlohmann_json::nlohmann_json
        spdlog::spdlog
)

# 5. 'sudo make install' (установка в систему) для легкого запуска [LOG_LEVEL=error TARGET_LANG=de translator_app > res.txt]
install(TARGETS translator_app
    RUNTIME DESTINATION bin # бинарник скопируется в /usr/local/bin
)