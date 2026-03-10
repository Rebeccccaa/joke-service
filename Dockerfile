# --- ЭТАП 1: СБОРКА (Builder) ---
FROM ubuntu:24.04 AS builder

# 1. Устанавливаем системные инструменты для сборки
RUN apt-get update && apt-get install -y \
    build-essential cmake git curl zip unzip tar pkg-config ca-certificates libssl-dev \
    && rm -rf /var/lib/apt/lists/*

# 2. Скачиваем и подготавливаем vcpkg
WORKDIR /opt
RUN git clone --depth 1 https://github.com/microsoft/vcpkg.git && \
    ./vcpkg/bootstrap-vcpkg.sh

# 3. Ставим тяжелые библиотеки (этот слой закешируется и не будет пересобираться зря)
RUN /opt/vcpkg/vcpkg install cpr nlohmann-json spdlog

# 4. Копируем наш модульный проект (include, src, CMakeLists.txt)
WORKDIR /app
COPY . .

# 5. Конфигурируем и устанавливаем приложение в систему (/usr/local/bin)
RUN mkdir build && cd build && \
    cmake .. -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake && \
    make install

# --- ЭТАП 2: ЗАПУСК (Runtime) ---
FROM ubuntu:24.04

# 6. Ставим сертификаты (чтобы работал HTTPS в запросах)
RUN apt-get update && apt-get install -y ca-certificates && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# 7. Забираем готовый бинарник из стандартной системной папки
COPY --from=builder /usr/local/bin/translator_app /usr/local/bin/

# 8. Забираем динамические библиотеки и обновляем кэш линковщика
COPY --from=builder /opt/vcpkg/installed/x64-linux/lib/*.so* /usr/local/lib/
RUN ldconfig

# 9. Запускаем по имени (теперь программа доступна глобально в контейнере)
CMD ["translator_app"]
