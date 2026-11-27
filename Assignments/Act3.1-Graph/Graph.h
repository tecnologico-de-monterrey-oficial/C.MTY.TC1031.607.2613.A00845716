// David Alonso Cantú Delgado
// A00189239
#ifndef Graph_h
#define Graph_h

#include <vector>
#include "Edge.h"

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    int findVertex(string vertex);
    void print();
    void BFS(string vertix);
};

int Graph::findVertex(string vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}
void Graph::addVertex(string vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector<Edge>());
    }
}

void Graph::BFS(string vertix){
    int start = findVertex(vertix);
    if (start == -1) {
        q.push



}

void Graph::print(){
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << " -> ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "(" << adjList[i][j].weight << ") ";
        }
        cout << endl;
    }
}  


#endif /* Graph_h */