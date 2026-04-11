cmake_minimum_required(VERSION 3.24) # Свежий CMake для поддержки макросов
project(JokeTranslatorApp VERSION 1.2.0 LANGUAGES CXX)

# Используем C++20 для будущего развития (модули, концепты)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wfatal-errors)
endif()

# Поиск зависимостей (в режиме манифеста vcpkg сделает это сам)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

# Автосбор всех исходников
file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(translator_app ${SOURCES})
target_include_directories(translator_app PRIVATE include)

target_link_libraries(translator_app 
    PRIVATE 
        cpr::cpr 
        nlohmann_json::nlohmann_json
        spdlog::spdlog
)

install(TARGETS translator_app RUNTIME DESTINATION bin)
