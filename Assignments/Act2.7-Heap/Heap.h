// Diego Contreras
// A00845716
#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// Max Heap: el dato mas grande siempre queda hasta arriba (posicion 0).
// Se guarda en un vector: los hijos de la posicion i estan en 2i+1 y 2i+2,
// y su papa esta en (i-1)/2.
template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);
public:
    Heap() {};
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

// swap function to swap two elements in the heap
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el índice del elemento agregado
    int index = heap.size()-1;
    // encuentro el indice del padre
    int father = (index - 1) / 2;
    // itero mientras el índice del padre sea mayor o igual a 0
    while (father >= 0) {
        // comparo si el valor del indice es mayor al valor del padre
        if (heap[index] > heap[father]) {
            // si es mayor
            // intercambio los valores
            swap(index, father);
            // hago que el indice sea igual al padre
            index = father;
            // calculo el nuevo padre
            father = (index - 1) / 2;
        } else {
            // no es mayor
            // me salgo de la función
            return;
        }
    }
}

// Saca el dato de hasta arriba (el mas grande) y lo regresa
template <typename T>
T Heap<T>::pop() {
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
        int bigger = index;
        // busco cual es mas grande: el dato, su hijo izquierdo o su hijo derecho
        if (left < total && heap[left] > heap[bigger]) {
            bigger = left;
        }
        if (right < total && heap[right] > heap[bigger]) {
            bigger = right;
        }
        if (bigger == index) {
            // ya es mas grande que sus dos hijos, ya quedo
            break;
        }
        // un hijo es mas grande: los cambio y sigo bajando
        swap(index, bigger);
        index = bigger;
    }
    return result;
}

// Regresa el dato de hasta arriba sin sacarlo
template <typename T>
T Heap<T>::top() {
    if (heap.empty()) {
        throw out_of_range("El heap esta vacio");
    }
    return heap[0];
}

// Dice si el heap no tiene datos
template <typename T>
bool Heap<T>::empty() {
    return heap.empty();
}

// Regresa cuantos datos tiene el heap
template <typename T>
int Heap<T>::size() {
    return heap.size();
}

// print function to print the elements of the heap
template <typename T>
void Heap<T>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree
template <typename T>
void Heap<T>::printTree(int index, int space) {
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

#endif /* Heap_h */
