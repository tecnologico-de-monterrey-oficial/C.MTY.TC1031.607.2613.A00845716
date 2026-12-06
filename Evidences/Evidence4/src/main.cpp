// Diego Contreras
// A00845716

// Programa principal de la Evidencia 4: lee EuropeCities2026.csv, arma el
// grafo (con la tabla hash para encontrar cada ciudad por su nombre) y
// muestra el menu. Responde la ruta mas corta (km) y la mas rapida (tiempo)
// entre dos ciudades, en tren y en carro.

#include "Dijkstra.h"
#include "Grafo.h"
#include "MergeSort.h"
#include "entrada.h"
#include "lector.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

const std::string ARCHIVO = "data/EuropeCities2026.csv";
const std::string CARPETA_SALIDA = "out";

// ---------- Formato ----------

// Cuantas letras se ven en pantalla. En UTF-8 la "á" son 2 bytes pero se ve
// como una sola letra: los bytes que continuan una letra tienen la forma 10xxxxxx.
int anchoVisible(const std::string& texto) {
    int ancho = 0;
    for (char c : texto) {
        if (((unsigned char)c & 0xC0) != 0x80) {
            ancho++;
        }
    }
    return ancho;
}

// Agrega espacios a la derecha hasta que el texto ocupe "ancho" letras.
// (setw cuenta bytes y descuadra las columnas con nombres con acento.)
std::string rellenar(const std::string& texto, int ancho) {
    int faltan = ancho - anchoVisible(texto);
    if (faltan <= 0) {
        return texto;
    }
    return texto + std::string(faltan, ' ');
}

// Abre un archivo dentro de out/ (crea la carpeta si no existe).
bool abrirSalida(std::ofstream& archivo, const std::string& nombre) {
    std::error_code error;
    std::filesystem::create_directories(CARPETA_SALIDA, error);
    archivo.open(CARPETA_SALIDA + "/" + nombre);
    if (!archivo.is_open()) {
        std::cout << "No se pudo crear " << CARPETA_SALIDA << "/" << nombre << std::endl;
        return false;
    }
    return true;
}

// ---------- Ayudas ----------

// Todas las ciudades en orden alfabetico (Merge Sort por nombre normalizado y,
// si empatan, por nombre original). comparaciones dice cuantas hizo.
std::vector<int> ciudadesEnOrden(const Grafo& grafo, long long& comparaciones) {
    std::vector<int> ciudades;
    for (int v = 0; v < grafo.numCiudades(); v++) {
        ciudades.push_back(v);
    }
    comparaciones = mergeSort(ciudades, [&grafo](int a, int b) { return grafo.vaAntes(a, b); });
    return ciudades;
}

// Posicion (desde 1) de la ciudad v en la lista
int posicionEn(const std::vector<int>& lista, int v) {
    for (int i = 0; i < (int)lista.size(); i++) {
        if (lista[i] == v) {
            return i + 1;
        }
    }
    return -1;
}

// Pide una ciudad y la vuelve a pedir hasta que exista.
// cual es "de inicio", "de origen" o "de destino".
int leerCiudad(const Grafo& grafo, const std::string& cual) {
    while (true) {
        std::string nombre = leerTextoNoVacio("Ciudad " + cual + ": ");
        int v = grafo.buscarCiudad(nombre);
        if (v != -1) {
            return v;
        }
        std::cout << "La ciudad " << cual << " \"" << nombre
                  << "\" no existe en el grafo. Escribela otra vez." << std::endl;
    }
}

// Ciudades no visitadas, en orden alfabetico, separadas por ", " (o "-" si no hay)
std::string noAlcanzables(const Grafo& grafo, const std::vector<int>& visitadas) {
    std::vector<bool> visitada(grafo.numCiudades(), false);
    for (int v : visitadas) {
        visitada[v] = true;
    }
    long long comparaciones;
    std::string texto;
    for (int v : ciudadesEnOrden(grafo, comparaciones)) {
        if (!visitada[v]) {
            if (!texto.empty()) {
                texto += ", ";
            }
            texto += grafo.nombre(v);
        }
    }
    return texto.empty() ? "-" : texto;
}

// "3:19 650 km", o "-" si el medio no existe
std::string describirTramo(const Tramo& tramo) {
    if (!tramo.existe) {
        return "-";
    }
    return formatoTiempo(tramo.minutos) + " " + std::to_string(tramo.km) + " km";
}

// ---------- Carga ----------

