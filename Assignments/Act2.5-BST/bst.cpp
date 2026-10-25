// Diego Contreras
// A00845716

#include <iostream>
#include <string>
#include <limits>
#include "bst.h"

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

int main() {
    BST<int> arbol;
    int opcion = 0;

    while (opcion != 9) {
        cout << endl;
        cout << "===== Arbol Binario de Busqueda =====" << endl;
        cout << "1. Insertar un valor" << endl;
        cout << "2. Eliminar un valor" << endl;
        cout << "3. Mostrar un recorrido (preorder, inorder, postorder, por nivel)" << endl;
        cout << "4. Buscar un valor" << endl;
        cout << "5. Mostrar la altura del arbol" << endl;
        cout << "6. Mostrar los ancestros de un valor" << endl;
        cout << "7. Consultar el nivel de un valor" << endl;
        cout << "8. Imprimir el arbol" << endl;
        cout << "9. Salir" << endl;

        opcion = leerNumero("Elige una opcion: ", 1, 9);

        if (opcion == 1) {
            int valor = leerValor("Valor a insertar: ");
            if (arbol.find(valor)) {
                cout << "El " << valor << " ya estaba en el arbol." << endl;
            } else {
                arbol.insert(valor);
                cout << "Se inserto el " << valor << "." << endl;
            }
        } else if (opcion == 2) {
            int valor = leerValor("Valor a eliminar: ");
            if (arbol.find(valor)) {
                arbol.remove(valor);
                cout << "Se elimino el " << valor << "." << endl;
            } else {
                cout << "El " << valor << " no esta en el arbol." << endl;
            }
        } else if (opcion == 3) {
            cout << "1. Preorder" << endl;
            cout << "2. Inorder" << endl;
            cout << "3. Postorder" << endl;
            cout << "4. Nivel por nivel" << endl;
            int tipo = leerNumero("Elige el recorrido: ", 1, 4);
            arbol.visit(tipo);
        } else if (opcion == 4) {
            int valor = leerValor("Valor a buscar: ");
            if (arbol.find(valor)) {
                cout << "El " << valor << " si esta en el arbol." << endl;
            } else {
                cout << "El " << valor << " no esta en el arbol." << endl;
            }
        } else if (opcion == 5) {
            cout << "La altura del arbol es " << arbol.height() << "." << endl;
        } else if (opcion == 6) {
            int valor = leerValor("Valor del que quieres ver sus ancestros: ");
            arbol.ancestors(valor);
        } else if (opcion == 7) {
            int valor = leerValor("Valor del que quieres saber su nivel: ");
            int nivel = arbol.whatLevelAmI(valor);
            if (nivel == -1) {
                cout << "El " << valor << " no esta en el arbol (-1)." << endl;
            } else {
                cout << "El " << valor << " esta en el nivel " << nivel << "." << endl;
            }
        } else if (opcion == 8) {
            arbol.print();
        }
    }

    cout << "Hasta luego." << endl;
    return 0;
}
