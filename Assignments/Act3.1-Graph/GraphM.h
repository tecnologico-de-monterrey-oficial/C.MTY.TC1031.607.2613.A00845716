// Diego Contreras
// A00845716
#ifndef GraphM_h
#define GraphM_h

#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Edge.h"

using namespace std;

// Grafo dirigido y ponderado guardado en una matriz de adyacencia.
// matrix[i][j] es el peso del arco que va del vertice i al vertice j.
// Un 0 quiere decir que no hay arco, por eso los pesos tienen que ser mayores que 0.
template <typename T>
class GraphM {
private:
    vector<T> vertices;           // los nombres de los vertices; su posicion es su fila y columna
    vector< vector<int> > matrix; // los pesos de los arcos
    int findVertex(T vertex);
    void dfs(int index, vector<bool>& visited);
    void printPath(vector<int>& previous, int index);
public:
    GraphM() {};
    GraphM(vector<T> vertices, vector< Edge<T> > edges);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void addEdge(T source, T target, int weight);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void removeEdge(T source, T target);
    void print();
    void BFS(T start);
    void DFS(T start);
    void dijkstra(T start);
};

// Constructor: arma el grafo con una lista de vertices y una lista de arcos
template <typename T>
GraphM<T>::GraphM(vector<T> vertices, vector< Edge<T> > edges) {
    for (int i = 0; i < (int)vertices.size(); i++) {
        addVertex(vertices[i]);
    }
    for (int i = 0; i < (int)edges.size(); i++) {
        addEdge(edges[i]);
    }
}

// Busca el vertice y regresa su posicion, o -1 si no esta
template <typename T>
int GraphM<T>::findVertex(T vertex) {
    for (int i = 0; i < (int)vertices.size(); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// Agrega un vertice: una fila y una columna nuevas llenas de 0
template <typename T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    // a cada fila que ya estaba le agrego la columna nueva
    for (int i = 0; i < (int)matrix.size(); i++) {
        matrix[i].push_back(0);
    }
    // y agrego la fila nueva, del tamano de todos los vertices
    matrix.push_back(vector<int>(vertices.size(), 0));
}

// Agrega un arco. Si ya existia, solo le cambia el peso.
template <typename T>
void GraphM<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (edge.weight <= 0) {
        throw invalid_argument("El peso tiene que ser mayor que 0");
    }
    matrix[sourceIndex][targetIndex] = edge.weight;
}

// Lo mismo, pero dando los datos sueltos en vez de un Edge
template <typename T>
void GraphM<T>::addEdge(T source, T target, int weight) {
    addEdge(Edge<T>(source, target, weight));
}

// Borra un vertice y todos los arcos que salen o llegan a el:
// se quita su fila y su columna de la matriz
template <typename T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vertices.erase(vertices.begin() + index);
    // quito su fila (los arcos que salen de el)
    matrix.erase(matrix.begin() + index);
    // y de cada fila quito su columna (los arcos que llegan a el)
    for (int i = 0; i < (int)matrix.size(); i++) {
        matrix[i].erase(matrix[i].begin() + index);
    }
}

// Borra un arco (solo importan la fuente y el destino, no el peso)
template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (matrix[sourceIndex][targetIndex] == 0) {
        throw invalid_argument("Ese arco no existe");
    }
    matrix[sourceIndex][targetIndex] = 0;
}

// Lo mismo, pero dando la fuente y el destino sueltos
template <typename T>
void GraphM<T>::removeEdge(T source, T target) {
    removeEdge(Edge<T>(source, target, 0));
}

