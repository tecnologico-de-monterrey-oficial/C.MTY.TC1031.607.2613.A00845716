// Diego Contreras
// A00845716

#pragma once

#include "node.h"
#include <iostream>
#include <queue>
#include <string>

// Arbol Binario de Busqueda: a la izquierda de cada nodo van los datos
// mas chicos y a la derecha los mas grandes. No guarda datos repetidos.
template <typename T>
class BST {
    private:
        Node<T>* root; // el nodo de hasta arriba

        // Ayudantes que trabajan con un nodo y se llaman a si mismos
        Node<T>* insert(Node<T>* nodo, const T& value);
        Node<T>* remove(Node<T>* nodo, const T& value);
        void print(Node<T>* nodo, int espacios);
        void preorder(Node<T>* nodo);
        void inorder(Node<T>* nodo);
        void postorder(Node<T>* nodo);
        void levelByLevel();
        int height(Node<T>* nodo);
        void borrarTodo(Node<T>* nodo);
    public:
        BST() : root(nullptr) {}
        ~BST();

        void insert(const T& value);
        void remove(const T& value); // "delete" ya es palabra de C++, por eso se llama remove
        void print();
        bool find(const T& value);
        void visit(int tipo);
        int height();
        void ancestors(const T& value);
        int whatLevelAmI(const T& value);
        bool isEmpty();
};

// Borra todos los nodos cuando el arbol ya no se usa
template <typename T>
BST<T>::~BST() {
    borrarTodo(root);
}

// Borra primero los hijos y luego el nodo
template <typename T>
void BST<T>::borrarTodo(Node<T>* nodo) {
    if (nodo == nullptr) {
        return;
    }
    borrarTodo(nodo->left);
    borrarTodo(nodo->right);
    delete nodo;
}

// Inserta un dato nuevo en el arbol
template <typename T>
void BST<T>::insert(const T& value) {
    root = insert(root, value);
}

// Baja por el arbol hasta encontrar un lugar vacio y ahi pone el dato
template <typename T>
Node<T>* BST<T>::insert(Node<T>* nodo, const T& value) {
    if (nodo == nullptr) {               // lugar vacio: aqui va el nuevo
        return new Node<T>(value);
    }
    if (value < nodo->data) {            // mas chico: se va a la izquierda
        nodo->left = insert(nodo->left, value);
    } else if (value > nodo->data) {     // mas grande: se va a la derecha
        nodo->right = insert(nodo->right, value);
    }
    // si es igual no se hace nada, porque no guardamos repetidos
    return nodo;
}

// Elimina un dato del arbol
template <typename T>
void BST<T>::remove(const T& value) {
    root = remove(root, value);
}

// Busca el dato y lo quita sin romper el orden del arbol
template <typename T>
Node<T>* BST<T>::remove(Node<T>* nodo, const T& value) {
    if (nodo == nullptr) {               // no estaba
        return nullptr;
    }
    if (value < nodo->data) {
        nodo->left = remove(nodo->left, value);
    } else if (value > nodo->data) {
        nodo->right = remove(nodo->right, value);
    } else {
        // Lo encontramos. Si le falta un hijo, el otro toma su lugar
        if (nodo->left == nullptr) {
            Node<T>* hijo = nodo->right;
            delete nodo;
            return hijo;
        }
        if (nodo->right == nullptr) {
            Node<T>* hijo = nodo->left;
            delete nodo;
            return hijo;
        }
        // Si tiene los dos hijos, buscamos el mas chico de la derecha,
        // copiamos su dato aqui y luego borramos ese otro nodo
        Node<T>* menor = nodo->right;
        while (menor->left != nullptr) {
            menor = menor->left;
        }
        nodo->data = menor->data;
        nodo->right = remove(nodo->right, menor->data);
    }
    return nodo;
}

// Imprime el arbol acostado: la raiz queda a la izquierda,
// los mas grandes arriba y los mas chicos abajo
template <typename T>
void BST<T>::print() {
    if (isEmpty()) {
        std::cout << "El arbol esta vacio" << std::endl;
        return;
    }
    print(root, 0);
}

