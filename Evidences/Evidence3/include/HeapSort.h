// Diego Contreras
// A00845716

// Heap Sort usando el Heap de Heap.h: se meten todos los datos al heap
// y se van sacando uno por uno. Como siempre sale el de hasta arriba,
// salen ya ordenados:
//   - con MaxHeap quedan de mayor a menor
//   - con MinHeap quedan de menor a mayor

#pragma once

#include "Heap.h"
#include <vector>

// Lo que regresa el ordenamiento, para mostrarlo en el menu.
struct ResultadoHeapSort {
    long long comparaciones = 0; // comparaciones al meter y al sacar
    int altura = 0;              // altura del heap con todos los datos dentro
};

// Ordena datos en su lugar. El comparador decide el sentido.
template <typename T, typename Comparar>
ResultadoHeapSort heapSort(std::vector<T>& datos, Comparar comparar) {
    Heap<T, Comparar> heap(comparar);

    // 1. meter todos
    for (int i = 0; i < (int)datos.size(); i++) {
        heap.push(datos[i]);
    }

    ResultadoHeapSort resultado;
    resultado.altura = heap.height(); // aqui el heap esta lleno

    // 2. sacar uno por uno y regresarlos al vector en el orden en que salen
    for (int i = 0; i < (int)datos.size(); i++) {
        datos[i] = heap.top();
        heap.pop();
    }

    resultado.comparaciones = heap.getComparaciones();
    return resultado;
}

// Atajos para no escribir el comparador.
template <typename T>
ResultadoHeapSort heapSortMayorAMenor(std::vector<T>& datos) {
    return heapSort(datos, MayorPrimero<T>());
}

template <typename T>
ResultadoHeapSort heapSortMenorAMayor(std::vector<T>& datos) {
    return heapSort(datos, MenorPrimero<T>());
}
