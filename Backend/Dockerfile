# ==========================================================
# ETAPA 1: "builder" -> aquí compilamos, esta etapa no viaja
# a la imagen final, solo se usa como fábrica temporal.
# ==========================================================
FROM gcc:13 AS builder

WORKDIR /app

# Copiamos del proyecto solo lo que el compilador necesita.
COPY include/ include/
COPY src/ src/
COPY third_party/ third_party/

# Compilamos TODOS los .cpp de src/ (recursivamente) en un solo
# ejecutable llamado "server".
#
#   -std=c++17                    -> estándar exigido por el proyecto
#   -O2                            -> optimiza el código para producción
#   -I include                     -> para #include "models/Frame.hpp", etc.
#   -I .                           -> para #include "third_party/crow_all.h"
#   -I third_party/asio/include    -> Crow necesita los headers de asio
#   -static-libgcc -static-libstdc++
#       -> "empaqueta" adentro del ejecutable las librerías de C++ que
#          normalmente serían externas. Así, la imagen final (etapa 2)
#          no necesita instalar nada adicional para poder ejecutarlo.
#   -pthread                       -> Crow usa hilos internamente
RUN g++ -std=c++17 -O2 \
    -I include -I . -I third_party/asio/include \
    $(find src -name "*.cpp") \
    -o server \
    -static-libgcc -static-libstdc++ -pthread

# ==========================================================
# ETAPA 2: imagen final, mucho más liviana. Solo lleva el
# ejecutable ya compilado, nada de código fuente ni compilador.
# ==========================================================
FROM debian:bookworm-slim

WORKDIR /app

# Copiamos ÚNICAMENTE el ejecutable "server" desde la etapa builder.
COPY --from=builder /app/server .

# El puerto donde Crow escucha (definido en main.cpp: app.port(18080)).
EXPOSE 18080

# Comando que corre automáticamente al iniciar el contenedor.
CMD ["./server"]