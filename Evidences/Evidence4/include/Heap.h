// Diego Contreras
// A00845716

// Heap binario guardado en un arreglo. Viene del Heap.h de la Act 2.7,
// pero ahora recibe un comparador para que la misma clase sirva como
// MaxHeap o como MinHeap, y cuenta cuantas comparaciones hace.
//
// Como se acomoda en el arreglo:
//   - la raiz esta en la posicion 0
//   - los hijos del nodo i estan en 2*i + 1 (izquierdo) y 2*i + 2 (derecho)
//   - el padre del nodo i esta en (i - 1) / 2

#pragma once

#include <vector>
#include <stdexcept>

// Comparador para MaxHeap: el dato mas grande se queda arriba.
template <typename T>
struct MayorPrimero {
    bool operator()(const T& a, const T& b) const {
        return b < a;
    }
};

// Comparador para MinHeap: el dato mas chico se queda arriba.
template <typename T>
struct MenorPrimero {
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

// Comparar(a, b) regresa true cuando a debe quedar mas arriba que b.
template <typename T, typename Comparar>
class Heap {
    private:
        std::vector<T> datos;
        Comparar comparar;
        long long comparaciones = 0;

        // Pregunta si el dato de la posicion a debe ir arriba del de b,
        // y de paso cuenta la comparacion.
        bool vaArriba(int a, int b);
        void intercambiar(int a, int b);
        void subir(int i);
        void bajar(int i);
    public:
        Heap() {}
        explicit Heap(Comparar c) : comparar(c) {}

        void push(const T& dato);
        void pop();
        const T& top() const;
        int size() const;
        bool empty() const;
        int height() const;

        long long getComparaciones() const;
        void reiniciarComparaciones();
};

// Para no escribir el comparador cada vez.
template <typename T>
using MaxHeap = Heap<T, MayorPrimero<T>>;

template <typename T>
using MinHeap = Heap<T, MenorPrimero<T>>;

template <typename T, typename Comparar>
bool Heap<T, Comparar>::vaArriba(int a, int b) {
    comparaciones++;
    return comparar(datos[a], datos[b]);
}

template <typename T, typename Comparar>
void Heap<T, Comparar>::intercambiar(int a, int b) {
    T temp = datos[a];
    datos[a] = datos[b];
    datos[b] = temp;
}

// Sube el dato de la posicion i mientras deba ir arriba de su padre.
template <typename T, typename Comparar>
void Heap<T, Comparar>::subir(int i) {
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (vaArriba(i, padre)) {
            intercambiar(i, padre);
            i = padre;
        } else {
            return; // ya esta en su lugar
        }
    }
}

// Baja el dato de la posicion i mientras alguno de sus hijos deba ir
// arriba de el. Siempre se cambia por el mejor de los dos hijos.
template <typename T, typename Comparar>
void Heap<T, Comparar>::bajar(int i) {
    int n = (int)datos.size();
    while (true) {
        int izq = 2 * i + 1;
        int der = 2 * i + 2;
        if (izq >= n) {
            return; // no tiene hijos
        }

        // escoger el hijo que debe ir mas arriba
        int mejor = izq;
        if (der < n && vaArriba(der, izq)) {
            mejor = der;
        }

        if (vaArriba(mejor, i)) {
            intercambiar(mejor, i);
            i = mejor;
        } else {
            return; // ya esta en su lugar
        }
    }
}

// Agrega el dato al final y lo sube hasta su lugar.
template <typename T, typename Comparar>
void Heap<T, Comparar>::push(const T& dato) {
    datos.push_back(dato);
    subir((int)datos.size() - 1);
}

// Quita el dato de hasta arriba: el ultimo toma su lugar y se baja.
template <typename T, typename Comparar>
void Heap<T, Comparar>::pop() {
    if (datos.empty()) {
        throw std::out_of_range("pop en un heap vacio");
    }
    datos[0] = datos.back();
    datos.pop_back();
    if (!datos.empty()) {
        bajar(0);
    }
}

// Regresa el dato de hasta arriba sin quitarlo.
template <typename T, typename Comparar>
const T& Heap<T, Comparar>::top() const {
    if (datos.empty()) {
        throw std::out_of_range("top en un heap vacio");
    }
    return datos[0];
}

template <typename T, typename Comparar>
int Heap<T, Comparar>::size() const {
    return (int)datos.size();
}

template <typename T, typename Comparar>
bool Heap<T, Comparar>::empty() const {
    return datos.empty();
}

// Altura = cuantos niveles tiene el arbol (vacio = 0, solo raiz = 1).
// Como el heap siempre esta lleno nivel por nivel, cada nivel nuevo
// duplica los lugares: se cuenta cuantas veces cabe dividir n entre 2.
template <typename T, typename Comparar>
int Heap<T, Comparar>::height() const {
    int niveles = 0;
    int n = (int)datos.size();
    while (n > 0) {
        niveles++;
        n = n / 2;
    }
    return niveles;
}

template <typename T, typename Comparar>
long long Heap<T, Comparar>::getComparaciones() const {
    return comparaciones;
}

template <typename T, typename Comparar>
void Heap<T, Comparar>::reiniciarComparaciones() {
    comparaciones = 0;
}
