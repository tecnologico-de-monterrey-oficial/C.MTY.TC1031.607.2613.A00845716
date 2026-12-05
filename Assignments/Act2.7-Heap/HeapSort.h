// Diego Contreras
// A00845716
#ifndef HeapSort_h
#define HeapSort_h

#include <vector>
#include "Heap.h"
#include "MinHeap.h"

using namespace std;

// Heap Sort de menor a mayor:
// meto todos los datos a un MinHeap y los voy sacando uno por uno.
// Como el MinHeap siempre saca el mas chico, salen ya ordenados.
template <typename T>
void heapSortAscending(vector<T>& data) {
    MinHeap<T> minHeap;
    for (int i = 0; i < (int)data.size(); i++) {
        minHeap.push(data[i]);
    }
    for (int i = 0; i < (int)data.size(); i++) {
        data[i] = minHeap.pop();
    }
}

// Heap Sort de mayor a menor:
// igual que el anterior pero con el Heap (Max Heap), que saca el mas grande.
template <typename T>
void heapSortDescending(vector<T>& data) {
    Heap<T> maxHeap;
    for (int i = 0; i < (int)data.size(); i++) {
        maxHeap.push(data[i]);
    }
    for (int i = 0; i < (int)data.size(); i++) {
        data[i] = maxHeap.pop();
    }
}

#endif /* HeapSort_h */