void mostrarReporteCarga(const ResultadoCarga& carga, const Grafo& grafo) {
    std::cout << "===== Carga de " << ARCHIVO << " =====" << std::endl;
    if (!carga.descartados.empty()) {
        std::cout << "Renglones descartados:" << std::endl;
        for (const Descartado& malo : carga.descartados) {
            std::cout << "  Linea " << std::setw(3) << malo.linea << ": " << malo.motivo << std::endl;
            std::cout << "             \"" << malo.texto << "\"" << std::endl;
        }
    }
    std::cout << "Resumen:" << std::endl;
    std::cout << "  Renglones leidos:   " << carga.renglonesLeidos << " (sin el encabezado)" << std::endl;
    std::cout << "  Validos:            " << carga.rutas.size() << std::endl;
    std::cout << "  Descartados:        " << carga.descartados.size() << std::endl;
    std::cout << "  Ciudades:           " << grafo.numCiudades() << std::endl;
    std::cout << "  Conexiones:         " << grafo.getNumAristas() << std::endl;
    std::cout << "  ";
    grafo.getTabla().imprimirEstadisticas(std::cout);
}

// ---------- Opcion 1: ciudades en orden alfabetico ----------

void opcionOrdenAlfabetico(const Grafo& grafo) {
    int n = grafo.numCiudades();
    int malaga = grafo.buscarCiudad("Málaga");
    int ostersund = grafo.buscarCiudad("Östersund");

    // Prediccion antes de ordenar
    int prediccionMalaga = -1;
    int prediccionOstersund = -1;
    if (malaga != -1 || ostersund != -1) {
        std::cout << "Antes de ordenar, tu prediccion (posicion de 1 a " << n << "):" << std::endl;
    }
    if (malaga != -1) {
        prediccionMalaga = leerEntero("  En que posicion quedara " + grafo.nombre(malaga) + "? ", 1, n);
    }
    if (ostersund != -1) {
        prediccionOstersund = leerEntero("  En que posicion quedara " + grafo.nombre(ostersund) + "? ", 1, n);
    }

    long long comparaciones;
    std::vector<int> orden = ciudadesEnOrden(grafo, comparaciones);

    std::cout << std::endl << "Algoritmo: Merge Sort (por nombre normalizado; si empatan, por nombre original)" << std::endl;
    std::cout << "Ciudades: " << n << " | Comparaciones: " << comparaciones << std::endl << std::endl;

    // En 3 columnas, de arriba hacia abajo
    int filas = (n + 2) / 3;
    for (int fila = 0; fila < filas; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            int i = columna * filas + fila;
            if (i < n) {
                std::string numero = std::to_string(i + 1) + ".";
                std::cout << "  " << std::setw(4) << numero << " " << rellenar(grafo.nombre(orden[i]), 24);
            }
        }
        std::cout << std::endl;
    }

    std::ofstream archivo;
    if (abrirSalida(archivo, "output602-1.out")) {
        for (int v : orden) {
            archivo << grafo.nombre(v) << "\n";
        }
        std::cout << std::endl << "Se genero " << CARPETA_SALIDA << "/output602-1.out (una ciudad por linea)." << std::endl;
    }

    // Prediccion contra resultado, y que pasaria comparando los string sin normalizar
    if (malaga == -1 && ostersund == -1) {
        return;
    }
    std::vector<int> crudo = orden;
    mergeSort(crudo, [&grafo](int a, int b) { return grafo.nombre(a) < grafo.nombre(b); });

    std::cout << std::endl << "Prediccion contra resultado:" << std::endl;
    int ciudades[2] = {malaga, ostersund};
    int predicciones[2] = {prediccionMalaga, prediccionOstersund};
    for (int i = 0; i < 2; i++) {
        int v = ciudades[i];
        if (v == -1) {
            continue;
        }
        int real = posicionEn(orden, v);
        std::cout << "  " << rellenar(grafo.nombre(v), 10) << " prediccion " << std::setw(2) << predicciones[i]
                  << ", quedo en la " << std::setw(2) << real
                  << (predicciones[i] == real ? "  (acertaste)" : "  (no acertaste)")
                  << " | comparando los string sin normalizar quedaria en la " << posicionEn(crudo, v) << std::endl;
    }
    std::cout << "  Sin normalizar, la \"á\" y la \"Ö\" empiezan con el byte 0xC3, que es mayor que" << std::endl;
    std::cout << "  cualquier letra sin acento: Málaga quedaria despues de todas las M y Östersund al final." << std::endl;
}