// Imprime la matriz de adyacencia como tabla
template <typename T>
void GraphM<T>::print() {
    if (vertices.empty()) {
        cout << "El grafo esta vacio." << endl;
        return;
    }
    // paso los vertices a texto para saber que tan ancha hacer cada columna
    vector<string> names;
    int width = 4;
    for (int i = 0; i < (int)vertices.size(); i++) {
        stringstream text;
        text << vertices[i];
        names.push_back(text.str());
        if ((int)names[i].size() + 2 > width) {
            width = names[i].size() + 2;
        }
    }

    // primera fila: los nombres de las columnas
    cout << setw(width) << "";
    for (int i = 0; i < (int)names.size(); i++) {
        cout << setw(width) << names[i];
    }
    cout << endl;

    // una fila por vertice con los pesos de sus arcos
    for (int i = 0; i < (int)names.size(); i++) {
        cout << setw(width) << names[i];
        for (int j = 0; j < (int)names.size(); j++) {
            cout << setw(width) << matrix[i][j];
        }
        cout << endl;
    }
}

// Recorrido a lo ancho: primero el inicial, luego todos sus vecinos,
// luego los vecinos de esos vecinos, y asi. Se usa una fila (queue).
template <typename T>
void GraphM<T>::BFS(T start) {
    int startIndex = findVertex(start);
    if (startIndex == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vector<bool> visited(vertices.size(), false);
    queue<int> pending;
    pending.push(startIndex);
    visited[startIndex] = true;

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        cout << vertices[current] << " ";
        // en la fila del vertice actual, cada numero mayor que 0 es un vecino
        for (int j = 0; j < (int)vertices.size(); j++) {
            if (matrix[current][j] > 0 && !visited[j]) {
                visited[j] = true;
                pending.push(j);
            }
        }
    }
    cout << endl;
}

// Recorrido a lo profundo: se va por un camino hasta el fondo
// y luego regresa a probar los que faltan
template <typename T>
void GraphM<T>::DFS(T start) {
    int startIndex = findVertex(start);
    if (startIndex == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vector<bool> visited(vertices.size(), false);
    dfs(startIndex, visited);
    cout << endl;
}

// Ayudante del DFS: visita un vertice y luego a cada vecino que falte
template <typename T>
void GraphM<T>::dfs(int index, vector<bool>& visited) {
    visited[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < (int)vertices.size(); j++) {
        if (matrix[index][j] > 0 && !visited[j]) {
            dfs(j, visited);
        }
    }
}

// Imprime el camino desde el inicio hasta index siguiendo quien llego antes a cada vertice
template <typename T>
void GraphM<T>::printPath(vector<int>& previous, int index) {
    if (previous[index] != -1) {
        printPath(previous, previous[index]);
        cout << " -> ";
    }
    cout << vertices[index];
}

// Camino mas corto desde start a todos los demas vertices.
// Cada vuelta se toma el vertice sin terminar que esta mas cerca
// y se revisa si pasando por el se llega mas barato a sus vecinos.
template <typename T>
void GraphM<T>::dijkstra(T start) {
    int startIndex = findVertex(start);
    if (startIndex == -1) {
        throw invalid_argument("El vertice no existe");
    }
    const int INF = numeric_limits<int>::max(); // "todavia no se puede llegar"
    int n = vertices.size();
    vector<int> distance(n, INF);   // lo mas barato encontrado hasta ahora
    vector<int> previous(n, -1);    // de que vertice se llego
    vector<bool> done(n, false);    // si ya es definitivo
    distance[startIndex] = 0;

    for (int k = 0; k < n; k++) {
        // busco el vertice sin terminar con la distancia mas chica
        int current = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && distance[i] != INF && (current == -1 || distance[i] < distance[current])) {
                current = i;
            }
        }
        if (current == -1) {
            break; // a los que faltan no se puede llegar
        }
        done[current] = true;
        // reviso a sus vecinos
        for (int j = 0; j < n; j++) {
            if (matrix[current][j] > 0 && distance[current] + matrix[current][j] < distance[j]) {
                distance[j] = distance[current] + matrix[current][j];
                previous[j] = current;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << "  " << vertices[i] << ": ";
        if (distance[i] == INF) {
            cout << "sin camino" << endl;
        } else {
            cout << distance[i] << " (";
            printPath(previous, i);
            cout << ")" << endl;
        }
    }
}

#endif /* GraphM_h */
