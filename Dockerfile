# --- ЭТАП 1: СБОРКА ---
FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential cmake git curl zip unzip tar pkg-config ca-certificates libssl-dev \
    && rm -rf /var/lib/apt/lists/*

# Установка vcpkg (исправил URL)
WORKDIR /opt
RUN git clone --depth 1 https://github.com/microsoft/vcpkg.git && \
    ./vcpkg/bootstrap-vcpkg.sh

ENV VCPKG_ROOT=/opt/vcpkg

WORKDIR /app
# Копируем всё содержимое проекта
COPY . .

# Собираем
# Мы явно указываем путь к тулчейну, чтобы пресет не "ругался" на окружение
RUN cmake --preset default -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake && \
    cmake --build build -j$(nproc)

# --- ЭТАП 2: ЗАПУСК ---
FROM ubuntu:24.04
RUN apt-get update && apt-get install -y ca-certificates && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Забираем бинарник
COPY --from=builder /app/build/translator_app .

# Забираем библиотеки, собранные vcpkg
COPY --from=builder /app/build/vcpkg_installed/x64-linux/lib/*.so* /usr/local/lib/
RUN ldconfig

ENV TARGET_LANG=ru
ENV LOG_LEVEL=info
ENV USE_LOCAL=0

ENTRYPOINT ["./translator_app"]
