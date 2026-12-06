// Diego Contreras
// A00845716

// Dijkstra con el MinHeap propio (Heap.h, el de la Evidencia 3) y
// eliminacion perezosa: cuando se encuentra una distancia mejor para una
// ciudad no se busca su dato viejo dentro del heap, se mete uno nuevo.
// Los datos viejos se reconocen al sacarlos y se descartan.
//
// El medio (tren o carro) y la metrica (km o minutos) son parametros, asi la
// misma funcion da las cuatro respuestas de la opcion 4.

#pragma once

#include "Grafo.h"

#include <limits>
#include <vector>

// Distancia de una ciudad a la que no se puede llegar
const int INFINITO = std::numeric_limits<int>::max();

struct ResultadoDijkstra {
    std::vector<int> distancia;  // mejor distancia desde el origen (INFINITO = no se llega)
    std::vector<int> anterior;   // de que ciudad se llega en la mejor ruta (-1 = ninguna)

    // Contadores
    long long pushes = 0;           // datos que se metieron al heap
    long long pops = 0;             // datos que se sacaron del heap
    long long popsDescartados = 0;  // sacados que eran viejos (la ciudad ya estaba terminada)
    long long relajaciones = 0;     // aristas revisadas para intentar mejorar una distancia
};

ResultadoDijkstra dijkstra(const Grafo& grafo, int origen, Medio medio, Metrica metrica);

// Ruta de origen a destino con las dos ciudades incluidas.
// Si no se puede llegar regresa una ruta vacia.
std::vector<int> reconstruirRuta(const ResultadoDijkstra& resultado, int origen, int destino);

// Lo que suma una ruta por un medio: km, minutos y cuantos tramos (aristas) tiene.
struct TotalesRuta {
    int km = 0;
    int minutos = 0;
    int tramos = 0;
};

TotalesRuta calcularTotales(const Grafo& grafo, const std::vector<int>& ruta, Medio medio);
