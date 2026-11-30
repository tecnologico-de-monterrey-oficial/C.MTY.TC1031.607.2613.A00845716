#!/bin/bash
# Diego Contreras
# A00845716
# Compila y corre las pruebas de la Parte A (Heap, Heap Sort y BST)
# desde la carpeta Evidence3.
cd "$(dirname "$0")/.."
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/pruebas.cpp -o build/pruebas && ./build/pruebas
