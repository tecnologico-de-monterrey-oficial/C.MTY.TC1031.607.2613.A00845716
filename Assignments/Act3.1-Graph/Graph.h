// Diego Contreras
// A00845716
#ifndef Graph_h
#define Graph_h

#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Edge.h"

using namespace std;

// Grafo dirigido y ponderado guardado en una lista de adyacencia.
// adjList[i] tiene los arcos que salen del vertice i.
// Los pesos tienen que ser mayores que 0, igual que en GraphM.
template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector< vector< Edge<T> > > adjList;
    int findVertex(T vertex);
    void dfs(int index, vector<bool>& visited);
    void printPath(vector<int>& previous, int index);
public:
    Graph() {};
    Graph(vector<T> vertices, vector< Edge<T> > edges);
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
Graph<T>::Graph(vector<T> vertices, vector< Edge<T> > edges) {
    for (int i = 0; i < (int)vertices.size(); i++) {
        addVertex(vertices[i]);
    }
    for (int i = 0; i < (int)edges.size(); i++) {
        addEdge(edges[i]);
    }
}

// Busca el vertice y regresa su posicion, o -1 si no esta
template <typename T>
int Graph<T>::findVertex(T vertex) {
    for (int i = 0; i < (int)vertices.size(); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// Agrega un vertice con su lista de arcos vacia
template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    adjList.push_back(vector< Edge<T> >());
}

// Agrega un arco a la lista de su vertice fuente. Si ya existia, solo le cambia el peso.
// Los vecinos se guardan en el mismo orden en que se agregaron los vertices
// (igual que las columnas de la matriz), asi BFS y DFS salen igual en los dos grafos.
template <typename T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (edge.weight <= 0) {
        throw invalid_argument("El peso tiene que ser mayor que 0");
    }
    vector< Edge<T> >& list = adjList[sourceIndex];
    // avanzo mientras los vecinos de la lista vayan antes que el destino
    int pos = 0;
    while (pos < (int)list.size() && findVertex(list[pos].target) < targetIndex) {
        pos++;
    }
    if (pos < (int)list.size() && list[pos].target == edge.target) {
        // el arco ya existia
        list[pos].weight = edge.weight;
    } else {
        list.insert(list.begin() + pos, edge);
    }
}

// Lo mismo, pero dando los datos sueltos en vez de un Edge
template <typename T>
void Graph<T>::addEdge(T source, T target, int weight) {
    addEdge(Edge<T>(source, target, weight));
}

// Borra un vertice, su lista (los arcos que salen de el)
// y los arcos de los demas que llegan a el
template <typename T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);
    for (int i = 0; i < (int)adjList.size(); i++) {
        // voy de atras hacia adelante para que borrar no me mueva los que faltan
        for (int j = (int)adjList[i].size() - 1; j >= 0; j--) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);
            }
        }
    }
}

// Borra un arco (solo importan la fuente y el destino, no el peso)
template <typename T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    vector< Edge<T> >& list = adjList[sourceIndex];
    for (int j = 0; j < (int)list.size(); j++) {
        if (list[j].target == edge.target) {
            list.erase(list.begin() + j);
            return;
        }
    }
    throw invalid_argument("Ese arco no existe");
}

// Lo mismo, pero dando la fuente y el destino sueltos
template <typename T>
void Graph<T>::removeEdge(T source, T target) {
    removeEdge(Edge<T>(source, target, 0));
}

// Imprime cada vertice con sus vecinos y el peso entre parentesis
template <typename T>
void Graph<T>::print() {
    if (vertices.empty()) {
        cout << "El grafo esta vacio." << endl;
        return;
    }
    for (int i = 0; i < (int)vertices.size(); i++) {
        cout << vertices[i] << " -> ";
        for (int j = 0; j < (int)adjList[i].size(); j++) {
            cout << adjList[i][j].target << "(" << adjList[i][j].weight << ") ";
        }
        cout << endl;
    }
}

// Recorrido a lo ancho: primero el inicial, luego todos sus vecinos,
// luego los vecinos de esos vecinos, y asi. Se usa una fila (queue).
template <typename T>
void Graph<T>::BFS(T start) {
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
        // formo a los vecinos que todavia no se han visto
        for (int j = 0; j < (int)adjList[current].size(); j++) {
            int neighbor = findVertex(adjList[current][j].target);
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }
    cout << endl;
}

// Recorrido a lo profundo: se va por un camino hasta el fondo
// y luego regresa a probar los que faltan
template <typename T>
void Graph<T>::DFS(T start) {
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
void Graph<T>::dfs(int index, vector<bool>& visited) {
    visited[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < (int)adjList[index].size(); j++) {
        int neighbor = findVertex(adjList[index][j].target);
        if (!visited[neighbor]) {
            dfs(neighbor, visited);
        }
    }
}

// Imprime el camino desde el inicio hasta index siguiendo quien llego antes a cada vertice
template <typename T>
void Graph<T>::printPath(vector<int>& previous, int index) {
    if (previous[index] != -1) {
        printPath(previous, previous[index]);
        cout << " -> ";
    }
    cout << vertices[index];
}

// Camino mas corto desde start a todos los demas vertices.
// Una fila priorizada (min heap) nos da siempre el vertice pendiente mas cercano,
// y desde ahi se revisa si se llega mas barato a sus vecinos.
template <typename T>
void Graph<T>::dijkstra(T start) {
    int startIndex = findVertex(start);
    if (startIndex == -1) {
        throw invalid_argument("El vertice no existe");
    }
    const int INF = numeric_limits<int>::max(); // "todavia no se puede llegar"
    int n = vertices.size();
    vector<int> distance(n, INF);   // lo mas barato encontrado hasta ahora
    vector<int> previous(n, -1);    // de que vertice se llego

    // cada pareja es (distancia, vertice); greater hace que salga primero la mas chica
    priority_queue< pair<int, int>, vector< pair<int, int> >, greater< pair<int, int> > > pending;
    distance[startIndex] = 0;
    pending.push(make_pair(0, startIndex));

    while (!pending.empty()) {
        int currentDistance = pending.top().first;
        int current = pending.top().second;
        pending.pop();
        // si ya se habia encontrado algo mejor para este vertice, esta pareja es vieja
        if (currentDistance > distance[current]) {
            continue;
        }
        for (int j = 0; j < (int)adjList[current].size(); j++) {
            int neighbor = findVertex(adjList[current][j].target);
            int newDistance = distance[current] + adjList[current][j].weight;
            if (newDistance < distance[neighbor]) {
                distance[neighbor] = newDistance;
                previous[neighbor] = current;
                pending.push(make_pair(newDistance, neighbor));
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

#endif /* Graph_h */
