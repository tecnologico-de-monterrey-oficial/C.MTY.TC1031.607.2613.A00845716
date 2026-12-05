// Diego Contreras
// A00845716
#ifndef MinHeap_h
#define MinHeap_h

#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// Min Heap: es igual que el Heap pero al reves,
// el dato mas chico siempre queda hasta arriba (posicion 0).
template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
public:
    MinHeap() {};
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

// Intercambia dos datos del heap
template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// Agrega un dato y lo sube mientras sea mas chico que su papa
template <typename T>
void MinHeap<T>::push(T data) {
    // lo pongo al final de la lista
    heap.push_back(data);
    int index = heap.size() - 1;
    // mientras no sea el de hasta arriba
    while (index > 0) {
        int father = (index - 1) / 2;
        if (heap[index] < heap[father]) {
            // es mas chico que su papa: los cambio y sigo subiendo
            swap(index, father);
            index = father;
        } else {
            // ya quedo en su lugar
            return;
        }
    }
}

// Saca el dato de hasta arriba (el mas chico) y lo regresa
template <typename T>
T MinHeap<T>::pop() {
    if (heap.empty()) {
        throw out_of_range("El heap esta vacio");
    }
    // guardo el de hasta arriba para regresarlo al final
    T result = heap[0];
    // el ultimo dato pasa hasta arriba y quito la ultima casilla
    heap[0] = heap.back();
    heap.pop_back();

    // ahora bajo ese dato hasta que quede en su lugar
    int index = 0;
    int total = heap.size();
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smaller = index;
        // busco cual es mas chico: el dato, su hijo izquierdo o su hijo derecho
        if (left < total && heap[left] < heap[smaller]) {
            smaller = left;
        }
        if (right < total && heap[right] < heap[smaller]) {
            smaller = right;
        }
        if (smaller == index) {
            // ya es mas chico que sus dos hijos, ya quedo
            break;
        }
        // un hijo es mas chico: los cambio y sigo bajando
        swap(index, smaller);
        index = smaller;
    }
    return result;
}

// Regresa el dato de hasta arriba sin sacarlo
template <typename T>
T MinHeap<T>::top() {
    if (heap.empty()) {
        throw out_of_range("El heap esta vacio");
    }
    return heap[0];
}

// Dice si el heap no tiene datos
template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

// Regresa cuantos datos tiene el heap
template <typename T>
int MinHeap<T>::size() {
    return heap.size();
}

// Imprime los datos en el orden en que estan guardados en el vector
template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// Imprime el heap acostado como arbol (la raiz queda a la izquierda)
template <typename T>
void MinHeap<T>::printTree(int index, int space) {
    if (index >= (int)heap.size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif /* MinHeap_h */
