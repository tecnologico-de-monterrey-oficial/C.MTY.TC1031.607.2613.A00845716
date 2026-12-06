// Diego Contreras
// A00845716

#include "Dijkstra.h"
#include "Heap.h"

#include <stdexcept>
#include <vector>

namespace {

// Lo que se guarda en el heap: una ciudad y la distancia con la que se metio.
struct EnCola {
    int distancia;
    int vertice;

    // El MinHeap deja arriba al menor. Si empatan en distancia va primero el
    // indice menor, asi el resultado no depende de la suerte.
    bool operator<(const EnCola& otro) const {
        if (distancia != otro.distancia) {
            return distancia < otro.distancia;
        }
        return vertice < otro.vertice;
    }
};

} // namespace

ResultadoDijkstra dijkstra(const Grafo& grafo, int origen, Medio medio, Metrica metrica) {
    int n = grafo.numCiudades();
    if (origen < 0 || origen >= n) {
        throw std::out_of_range("dijkstra: ciudad que no existe");
    }

    ResultadoDijkstra resultado;
    resultado.distancia = std::vector<int>(n, INFINITO);
    resultado.anterior = std::vector<int>(n, -1);
    std::vector<bool> terminada(n, false);  // ya tiene su distancia final

    MinHeap<EnCola> heap;
    resultado.distancia[origen] = 0;
    heap.push({0, origen});
    resultado.pushes++;

    while (!heap.empty()) {
        EnCola actual = heap.top();
        heap.pop();
        resultado.pops++;

        // Eliminacion perezosa: si la ciudad ya se termino con una distancia
        // menor, este dato es viejo y se tira.
        if (terminada[actual.vertice]) {
            resultado.popsDescartados++;
            continue;
        }
        terminada[actual.vertice] = true;

        // Relajar: ver si pasando por esta ciudad se llega mas barato a cada vecino
        for (const Arista& arista : grafo.vecinos(actual.vertice)) {
            const Tramo& tramo = arista.tramo(medio);
            if (!tramo.existe) {
                continue;  // por este medio no hay conexion
            }
            int peso = tramo.valor(metrica);
            if (peso < 0) {
                // Dijkstra da rutas equivocadas con pesos negativos
                throw std::invalid_argument("dijkstra: hay un peso negativo");
            }
            resultado.relajaciones++;
            int nueva = resultado.distancia[actual.vertice] + peso;
            if (nueva < resultado.distancia[arista.destino]) {
                resultado.distancia[arista.destino] = nueva;
                resultado.anterior[arista.destino] = actual.vertice;
                heap.push({nueva, arista.destino});
                resultado.pushes++;
            }
        }
    }
    return resultado;
}

std::vector<int> reconstruirRuta(const ResultadoDijkstra& resultado, int origen, int destino) {
    std::vector<int> ruta;
    if (resultado.distancia[destino] == INFINITO) {
        return ruta;  // no se puede llegar
    }

    // Se camina hacia atras con "anterior" desde el destino hasta el origen...
    for (int v = destino; v != -1; v = resultado.anterior[v]) {
        ruta.push_back(v);
        if (v == origen) {
            break;
        }
    }
    // ...y se voltea para que quede de origen a destino
    for (int i = 0, j = (int)ruta.size() - 1; i < j; i++, j--) {
        int temp = ruta[i];
        ruta[i] = ruta[j];
        ruta[j] = temp;
    }
    return ruta;
}

TotalesRuta calcularTotales(const Grafo& grafo, const std::vector<int>& ruta, Medio medio) {
    TotalesRuta totales;
    for (int i = 0; i + 1 < (int)ruta.size(); i++) {
        const Arista* arista = grafo.buscarArista(ruta[i], ruta[i + 1]);
        if (arista == nullptr || !arista->tramo(medio).existe) {
            throw std::logic_error("calcularTotales: la ruta usa una arista que no existe");
        }
        totales.km += arista->tramo(medio).km;
        totales.minutos += arista->tramo(medio).minutos;
        totales.tramos++;
    }
    return totales;
}
