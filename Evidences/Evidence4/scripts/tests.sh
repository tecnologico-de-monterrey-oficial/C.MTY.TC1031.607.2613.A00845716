#!/bin/bash
# Diego Contreras
# A00845716
# Compila y corre las pruebas (Parte A y lector del CSV) y el experimento B.3
# desde la carpeta Evidence4.
cd "$(dirname "$0")/.."
mkdir -p build
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/tests.cpp src/normalizar.cpp src/TablaHash.cpp src/Grafo.cpp src/Dijkstra.cpp src/lector.cpp -o build/tests && ./build/tests
