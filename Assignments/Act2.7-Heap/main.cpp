// Diego Contreras
// A00845716

#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include "Heap.h"
#include "MinHeap.h"
#include "HeapSort.h"

using namespace std;

// Pide un numero entero y lo vuelve a pedir si escriben letras
// o si no esta entre minimo y maximo
int leerNumero(const string& mensaje, int minimo, int maximo) {
    int numero;
    while (true) {
        cout << mensaje;
        if (cin >> numero && numero >= minimo && numero <= maximo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }
        // Si ya no hay nada que leer (Ctrl+D o se acabo el archivo) terminamos
        if (cin.eof()) {
            cout << endl << "Ya no hay entrada, hasta luego." << endl;
            exit(0);
        }
        cout << "Dato no valido, intenta de nuevo." << endl;
        // Limpiamos el error de cin y tiramos lo que se escribio mal
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Igual que leerNumero pero acepta cualquier entero
int leerValor(const string& mensaje) {
    return leerNumero(mensaje, numeric_limits<int>::min(), numeric_limits<int>::max());
}

// Pregunta con cual de los dos heaps se quiere trabajar
// Regresa 1 para el MaxHeap y 2 para el MinHeap
int elegirHeap() {
    cout << "1. MaxHeap" << endl;
    cout << "2. MinHeap" << endl;
    return leerNumero("Con cual heap? ", 1, 2);
}

// Pide una lista de numeros en una sola linea, separados por espacios.
// Si la linea viene vacia se usa una lista de ejemplo.
vector<int> leerLista() {
    while (true) {
        cout << "Escribe los numeros separados por espacios" << endl;
        cout << "(o solo presiona Enter para usar una lista de ejemplo): ";
        string linea;
        if (!getline(cin, linea)) {
            cout << endl << "Ya no hay entrada, hasta luego." << endl;
            exit(0);
        }

        vector<int> lista;
        stringstream lector(linea);
        int numero;
        while (lector >> numero) {
            lista.push_back(numero);
        }

        // Si quedo algo sin leer es porque habia letras u otro simbolo
        if (!lector.eof()) {
            cout << "La lista solo puede tener numeros enteros, intenta de nuevo." << endl;
        } else if (lista.empty()) {
            return {38, 5, 91, 12, 47, 3, 66, 20, 74, 9};
        } else {
            return lista;
        }
    }
}

// Imprime una lista de numeros en una linea
void imprimirLista(const vector<int>& lista) {
    for (int i = 0; i < (int)lista.size(); i++) {
        cout << lista[i] << " ";
    }
    cout << endl;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion = 0;

    while (opcion != 8) {
        cout << endl;
        cout << "===== Filas priorizadas (Heap) =====" << endl;
        cout << "1. Insertar un valor (push)" << endl;
        cout << "2. Eliminar el tope (pop)" << endl;
        cout << "3. Consultar el tope (top)" << endl;
        cout << "4. Verificar si esta vacio (empty)" << endl;
        cout << "5. Obtener el tamano (size)" << endl;
        cout << "6. Imprimir los heaps" << endl;
        cout << "7. Heap Sort de una lista (ascendente y descendente)" << endl;
        cout << "8. Salir" << endl;

        opcion = leerNumero("Elige una opcion: ", 1, 8);

        if (opcion == 1) {
            int cual = elegirHeap();
            int valor = leerValor("Valor a insertar: ");
            if (cual == 1) {
                maxHeap.push(valor);
                cout << "Se inserto el " << valor << " en el MaxHeap." << endl;
            } else {
                minHeap.push(valor);
                cout << "Se inserto el " << valor << " en el MinHeap." << endl;
            }
        } else if (opcion == 2) {
            int cual = elegirHeap();
            // pop y top avisan con una excepcion si el heap esta vacio.
            // Primero guardamos el valor y luego imprimimos, para que no
            // salga un mensaje a medias si el heap esta vacio.
            try {
                if (cual == 1) {
                    int valor = maxHeap.pop();
                    cout << "Se saco el " << valor << " del MaxHeap." << endl;
                } else {
                    int valor = minHeap.pop();
                    cout << "Se saco el " << valor << " del MinHeap." << endl;
                }
            } catch (out_of_range& e) {
                cout << "No se puede: " << e.what() << "." << endl;
            }
        } else if (opcion == 3) {
            int cual = elegirHeap();
            try {
                if (cual == 1) {
                    int valor = maxHeap.top();
                    cout << "El tope del MaxHeap es " << valor << "." << endl;
                } else {
                    int valor = minHeap.top();
                    cout << "El tope del MinHeap es " << valor << "." << endl;
                }
            } catch (out_of_range& e) {
                cout << "No se puede: " << e.what() << "." << endl;
            }
        } else if (opcion == 4) {
            int cual = elegirHeap();
            bool vacio;
            if (cual == 1) {
                vacio = maxHeap.empty();
            } else {
                vacio = minHeap.empty();
            }
            if (vacio) {
                cout << "Si esta vacio." << endl;
            } else {
                cout << "No esta vacio, tiene datos." << endl;
            }
        } else if (opcion == 5) {
            int cual = elegirHeap();
            if (cual == 1) {
                cout << "El MaxHeap tiene " << maxHeap.size() << " datos." << endl;
            } else {
                cout << "El MinHeap tiene " << minHeap.size() << " datos." << endl;
            }
        } else if (opcion == 6) {
            cout << "MaxHeap (como vector): ";
            maxHeap.print();
            cout << "MaxHeap (como arbol, la raiz a la izquierda):" << endl;
            maxHeap.printTree(0, 0);
            cout << endl;
            cout << "MinHeap (como vector): ";
            minHeap.print();
            cout << "MinHeap (como arbol, la raiz a la izquierda):" << endl;
            minHeap.printTree(0, 0);
        } else if (opcion == 7) {
            vector<int> lista = leerLista();
            cout << "Lista original:   ";
            imprimirLista(lista);

            // Se ordenan copias para que las dos salgan de la misma lista
            vector<int> ascendente = lista;
            heapSortAscending(ascendente);
            cout << "Ascendente:       ";
            imprimirLista(ascendente);

            vector<int> descendente = lista;
            heapSortDescending(descendente);
            cout << "Descendente:      ";
            imprimirLista(descendente);
        }
    }

    cout << "Hasta luego." << endl;
    return 0;
}
