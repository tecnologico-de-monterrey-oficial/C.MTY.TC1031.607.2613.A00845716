// Diego Contreras
// A00845716

// Pruebas de la Parte A: Heap (Max y Min), Heap Sort y BST con contador.
// Tiene su propio main, asi que se compila aparte del programa:
//   g++ -std=c++20 -Wall -Wextra -Iinclude src/pruebas.cpp -o build/pruebas

#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

static int pasadas = 0;
static int fallidas = 0;

// Imprime OK o FALLA con el nombre de la prueba.
static void revisar(bool condicion, const string& nombre) {
    if (condicion) {
        pasadas++;
        cout << "  OK     " << nombre << endl;
    } else {
        fallidas++;
        cout << "  FALLA  " << nombre << endl;
    }
}

// Revisa que cada dato sea >= que el siguiente.
template <typename T>
static bool estaDeMayorAMenor(const vector<T>& v) {
    for (int i = 0; i + 1 < (int)v.size(); i++) {
        if (v[i] < v[i + 1]) return false;
    }
    return true;
}

// Revisa que cada dato sea <= que el siguiente.
template <typename T>
static bool estaDeMenorAMayor(const vector<T>& v) {
    for (int i = 0; i + 1 < (int)v.size(); i++) {
        if (v[i + 1] < v[i]) return false;
    }
    return true;
}

// Cuenta cuantas veces aparece x en v (para ver que no se pierdan datos).
static int contar(const vector<int>& v, int x) {
    int c = 0;
    for (int dato : v) {
        if (dato == x) c++;
    }
    return c;
}

static void pruebasHeap() {
    cout << "Heap" << endl;

    MaxHeap<int> maxH;
    revisar(maxH.empty() && maxH.size() == 0 && maxH.height() == 0, "heap nuevo vacio, altura 0");

    int valores[] = {5, 3, 8, 1, 9, 2, 7};
    for (int v : valores) maxH.push(v);
    revisar(maxH.size() == 7, "size despues de 7 push");
    revisar(maxH.top() == 9, "MaxHeap: top es el mayor");
    revisar(maxH.height() == 3, "altura con 7 datos es 3");
    maxH.pop();
    revisar(maxH.top() == 8 && maxH.size() == 6, "MaxHeap: despues de pop sale el siguiente");

    MinHeap<int> minH;
    for (int v : valores) minH.push(v);
    revisar(minH.top() == 1, "MinHeap: top es el menor");
    minH.pop();
    revisar(minH.top() == 2, "MinHeap: despues de pop sale el siguiente");

    // altura: 1 dato = 1 nivel, 2 a 3 = 2, 4 a 7 = 3, 8 = 4
    MaxHeap<int> h;
    bool alturasBien = true;
    int esperada[] = {0, 1, 2, 2, 3, 3, 3, 3, 4};
    for (int n = 1; n <= 8; n++) {
        h.push(n);
        if (h.height() != esperada[n]) alturasBien = false;
    }
    revisar(alturasBien, "altura correcta para 1 a 8 datos");

    // contador de comparaciones
    MaxHeap<int> c;
    c.push(1);
    revisar(c.getComparaciones() == 0, "primer push no compara");
    c.push(2);
    revisar(c.getComparaciones() == 1, "segundo push compara una vez con el padre");
    c.reiniciarComparaciones();
    revisar(c.getComparaciones() == 0, "reiniciarComparaciones");

    // pop y top en vacio avisan con una excepcion, no truenan
    MaxHeap<int> vacio;
    bool avisoPop = false, avisoTop = false;
    try { vacio.pop(); } catch (const out_of_range&) { avisoPop = true; }
    try { vacio.top(); } catch (const out_of_range&) { avisoTop = true; }
    revisar(avisoPop && avisoTop, "pop/top en heap vacio lanzan out_of_range");

    // un comparador propio: strings por largo
    struct MasLargoPrimero {
        bool operator()(const string& a, const string& b) const {
            return a.size() > b.size();
        }
    };
    Heap<string, MasLargoPrimero> porLargo;
    porLargo.push("ab");
    porLargo.push("abcde");
    porLargo.push("a");
    revisar(porLargo.top() == "abcde", "comparador propio (string mas largo arriba)");
}

