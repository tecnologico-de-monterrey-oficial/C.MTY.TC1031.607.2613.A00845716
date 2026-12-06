#!/bin/bash
# Diego Contreras
# A00845716
# Compila y ejecuta la aplicacion de rutas desde la carpeta Evidence4.
# Deja fuera src/tests.cpp porque tiene su propio main y se compila aparte.
cd "$(dirname "$0")/.."
mkdir -p build
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude $(ls src/*.cpp | grep -v tests.cpp) -o build/app && ./build/app
