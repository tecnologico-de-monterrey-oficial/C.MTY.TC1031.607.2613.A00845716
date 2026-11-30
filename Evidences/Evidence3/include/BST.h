// Diego Contreras
// A00845716

// Arbol Binario de Busqueda que cuenta repetidos. Viene del bst.h de la
// Act 2.5, pero ahora cada nodo guarda una llave y cuantas veces se ha
// insertado: si la llave ya existe no se crea otro nodo, solo se suma 1
// a su contador.
//
// La llave se compara con <, asi que para las IPs se usa la IP convertida
// a numero y el orden queda numerico, no de texto.

#pragma once

// Un nodo del arbol: la llave, cuantas veces aparece y sus dos hijos.
template <typename T>
struct NodoBST {
    T llave;
    int contador;
    NodoBST<T>* left;  // aqui van las llaves mas chicas
    NodoBST<T>* right; // aqui van las llaves mas grandes

    NodoBST(const T& valor) : llave(valor), contador(1), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST {
    private:
        NodoBST<T>* root = nullptr;
        int nodos = 0;

        int height(NodoBST<T>* nodo) const;
        template <typename Visitar>
        void inorden(NodoBST<T>* nodo, Visitar& visitar) const;
        void borrarTodo(NodoBST<T>* nodo);
    public:
        BST() {}
        ~BST();

        // El arbol maneja su propia memoria, asi que no se deja copiar
        // (una copia borraria los mismos nodos dos veces).
        BST(const BST&) = delete;
        BST& operator=(const BST&) = delete;

        void insert(const T& llave);
        int search(const T& llave, int& comparaciones) const;
        int size() const;
        int height() const;
        bool empty() const;

        // Recorre de la llave mas chica a la mas grande y por cada nodo
        // llama visitar(llave, contador).
        template <typename Visitar>
        void inorden(Visitar visitar) const;
};

template <typename T>
BST<T>::~BST() {
    borrarTodo(root);
}

// Borra primero los hijos y luego el nodo.
template <typename T>
void BST<T>::borrarTodo(NodoBST<T>* nodo) {
    if (nodo == nullptr) {
        return;
    }
    borrarTodo(nodo->left);
    borrarTodo(nodo->right);
    delete nodo;
}

// Baja por el arbol buscando la llave. Si la encuentra le suma 1 a su
// contador; si llega a un lugar vacio, ahi cuelga un nodo nuevo.
template <typename T>
void BST<T>::insert(const T& llave) {
    if (root == nullptr) {
        root = new NodoBST<T>(llave);
        nodos++;
        return;
    }
    NodoBST<T>* actual = root;
    while (true) {
        if (llave < actual->llave) {
            if (actual->left == nullptr) {
                actual->left = new NodoBST<T>(llave);
                nodos++;
                return;
            }
            actual = actual->left;
        } else if (actual->llave < llave) {
            if (actual->right == nullptr) {
                actual->right = new NodoBST<T>(llave);
                nodos++;
                return;
            }
            actual = actual->right;
        } else {
            actual->contador++; // ya estaba: solo se cuenta otra vez
            return;
        }
    }
}

// Regresa cuantas veces se inserto la llave (0 si no esta).
// En comparaciones deja cuantos nodos reviso: en cada nodo se compara la
// llave buscada contra la del nodo y se decide si es igual, menor o mayor.
// Por eso nunca pasa de la altura del arbol.
template <typename T>
int BST<T>::search(const T& llave, int& comparaciones) const {
    comparaciones = 0;
    NodoBST<T>* actual = root;
    while (actual != nullptr) {
        comparaciones++;
        if (llave < actual->llave) {
            actual = actual->left;
        } else if (actual->llave < llave) {
            actual = actual->right;
        } else {
            return actual->contador;
        }
    }
    return 0;
}

// Cuantos nodos tiene, o sea cuantas llaves distintas.
template <typename T>
int BST<T>::size() const {
    return nodos;
}

// Altura = cuantos niveles tiene el arbol (vacio = 0, solo raiz = 1).
template <typename T>
int BST<T>::height() const {
    return height(root);
}

// La altura de un nodo es 1 mas la altura de su hijo mas alto.
template <typename T>
int BST<T>::height(NodoBST<T>* nodo) const {
    if (nodo == nullptr) {
        return 0;
    }
    int izquierda = height(nodo->left);
    int derecha = height(nodo->right);
    return 1 + (izquierda > derecha ? izquierda : derecha);
}

template <typename T>
bool BST<T>::empty() const {
    return root == nullptr;
}

template <typename T>
template <typename Visitar>
void BST<T>::inorden(Visitar visitar) const {
    inorden(root, visitar);
}

// Izquierda, nodo, derecha: las llaves salen de menor a mayor.
template <typename T>
template <typename Visitar>
void BST<T>::inorden(NodoBST<T>* nodo, Visitar& visitar) const {
    if (nodo == nullptr) {
        return;
    }
    inorden(nodo->left, visitar);
    visitar(nodo->llave, nodo->contador);
    inorden(nodo->right, visitar);
}