// ---------- Opcion 2: lista de adyacencias ----------

void opcionListaAdyacencias(const Grafo& grafo) {
    long long comparaciones;
    std::vector<int> orden = ciudadesEnOrden(grafo, comparaciones);

    std::ofstream archivo;
    bool hayArchivo = abrirSalida(archivo, "output602-2.out");
    for (int v : orden) {
        // Los vecinos ya estan en orden alfabetico dentro del grafo
        std::string linea = grafo.nombre(v) + " -> ";
        const std::vector<Arista>& vecinos = grafo.vecinos(v);
        if (vecinos.empty()) {
            linea += "-";
        }
        for (int i = 0; i < (int)vecinos.size(); i++) {
            if (i > 0) {
                linea += ", ";
            }
            linea += grafo.nombre(vecinos[i].destino) + " (tren " + describirTramo(vecinos[i].tren) +
                     " | carro " + describirTramo(vecinos[i].carro) + ")";
        }
        std::cout << linea << std::endl;
        if (hayArchivo) {
            archivo << linea << "\n";
        }
    }
    if (hayArchivo) {
        std::cout << std::endl << "Se genero " << CARPETA_SALIDA << "/output602-2.out" << std::endl;
    }
    std::cout << std::endl;
    grafo.getTabla().imprimirEstadisticas(std::cout);
}

// ---------- Opcion 3: recorridos ----------

void opcionRecorridos(const Grafo& grafo) {
    int inicio = leerCiudad(grafo, "de inicio");
    ResultadoBFS bfs = grafo.bfs(inicio);
    std::vector<int> dfs = grafo.dfs(inicio);
    std::string faltan = noAlcanzables(grafo, bfs.orden);  // BFS y DFS llegan a las mismas

    std::cout << std::endl << "BFS desde " << grafo.nombre(inicio) << " (por tren o carro):" << std::endl;
    std::cout << "     #  " << rellenar("Ciudad", 26) << "Nivel" << std::endl;
    for (int i = 0; i < (int)bfs.orden.size(); i++) {
        int v = bfs.orden[i];
        std::cout << "  " << std::setw(4) << i + 1 << "  " << rellenar(grafo.nombre(v), 26)
                  << std::setw(5) << bfs.nivel[v] << std::endl;
    }

    std::cout << std::endl << "DFS desde " << grafo.nombre(inicio) << " (preorden):" << std::endl;
    for (int i = 0; i < (int)dfs.size(); i++) {
        std::cout << "  " << std::setw(4) << i + 1 << "  " << grafo.nombre(dfs[i]) << std::endl;
    }

    std::cout << std::endl << "Ciudades alcanzadas: " << bfs.orden.size() << " de " << grafo.numCiudades() << std::endl;
    std::cout << "No alcanzables: " << faltan << std::endl;

    std::ofstream archivoBFS;
    std::ofstream archivoDFS;
    if (abrirSalida(archivoBFS, "output602-3.out") && abrirSalida(archivoDFS, "output602-4.out")) {
        for (int v : bfs.orden) {
            archivoBFS << grafo.nombre(v) << "\n";
        }
        archivoBFS << "No alcanzables: " << faltan << "\n";
        for (int v : dfs) {
            archivoDFS << grafo.nombre(v) << "\n";
        }
        archivoDFS << "No alcanzables: " << faltan << "\n";
        std::cout << "Se generaron " << CARPETA_SALIDA << "/output602-3.out (BFS) y "
                  << CARPETA_SALIDA << "/output602-4.out (DFS)." << std::endl;
    }
}

// ---------- Opcion 4: rutas entre dos ciudades ----------

// Lo que se calcula para cada una de las 4 combinaciones
struct Caso {
    Medio medio;
    Metrica metrica;
    std::string medioTexto;   // "tren" o "carro"
    std::string criterio;     // "mas corta (km)" o "mas rapida (tiempo)"
    std::vector<int> ruta;    // vacia si no hay ruta
    TotalesRuta totales;
    ResultadoDijkstra dijkstra;
};

std::string rutaComoTexto(const Grafo& grafo, const std::vector<int>& ruta) {
    std::string texto;
    for (int i = 0; i < (int)ruta.size(); i++) {
        if (i > 0) {
            texto += " -> ";
        }
        texto += grafo.nombre(ruta[i]);
    }
    return texto;
}