template <typename T>
void BST<T>::print(Node<T>* nodo, int espacios) {
    if (nodo == nullptr) {
        return;
    }
    print(nodo->right, espacios + 4);
    std::cout << std::string(espacios, ' ') << nodo->data << std::endl;
    print(nodo->left, espacios + 4);
}

// Regresa true si el dato esta en el arbol
template <typename T>
bool BST<T>::find(const T& value) {
    Node<T>* actual = root;
    while (actual != nullptr) {
        if (value == actual->data) {
            return true;
        }
        // si es mas chico buscamos a la izquierda, si no a la derecha
        actual = (value < actual->data) ? actual->left : actual->right;
    }
    return false;
}

// Muestra los datos segun el tipo:
// 1 preorder, 2 inorder, 3 postorder, 4 nivel por nivel
template <typename T>
void BST<T>::visit(int tipo) {
    if (isEmpty()) {
        std::cout << "El arbol esta vacio" << std::endl;
        return;
    }
    if (tipo == 1) {
        preorder(root);
    } else if (tipo == 2) {
        inorder(root);
    } else if (tipo == 3) {
        postorder(root);
    } else if (tipo == 4) {
        levelByLevel();
    } else {
        std::cout << "Tipo de recorrido no valido";
    }
    std::cout << std::endl;
}

// Primero el nodo, luego la izquierda y al final la derecha
template <typename T>
void BST<T>::preorder(Node<T>* nodo) {
    if (nodo == nullptr) {
        return;
    }
    std::cout << nodo->data << " ";
    preorder(nodo->left);
    preorder(nodo->right);
}

// Izquierda, nodo, derecha: salen los datos ordenados de menor a mayor
template <typename T>
void BST<T>::inorder(Node<T>* nodo) {
    if (nodo == nullptr) {
        return;
    }
    inorder(nodo->left);
    std::cout << nodo->data << " ";
    inorder(nodo->right);
}

// Izquierda, derecha y al final el nodo
template <typename T>
void BST<T>::postorder(Node<T>* nodo) {
    if (nodo == nullptr) {
        return;
    }
    postorder(nodo->left);
    postorder(nodo->right);
    std::cout << nodo->data << " ";
}

// Usa una fila: se saca un nodo, se imprime y se forman sus hijos.
// Asi salen primero todos los de un nivel y luego los del siguiente
template <typename T>
void BST<T>::levelByLevel() {
    std::queue<Node<T>*> fila;
    fila.push(root);
    while (!fila.empty()) {
        Node<T>* actual = fila.front();
        fila.pop();
        std::cout << actual->data << " ";
        if (actual->left != nullptr) {
            fila.push(actual->left);
        }
        if (actual->right != nullptr) {
            fila.push(actual->right);
        }
    }
}

// Regresa la altura: cuantos niveles tiene el arbol (vacio = 0)
template <typename T>
int BST<T>::height() {
    return height(root);
}

// La altura de un nodo es 1 mas la altura de su hijo mas alto
template <typename T>
int BST<T>::height(Node<T>* nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    int izquierda = height(nodo->left);
    int derecha = height(nodo->right);
    return 1 + (izquierda > derecha ? izquierda : derecha);
}

// Muestra los nodos por los que hay que pasar desde la raiz
// para llegar al dato (sin contar al dato)
template <typename T>
void BST<T>::ancestors(const T& value) {
    if (!find(value)) {
        std::cout << "El dato no esta en el arbol" << std::endl;
        return;
    }
    if (value == root->data) {
        std::cout << "Es la raiz, no tiene ancestros" << std::endl;
        return;
    }
    Node<T>* actual = root;
    while (actual->data != value) {
        std::cout << actual->data << " ";
        actual = (value < actual->data) ? actual->left : actual->right;
    }
    std::cout << std::endl;
}

// Regresa en que nivel esta el dato (la raiz es el nivel 1),
// o -1 si no esta en el arbol
template <typename T>
int BST<T>::whatLevelAmI(const T& value) {
    Node<T>* actual = root;
    int nivel = 1;
    while (actual != nullptr) {
        if (value == actual->data) {
            return nivel;
        }
        actual = (value < actual->data) ? actual->left : actual->right;
        nivel++;
    }
    return -1;
}

// Regresa true si el arbol no tiene nodos
template <typename T>
bool BST<T>::isEmpty() {
    return root == nullptr;
}
