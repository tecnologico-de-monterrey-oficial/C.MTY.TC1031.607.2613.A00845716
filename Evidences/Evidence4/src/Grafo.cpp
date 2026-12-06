// Diego Contreras
// A00845716

#include "Grafo.h"
#include "normalizar.h"

#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

bool Grafo::vaAntes(int a, int b) const {
    if (claves[a] != claves[b]) {
        return claves[a] < claves[b];
    }
    return nombres[a] < nombres[b];
}

int Grafo::agregarCiudad(const std::string& nombre) {
    std::string clave = normalizar(nombre);
    int indice = tabla.search(clave);
    if (indice != -1) {
        return indice;  // ya existia
    }
    indice = numCiudades();
    nombres.push_back(nombre);
    claves.push_back(clave);
    adyacencias.push_back(std::vector<Arista>());
    tabla.insert(clave, indice);
    return indice;
}

int Grafo::buscarCiudad(const std::string& nombre, int& comparaciones) const {
    return tabla.search(normalizar(nombre), comparaciones);
}

int Grafo::buscarCiudad(const std::string& nombre) const {
    int comparaciones;
    return buscarCiudad(nombre, comparaciones);
}

bool Grafo::agregarArista(int origen, int destino, const Tramo& tren, const Tramo& carro) {
    if (origen < 0 || origen >= numCiudades() || destino < 0 || destino >= numCiudades()) {
        throw std::out_of_range("agregarArista: ciudad que no existe");
    }
    if (buscarArista(origen, destino) != nullptr) {
        return false;  // ya habia una arista origen -> destino
    }

    // Buscar el lugar: antes del primer vecino que va despues del nuevo
    std::vector<Arista>& lista = adyacencias[origen];
    int lugar = 0;
    while (lugar < (int)lista.size() && vaAntes(lista[lugar].destino, destino)) {
        lugar++;
    }

    Arista nueva;
    nueva.destino = destino;
    nueva.tren = tren;
    nueva.carro = carro;
    lista.insert(lista.begin() + lugar, nueva);
    numAristas++;
    return true;
}

const Arista* Grafo::buscarArista(int origen, int destino) const {
    for (const Arista& arista : adyacencias[origen]) {
        if (arista.destino == destino) {
            return &arista;
        }
    }
    return nullptr;
}

int Grafo::numCiudades() const {
    return (int)nombres.size();
}

int Grafo::getNumAristas() const {
    return numAristas;
}

const std::string& Grafo::nombre(int v) const {
    return nombres[v];
}

const std::string& Grafo::clave(int v) const {
    return claves[v];
}

const std::vector<Arista>& Grafo::vecinos(int v) const {
    return adyacencias[v];
}

const TablaHash& Grafo::getTabla() const {
    return tabla;
}

// BFS con cola: primero todas las ciudades a 1 arista, luego las de 2, etc.
ResultadoBFS Grafo::bfs(int inicio) const {
    if (inicio < 0 || inicio >= numCiudades()) {
        throw std::out_of_range("bfs: ciudad que no existe");
    }
    ResultadoBFS resultado;
    resultado.nivel = std::vector<int>(numCiudades(), -1);

    std::queue<int> cola;
    resultado.nivel[inicio] = 0;
    cola.push(inicio);
    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();
        resultado.orden.push_back(actual);
        for (const Arista& arista : adyacencias[actual]) {
            if (!arista.tren.existe && !arista.carro.existe) {
                continue;
            }
            // nivel -1 = todavia no se ha visto
            if (resultado.nivel[arista.destino] == -1) {
                resultado.nivel[arista.destino] = resultado.nivel[actual] + 1;
                cola.push(arista.destino);
            }
        }
    }
    return resultado;
}

// DFS en preorden: se anota la ciudad al llegar y luego se baja por
// cada vecino no visitado, uno por uno, hasta el fondo.
std::vector<int> Grafo::dfs(int inicio) const {
    if (inicio < 0 || inicio >= numCiudades()) {
        throw std::out_of_range("dfs: ciudad que no existe");
    }
    std::vector<bool> visitado(numCiudades(), false);
    std::vector<int> orden;
    dfsVisitar(inicio, visitado, orden);
    return orden;
}

void Grafo::dfsVisitar(int v, std::vector<bool>& visitado, std::vector<int>& orden) const {
    visitado[v] = true;
    orden.push_back(v);
    for (const Arista& arista : adyacencias[v]) {
        if (!arista.tren.existe && !arista.carro.existe) {
            continue;
        }
        if (!visitado[arista.destino]) {
            dfsVisitar(arista.destino, visitado, orden);
        }
    }
}
