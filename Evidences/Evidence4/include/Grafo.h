// Diego Contreras
// A00845716

// Grafo dirigido de ciudades con lista de adyacencias.
// Cada ciudad es un vertice con un indice (0, 1, 2...). Para encontrar el
// indice a partir del nombre se usa la tabla hash (clave = nombre normalizado).
// Cada arista A -> B guarda, para tren y para carro, los minutos y los km;
// si ese medio no conecta A con B, se marca que no existe.

#pragma once

#include "TablaHash.h"

#include <string>
#include <vector>

enum class Medio { Tren, Carro };
enum class Metrica { Km, Minutos };

// Lo que cuesta ir por un medio (tren o carro) en una arista.
struct Tramo {
    bool existe = false;  // false = no hay conexion por este medio
    int minutos = 0;
    int km = 0;

    // El peso para Dijkstra segun la metrica que se pida
    int valor(Metrica metrica) const {
        return metrica == Metrica::Km ? km : minutos;
    }
};

struct Arista {
    int destino;
    Tramo tren;
    Tramo carro;

    const Tramo& tramo(Medio medio) const {
        return medio == Medio::Tren ? tren : carro;
    }
};

// Resultado del BFS: las ciudades en el orden en que se visitaron y el
// nivel de cada una (cuantas aristas hay desde el inicio; -1 = no se llego).
struct ResultadoBFS {
    std::vector<int> orden;
    std::vector<int> nivel;
};

class Grafo {
    private:
        std::vector<std::string> nombres;  // nombre original de cada ciudad
        std::vector<std::string> claves;   // nombre normalizado de cada ciudad
        std::vector<std::vector<Arista>> adyacencias;  // vecinos de cada ciudad
        TablaHash tabla;                   // nombre normalizado -> indice
        int numAristas = 0;

        void dfsVisitar(int v, std::vector<bool>& visitado, std::vector<int>& orden) const;

    public:
        // true si la ciudad a va antes que la b en orden alfabetico:
        // por nombre normalizado y, si empatan, por nombre original.
        bool vaAntes(int a, int b) const;

        // Regresa el indice de la ciudad. Si no existia la agrega.
        int agregarCiudad(const std::string& nombre);

        // Regresa el indice de la ciudad, o -1 si no existe.
        // Acepta el nombre con o sin acentos y en mayusculas o minusculas.
        int buscarCiudad(const std::string& nombre) const;
        int buscarCiudad(const std::string& nombre, int& comparaciones) const;

        // Agrega la arista origen -> destino en el lugar que le toca para que
        // los vecinos queden en orden alfabetico.
        // Si ya habia una arista origen -> destino no la cambia y regresa false.
        bool agregarArista(int origen, int destino, const Tramo& tren, const Tramo& carro);

        // La arista origen -> destino, o nullptr si no existe.
        const Arista* buscarArista(int origen, int destino) const;

        int numCiudades() const;
        int getNumAristas() const;
        const std::string& nombre(int v) const;
        const std::string& clave(int v) const;
        const std::vector<Arista>& vecinos(int v) const;
        const TablaHash& getTabla() const;

        // Recorridos desde inicio. Una arista se puede usar si existe por
        // tren o por carro. Los vecinos se visitan en orden alfabetico.
        ResultadoBFS bfs(int inicio) const;
        std::vector<int> dfs(int inicio) const;  // preorden recursivo
};