void opcionRutas(const Grafo& grafo) {
    int origen = leerCiudad(grafo, "de origen");
    int destino;
    while (true) {
        destino = leerCiudad(grafo, "de destino");
        if (destino != origen) {
            break;
        }
        std::cout << "El origen y el destino son la misma ciudad (" << grafo.nombre(origen)
                  << "). Escribe un destino diferente." << std::endl;
    }
    std::string desde = grafo.nombre(origen);
    std::string hasta = grafo.nombre(destino);

    // Prediccion antes de calcular
    std::cout << std::endl << "Antes de calcular, tu prediccion:" << std::endl;
    bool prediccionMisma = leerSiNo("  La ruta mas corta y la mas rapida seran la misma? (si/no): ");
    int prediccionMedio = leerEleccion("  Que sera mas rapido, el tren o el carro? (tren/carro): ", {"tren", "carro"});

    Caso casos[4] = {
        {Medio::Tren, Metrica::Km, "tren", "mas corta (km)", {}, {}, {}},
        {Medio::Tren, Metrica::Minutos, "tren", "mas rapida (tiempo)", {}, {}, {}},
        {Medio::Carro, Metrica::Km, "carro", "mas corta (km)", {}, {}, {}},
        {Medio::Carro, Metrica::Minutos, "carro", "mas rapida (tiempo)", {}, {}, {}},
    };

    std::cout << std::endl << "===== De " << desde << " a " << hasta << " =====" << std::endl;
    for (Caso& caso : casos) {
        caso.dijkstra = dijkstra(grafo, origen, caso.medio, caso.metrica);
        caso.ruta = reconstruirRuta(caso.dijkstra, origen, destino);

        std::cout << std::endl << "En " << caso.medioTexto << ", ruta " << caso.criterio << ":" << std::endl;
        if (caso.ruta.empty()) {
            std::cout << "  No hay ruta en " << caso.medioTexto << " de " << desde << " a " << hasta << "." << std::endl;
        } else {
            caso.totales = calcularTotales(grafo, caso.ruta, caso.medio);
            std::cout << "  Ruta:      " << rutaComoTexto(grafo, caso.ruta) << std::endl;
            std::cout << "  Distancia: " << caso.totales.km << " km | Tiempo: " << formatoTiempo(caso.totales.minutos)
                      << " h | Tramos: " << caso.totales.tramos << std::endl;
        }
        std::cout << "  Dijkstra:  push " << caso.dijkstra.pushes << " | pop " << caso.dijkstra.pops
                  << " | pops descartados " << caso.dijkstra.popsDescartados
                  << " | relajaciones " << caso.dijkstra.relajaciones << std::endl;
    }

    // Tabla resumen
    std::cout << std::endl << "Resumen:" << std::endl;
    std::cout << "  " << rellenar("Medio", 7) << rellenar("Ruta", 21) << std::setw(10) << "Distancia"
              << std::setw(10) << "Tiempo" << std::setw(8) << "Tramos" << std::setw(7) << "Push"
              << std::setw(6) << "Pop" << std::setw(13) << "Descartados" << std::setw(14) << "Relajaciones" << std::endl;
    for (const Caso& caso : casos) {
        std::cout << "  " << rellenar(caso.medioTexto, 7) << rellenar(caso.criterio, 21);
        if (caso.ruta.empty()) {
            std::cout << std::setw(10) << "-" << std::setw(10) << "-" << std::setw(8) << "-";
        } else {
            std::cout << std::setw(7) << caso.totales.km << " km" << std::setw(8) << formatoTiempo(caso.totales.minutos)
                      << " h" << std::setw(8) << caso.totales.tramos;
        }
        std::cout << std::setw(7) << caso.dijkstra.pushes << std::setw(6) << caso.dijkstra.pops
                  << std::setw(13) << caso.dijkstra.popsDescartados << std::setw(14) << caso.dijkstra.relajaciones << std::endl;
    }

    // Mas corta contra mas rapida en cada medio
    std::cout << std::endl;
    bool mismaEn[2] = {false, false};
    bool hayEn[2] = {false, false};
    for (int m = 0; m < 2; m++) {
        const Caso& corta = casos[2 * m];
        const Caso& rapida = casos[2 * m + 1];
        if (corta.ruta.empty()) {
            std::cout << "En " << corta.medioTexto << " no hay ruta." << std::endl;
            continue;
        }
        hayEn[m] = true;
        mismaEn[m] = corta.ruta == rapida.ruta;
        if (mismaEn[m]) {
            std::cout << "En " << corta.medioTexto << " la ruta mas corta y la mas rapida son la misma." << std::endl;
        } else {
            std::cout << "En " << corta.medioTexto << " la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide "
                      << corta.totales.km << " km y tarda " << formatoTiempo(corta.totales.minutos)
                      << " h; la mas rapida tarda " << formatoTiempo(rapida.totales.minutos) << " h y mide "
                      << rapida.totales.km << " km." << std::endl;
        }
    }

    // Que fue mas rapido
    int medioMasRapido = -1;  // 0 = tren, 1 = carro
    if (hayEn[0] && hayEn[1]) {
        int minutosTren = casos[1].totales.minutos;
        int minutosCarro = casos[3].totales.minutos;
        if (minutosTren < minutosCarro) {
            medioMasRapido = 0;
        } else if (minutosCarro < minutosTren) {
            medioMasRapido = 1;
        }
        std::cout << "Lo mas rapido: tren " << formatoTiempo(minutosTren) << " h contra carro "
                  << formatoTiempo(minutosCarro) << " h -> "
                  << (medioMasRapido == 0 ? "gana el tren." : medioMasRapido == 1 ? "gana el carro." : "empatan.")
                  << std::endl;
    } else if (hayEn[0] || hayEn[1]) {
        medioMasRapido = hayEn[0] ? 0 : 1;
        std::cout << "Solo hay ruta en " << (hayEn[0] ? "tren" : "carro") << "." << std::endl;
    } else {
        std::cout << "No existe ninguna ruta de " << desde << " a " << hasta
                  << " (ni en tren ni en carro)." << std::endl;
    }

    // Prediccion contra resultado
    std::cout << std::endl << "Tu prediccion contra el resultado:" << std::endl;
    std::cout << "  Misma ruta corta y rapida: dijiste " << (prediccionMisma ? "si" : "no") << ".";
    if (!hayEn[0] && !hayEn[1]) {
        std::cout << " No se puede comparar.";
    }
    for (int m = 0; m < 2; m++) {
        if (hayEn[m]) {
            std::cout << " En " << casos[2 * m].medioTexto << (mismaEn[m] ? " si" : " no")
                      << (mismaEn[m] == prediccionMisma ? " (acertaste)." : " (no acertaste).");
        }
    }
    std::cout << std::endl;
    std::cout << "  Mas rapido: dijiste " << (prediccionMedio == 0 ? "tren" : "carro") << ". ";
    if (medioMasRapido == -1) {
        std::cout << "No se puede comparar." << std::endl;
    } else {
        std::cout << "Fue " << (medioMasRapido == 0 ? "el tren" : "el carro")
                  << (medioMasRapido == prediccionMedio ? " (acertaste)." : " (no acertaste).") << std::endl;
    }
}

