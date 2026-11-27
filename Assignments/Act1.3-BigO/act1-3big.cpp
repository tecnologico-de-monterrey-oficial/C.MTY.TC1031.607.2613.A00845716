// Diego Contreras Alvarez
// A00845716
// Actividad 1.3 - Big O
// Suma de los enteros impares contenidos en un vector de enteros positivos.

#include <iostream>
#include <vector>

using namespace std;

// Version iterativa
// Recorre el vector una sola vez y hace trabajo constante por elemento.
// Complejidad en tiempo: O(n), donde n es el tamano del vector.
// Complejidad en espacio: O(1), solo usa la variable suma.
int sumaImparesIterativa(const vector<int>& v) {
    int suma = 0;
    for (int i = 0; i < (int)v.size(); i++) {
        if (v[i] % 2 != 0) {
            suma += v[i];
        }
    }
    return suma;
}

// Version recursiva
// Procesa un elemento por llamada y se llama a si misma una vez por indice.
// Recurrencia: T(n) = T(n - 1) + c, con T(0) = c
// Complejidad en tiempo: O(n), donde n es el tamano del vector.
// Complejidad en espacio: O(n), por las n llamadas que se guardan en la pila.
int sumaImparesRecursiva(const vector<int>& v, int i) {
    if (i >= (int)v.size()) {
        return 0;
    }
    int actual = (v[i] % 2 != 0) ? v[i] : 0;
    return actual + sumaImparesRecursiva(v, i + 1);
}

int main() {
    vector<int> numeros = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vector<int> vacio = {};

    cout << "Vector: {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}" << endl;
    cout << "Suma impares (iterativa): " << sumaImparesIterativa(numeros) << endl;
    cout << "Suma impares (recursiva): " << sumaImparesRecursiva(numeros, 0) << endl;
    cout << endl;

    cout << "Vector vacio" << endl;
    cout << "Suma impares (iterativa): " << sumaImparesIterativa(vacio) << endl;
    cout << "Suma impares (recursiva): " << sumaImparesRecursiva(vacio, 0) << endl;

    return 0;
}
