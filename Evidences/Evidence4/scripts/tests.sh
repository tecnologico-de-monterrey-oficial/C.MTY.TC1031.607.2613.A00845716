#!/bin/bash
# Diego Contreras
# A00845716
# Compila y corre las pruebas de la Parte A (normalizacion, tabla hash,
# grafo con BFS y DFS, y Dijkstra) desde la carpeta Evidence4.
cd "$(dirname "$0")/.."
mkdir -p build
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/tests.cpp src/normalizar.cpp src/TablaHash.cpp src/Grafo.cpp src/Dijkstra.cpp -o build/tests && ./build/tests