// ---------- Menu ----------

int main(int argc, char* argv[]) {
    // Se puede pasar otro archivo como argumento; si no, se usa el de data/
    std::string archivo = argc > 1 ? argv[1] : ARCHIVO;

    Grafo grafo;
    ResultadoCarga carga = cargarArchivo(archivo, grafo);
    if (!carga.abrioArchivo) {
        std::cout << "No se pudo abrir " << archivo << ". Corre el programa desde la carpeta Evidence4." << std::endl;
        return 1;
    }
    mostrarReporteCarga(carga, grafo);
    if (grafo.numCiudades() == 0) {
        std::cout << "El archivo no tiene ningun renglon valido." << std::endl;
        return 1;
    }

    while (true) {
        std::cout << std::endl << "===== Rutas por Europa =====" << std::endl;
        std::cout << "1. Ciudades en orden alfabetico" << std::endl;
        std::cout << "2. Lista de adyacencias" << std::endl;
        std::cout << "3. Recorridos del grafo (BFS y DFS)" << std::endl;
        std::cout << "4. Rutas entre dos ciudades" << std::endl;
        std::cout << "5. Salir" << std::endl;
        int opcion = leerEntero("Opcion: ", 1, 5);
        std::cout << std::endl;

        if (opcion == 1) {
            opcionOrdenAlfabetico(grafo);
        } else if (opcion == 2) {
            opcionListaAdyacencias(grafo);
        } else if (opcion == 3) {
            opcionRecorridos(grafo);
        } else if (opcion == 4) {
            opcionRutas(grafo);
        } else {
            std::cout << "Hasta luego." << std::endl;
            return 0;
        }
    }
}
