// Diego Contreras
// A00845716

// Merge Sort con comparador y contador de comparaciones.
// Idea: partir el vector a la mitad, ordenar cada mitad (recursion) y luego
// mezclar las dos mitades ordenadas tomando siempre el menor de los dos frentes.
// Siempre hace O(n log n) comparaciones y es estable: si dos datos empatan,
// se queda primero el que ya iba primero.

#pragma once

#include <vector>

// vaAntes(a, b) regresa true si a debe quedar antes que b.
// Ordena datos en su lugar y regresa cuantas comparaciones hizo.
template <typename T, typename Comparar>
long long mergeSort(std::vector<T>& datos, Comparar vaAntes);

template <typename T, typename Comparar>
void mergeSortRango(std::vector<T>& datos, std::vector<T>& temp, int inicio, int fin,
                    Comparar& vaAntes, long long& comparaciones) {
    // Rango [inicio, fin): con 0 o 1 dato ya esta ordenado
    if (fin - inicio <= 1) {
        return;
    }
    int mitad = (inicio + fin) / 2;
    mergeSortRango(datos, temp, inicio, mitad, vaAntes, comparaciones);
    mergeSortRango(datos, temp, mitad, fin, vaAntes, comparaciones);

    // Mezclar las dos mitades en temp
    int i = inicio;  // frente de la mitad izquierda
    int j = mitad;   // frente de la mitad derecha
    int k = inicio;
    while (i < mitad && j < fin) {
        comparaciones++;
        // Solo se toma el de la derecha si va estrictamente antes; si empatan
        // gana el de la izquierda y asi el orden es estable.
        if (vaAntes(datos[j], datos[i])) {
            temp[k++] = datos[j++];
        } else {
            temp[k++] = datos[i++];
        }
    }
    while (i < mitad) {
        temp[k++] = datos[i++];
    }
    while (j < fin) {
        temp[k++] = datos[j++];
    }

    // Regresar lo mezclado al vector original
    for (int p = inicio; p < fin; p++) {
        datos[p] = temp[p];
    }
}

template <typename T, typename Comparar>
long long mergeSort(std::vector<T>& datos, Comparar vaAntes) {
    long long comparaciones = 0;
    std::vector<T> temp(datos.size());
    mergeSortRango(datos, temp, 0, (int)datos.size(), vaAntes, comparaciones);
    return comparaciones;
}