static void pruebasHeapSort() {
    cout << "Heap Sort" << endl;

    vector<int> vacio;
    ResultadoHeapSort r0 = heapSortMayorAMenor(vacio);
    revisar(vacio.empty() && r0.comparaciones == 0 && r0.altura == 0, "vector vacio");

    vector<int> uno = {42};
    heapSortMenorAMayor(uno);
    revisar(uno.size() == 1 && uno[0] == 42, "un solo dato");

    // aleatorios con muchos repetidos
    srand(608);
    vector<int> original;
    for (int i = 0; i < 1000; i++) original.push_back(rand() % 50);

    vector<int> desc = original;
    ResultadoHeapSort rDesc = heapSortMayorAMenor(desc);
    revisar(estaDeMayorAMenor(desc), "MaxHeap ordena de mayor a menor (1000 datos)");
    revisar(desc.size() == original.size() && contar(desc, 7) == contar(original, 7),
            "no se pierden ni se duplican datos");
    revisar(rDesc.altura == 10, "altura con 1000 datos es 10");
    revisar(rDesc.comparaciones > 0, "cuenta comparaciones");

    vector<int> asc = original;
    heapSortMenorAMayor(asc);
    revisar(estaDeMenorAMayor(asc), "MinHeap ordena de menor a mayor (1000 datos)");

    vector<string> palabras = {"pera", "uva", "manzana", "kiwi", "uva"};
    heapSortMenorAMayor(palabras);
    revisar(palabras[0] == "kiwi" && palabras[4] == "uva" && palabras[3] == "uva", "strings con repetido");

    // Con el doble de datos las comparaciones crecen un poco mas del doble
    // (n log n). Se imprime para verlo, no se revisa un numero exacto.
    vector<int> chico, grande;
    for (int i = 0; i < 5000; i++) chico.push_back(rand());
    for (int i = 0; i < 10000; i++) grande.push_back(rand());
    long long cChico = heapSortMayorAMenor(chico).comparaciones;
    long long cGrande = heapSortMayorAMenor(grande).comparaciones;
    double razon = (double)cGrande / cChico;
    cout << "         5000 datos: " << cChico << " comparaciones, 10000 datos: " << cGrande
         << " (razon " << razon << ")" << endl;
    revisar(razon > 2.0 && razon < 2.5, "doble de datos = un poco mas del doble de comparaciones");
}

static void pruebasBST() {
    cout << "BST" << endl;

    BST<unsigned int> arbol;
    int comps = -1;
    revisar(arbol.empty() && arbol.size() == 0 && arbol.height() == 0, "arbol nuevo vacio");
    revisar(arbol.search(5, comps) == 0 && comps == 0, "buscar en vacio: 0 y 0 comparaciones");

    //        50
    //      /    \
    //    30      70
    //   /  \       \
    //  20  40       80
    unsigned int llaves[] = {50, 30, 70, 20, 40, 80, 30, 30, 80};
    for (unsigned int k : llaves) arbol.insert(k);
    revisar(arbol.size() == 6, "repetidos no crean nodos (6 llaves distintas)");
    revisar(arbol.height() == 3, "altura 3");

    revisar(arbol.search(30, comps) == 3 && comps == 2, "30 aparece 3 veces, 2 comparaciones");
    revisar(arbol.search(80, comps) == 2 && comps == 3, "80 aparece 2 veces, 3 comparaciones");
    revisar(arbol.search(50, comps) == 1 && comps == 1, "la raiz: 1 comparacion");
    revisar(arbol.search(45, comps) == 0 && comps == 3, "45 no esta: 0, recorre 3 nodos");

    // inorden sale de menor a mayor y con sus contadores
    vector<unsigned int> orden;
    int total = 0;
    arbol.inorden([&](unsigned int llave, int contador) {
        orden.push_back(llave);
        total += contador;
    });
    revisar(estaDeMenorAMayor(orden) && orden.size() == 6, "inorden de menor a mayor");
    revisar(total == 9, "la suma de contadores da los 9 insertados");

    // insertar ya ordenado hace un arbol chueco (una sola rama)
    BST<int> chueco;
    for (int i = 1; i <= 100; i++) chueco.insert(i);
    revisar(chueco.height() == 100, "datos ordenados: altura = n (peor caso)");
    chueco.search(100, comps);
    revisar(comps == 100, "peor caso: 100 comparaciones");
}

int main() {
    pruebasHeap();
    pruebasHeapSort();
    pruebasBST();
    cout << endl << pasadas << " pasadas, " << fallidas << " fallidas" << endl;
    return fallidas == 0 ? 0 : 1;
}
