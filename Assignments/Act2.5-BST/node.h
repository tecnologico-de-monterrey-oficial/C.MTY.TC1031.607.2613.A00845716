// Diego Contreras
// A00845716

#pragma once

// Un nodo del arbol: guarda un dato y apunta a su hijo izquierdo y derecho
template <typename T>
struct Node {
    T data;
    Node<T>* left;  // aqui van los datos mas chicos
    Node<T>* right; // aqui van los datos mas grandes

    Node(const T& value) : data(value), left(nullptr), right(nullptr) {}
};
