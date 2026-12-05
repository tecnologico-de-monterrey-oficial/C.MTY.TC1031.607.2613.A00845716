// Diego Contreras
// A00845716

#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include "Edge.h"
#include "Graph.h"
#include "GraphM.h"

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

// Pide el nombre de un vertice (puede llevar espacios, como "San Pedro")
// y le quita los espacios que sobren al principio y al final
string leerVertice(const string& mensaje) {
    while (true) {
        cout << mensaje;
        string texto;
        if (!getline(cin, texto)) {
            cout << endl << "Ya no hay entrada, hasta luego." << endl;
            exit(0);
        }
        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio == string::npos) {
            cout << "El nombre no puede estar vacio." << endl;
            continue;
        }
        size_t fin = texto.find_last_not_of(" \t\r");
        return texto.substr(inicio, fin - inicio + 1);
    }
}

int main() {
    // Los dos grafos guardan lo mismo, uno con matriz y otro con lista.
    // Cada cambio se hace en los dos para poder comparar los resultados.
    GraphM<string> matriz;
    Graph<string> lista;
    int opcion = 0;

    while (opcion != 10) {
        cout << endl;
        cout << "===== Grafos (matriz y lista de adyacencia) =====" << endl;
        cout << "Cada opcion se aplica a los dos grafos." << endl;
        cout << "1. Cargar el grafo de ejemplo" << endl;
        cout << "2. Agregar un vertice" << endl;
        cout << "3. Agregar un arco" << endl;
        cout << "4. Eliminar un vertice" << endl;
        cout << "5. Eliminar un arco" << endl;
        cout << "6. Imprimir los grafos" << endl;
        cout << "7. Recorrido BFS" << endl;
        cout << "8. Recorrido DFS" << endl;
        cout << "9. Camino mas corto (Dijkstra)" << endl;
        cout << "10. Salir" << endl;

        opcion = leerNumero("Elige una opcion: ", 1, 10);

        // Los metodos lanzan invalid_argument cuando algo no se puede
        // (vertice repetido, vertice que no existe, arco que no existe...)
        try {
            if (opcion == 1) {
                // Se usa el constructor que recibe la lista de vertices y la de arcos
                vector<string> vertices = {"A", "B", "C", "D", "E", "F"};
                vector< Edge<string> > arcos = {
                    Edge<string>("A", "B", 4),
                    Edge<string>("A", "C", 2),
                    Edge<string>("B", "C", 5),
                    Edge<string>("B", "D", 10),
                    Edge<string>("C", "E", 3),
                    Edge<string>("E", "D", 4),
                    Edge<string>("D", "F", 11),
                    Edge<string>("E", "F", 20)
                };
                matriz = GraphM<string>(vertices, arcos);
                lista = Graph<string>(vertices, arcos);
                cout << "Se cargo el grafo de ejemplo (lo que habia antes se borro)." << endl;
                cout << "Vertices: A B C D E F, con 8 arcos dirigidos." << endl;
            } else if (opcion == 2) {
                string vertice = leerVertice("Nombre del vertice nuevo: ");
                matriz.addVertex(vertice);
                lista.addVertex(vertice);
                cout << "Se agrego el vertice " << vertice << "." << endl;
            } else if (opcion == 3) {
                string fuente = leerVertice("Vertice de donde sale el arco: ");
                string destino = leerVertice("Vertice a donde llega el arco: ");
                int peso = leerNumero("Peso del arco (mayor que 0): ", 1, numeric_limits<int>::max());
                Edge<string> arco(fuente, destino, peso);
                matriz.addEdge(arco);
                lista.addEdge(arco);
                cout << "Se agrego el arco " << fuente << " -> " << destino
                     << " con peso " << peso << "." << endl;
            } else if (opcion == 4) {
                string vertice = leerVertice("Vertice a eliminar: ");
                matriz.removeVertex(vertice);
                lista.removeVertex(vertice);
                cout << "Se elimino el vertice " << vertice << " y todos sus arcos." << endl;
            } else if (opcion == 5) {
                string fuente = leerVertice("Vertice de donde sale el arco: ");
                string destino = leerVertice("Vertice a donde llega el arco: ");
                Edge<string> arco(fuente, destino, 0);
                matriz.removeEdge(arco);
                lista.removeEdge(arco);
                cout << "Se elimino el arco " << fuente << " -> " << destino << "." << endl;
            } else if (opcion == 6) {
                cout << "Matriz de adyacencia (GraphM):" << endl;
                matriz.print();
                cout << endl << "Lista de adyacencia (Graph):" << endl;
                lista.print();
            } else if (opcion == 7) {
                string inicio = leerVertice("Vertice inicial: ");
                cout << "BFS con matriz: ";
                matriz.BFS(inicio);
                cout << "BFS con lista:  ";
                lista.BFS(inicio);
            } else if (opcion == 8) {
                string inicio = leerVertice("Vertice inicial: ");
                cout << "DFS con matriz: ";
                matriz.DFS(inicio);
                cout << "DFS con lista:  ";
                lista.DFS(inicio);
            } else if (opcion == 9) {
                string inicio = leerVertice("Vertice inicial: ");
                cout << "Distancias desde " << inicio << " con matriz:" << endl;
                matriz.dijkstra(inicio);
                cout << "Distancias desde " << inicio << " con lista:" << endl;
                lista.dijkstra(inicio);
            }
        } catch (invalid_argument& e) {
            cout << endl << "No se puede: " << e.what() << "." << endl;
        }
    }

    cout << "Hasta luego." << endl;
    return 0;
}
