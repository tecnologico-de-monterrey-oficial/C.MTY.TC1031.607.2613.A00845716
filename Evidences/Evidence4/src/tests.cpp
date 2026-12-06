// Diego Contreras
// A00845716

// Pruebas de la Parte A: normalizacion de nombres, tabla hash, grafo
// (BFS y DFS) y Dijkstra, con un grafo chico hecho a mano cuyo resultado
// se calculo en papel. Despues prueba el lector del CSV y corre el
// experimento B.3 (polinomial contra primera letra).
// Tiene su propio main, asi que se compila aparte del programa. Se corre
// desde la carpeta Evidence4 (usa data/EuropeCities2026.csv):
//   g++ -std=c++20 -Wall -Wextra -Iinclude src/tests.cpp src/normalizar.cpp
//       src/TablaHash.cpp src/Grafo.cpp src/Dijkstra.cpp src/lector.cpp -o build/tests

#include "Dijkstra.h"
#include "Grafo.h"
#include "Heap.h"
#include "TablaHash.h"
#include "lector.h"
#include "normalizar.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static int pasadas = 0;
static int fallidas = 0;

// Imprime OK o FALLA con el nombre de la prueba.
static void revisar(bool condicion, const string& nombre) {
    if (condicion) {
        pasadas++;
        cout << "  OK     " << nombre << endl;
    } else {
        fallidas++;
        cout << "  FALLA  " << nombre << endl;
    }
}

// Arma un Tramo. Con existe = false se ignoran minutos y km.
static Tramo tramo(bool existe, int minutos, int km) {
    Tramo t;
    t.existe = existe;
    t.minutos = minutos;
    t.km = km;
    return t;
}

static const Tramo NO_HAY = tramo(false, 0, 0);

static void pruebasNormalizar() {
    cout << "Normalizacion de nombres" << endl;
    revisar(normalizar("Málaga") == "malaga", "Málaga -> malaga");
    revisar(normalizar("MALAGA") == "malaga", "MALAGA -> malaga");
    revisar(normalizar("Östersund") == "ostersund", "Östersund -> ostersund");
    revisar(normalizar("Santiago de Compostela") == "santiago de compostela",
            "con espacios: santiago de compostela");
    revisar(normalizar("Höfn") == "hofn", "Höfn -> hofn");
    revisar(normalizar("Almería") == "almeria", "Almería -> almeria (la í)");
    revisar(normalizar("ÍSAFJÖRÐUR") == "isafjordur", "mayusculas con acento: ÍSAFJÖRÐUR");
    revisar(normalizar("Kraków") == "krakow", "Kraków -> krakow");
    revisar(normalizar("Gießen") == "giessen", "ß -> ss");
    // "a" + acento suelto (U+0301), como lo escriben algunos programas
    revisar(normalizar("Ma" "\xCC\x81" "laga") == "malaga", "a con acento suelto -> malaga");
}

static void pruebasTablaHash() {
    cout << endl << "Tabla hash" << endl;

    // A mano: 'a' = 97, 'b' = 98
    // polinomial: 97 mod 11 = 9; (9 * 31 + 98) mod 11 = 377 mod 11 = 3
    revisar(hashPolinomial("ab", 11) == 3, "polinomial de \"ab\" con m = 11 es 3");
    revisar(hashPrimeraLetra("ab", 11) == 9, "primera letra de \"ab\" con m = 11 es 97 mod 11 = 9");

    revisar(primoMayorOIgual(22) == 23 && primoMayorOIgual(46) == 47 &&
            primoMayorOIgual(94) == 97 && primoMayorOIgual(23) == 23,
            "primer primo >= 22, 46, 94 y 23");

    TablaHash tabla;
    revisar(tabla.getM() == 11 && tabla.getN() == 0 && tabla.casillasVacias() == 11 &&
            tabla.getRehashes() == 0, "tabla nueva: m = 11, n = 0, 11 vacias");

    // 8/11 = 0.73 todavia no crece; 9/11 = 0.82 > 0.75 crece a 23
    for (int i = 0; i < 8; i++) {
        tabla.insert("ciudad" + to_string(i), i);
    }
    revisar(tabla.getM() == 11 && tabla.getRehashes() == 0, "con 8 claves sigue en m = 11");
    tabla.insert("ciudad8", 8);
    revisar(tabla.getM() == 23 && tabla.getRehashes() == 1, "con 9 claves crece a m = 23");

    // 17/23 = 0.74 no crece; 18/23 = 0.78 crece a 47
    for (int i = 9; i < 18; i++) {
        tabla.insert("ciudad" + to_string(i), i);
    }
    revisar(tabla.getM() == 47 && tabla.getRehashes() == 2 && tabla.getN() == 18,
            "con 18 claves crece a m = 47 (2 rehashes)");

    bool todasBien = true;
    for (int i = 0; i < 18; i++) {
        if (tabla.search("ciudad" + to_string(i)) != i) {
            todasBien = false;
        }
    }
    revisar(todasBien, "despues de los rehashes todas siguen con su valor");

    revisar(!tabla.insert("ciudad3", 99) && tabla.getN() == 18 && tabla.search("ciudad3") == 3,
            "insertar una clave repetida no la cambia");
    revisar(tabla.search("roma") == -1, "clave que no esta: -1");

    // Con la primera letra, "aa", "ab" y "ac" caen en la misma casilla (97 mod 11 = 9)
    TablaHash chica(hashPrimeraLetra);
    chica.insert("aa", 0);
    chica.insert("ab", 1);
    chica.insert("ac", 2);
    int comparaciones;
    revisar(chica.search("ac", comparaciones) == 2 && comparaciones == 3,
            "\"ac\" es la tercera de su lista: 3 comparaciones");
    revisar(chica.search("ad", comparaciones) == -1 && comparaciones == 3,
            "\"ad\" no esta: recorre la lista de 3");
    revisar(chica.search("zz", comparaciones) == -1 && comparaciones == 0,
            "lista vacia: 0 comparaciones");
    revisar(chica.listaMasLarga() == 3 && chica.casillasVacias() == 10,
            "lista mas larga 3, 10 casillas vacias");
    revisar(chica.promedioBusquedaExitosa() == 2.0, "promedio exitoso (1 + 2 + 3) / 3 = 2");
}

// Grafo hecho a mano (dirigido):
//
//   Ávila  -> Bilbao  tren 1:00 100 km | carro 1:30  90 km
//   Ávila  -> Cádiz   tren 3:20 300 km | carro 2:30 250 km
//   Bilbao -> Elche   tren 1:00 100 km | carro -
//   Bilbao -> Dénia   tren -           | carro 2:00 200 km
//   Elche  -> Dénia   tren 0:30  50 km | carro -
//   Cádiz  -> Dénia   tren 0:30  50 km | carro 0:40  60 km
//   Dénia  -> Ávila   tren 1:40 150 km | carro 1:40 150 km
//   Ferrol -> Ávila   tren 0:10  10 km | carro 0:10  10 km
//   Gijón: sin aristas
//
// De Ávila a Dénia en carro la mas corta (Ávila-Bilbao-Dénia, 290 km, 3:30)
// no es la mas rapida (Ávila-Cádiz-Dénia, 3:10, 310 km).
static Grafo grafoDePrueba() {
    Grafo g;
    int avila = g.agregarCiudad("Ávila");
    int bilbao = g.agregarCiudad("Bilbao");
    int cadiz = g.agregarCiudad("Cádiz");
    int denia = g.agregarCiudad("Dénia");
    int elche = g.agregarCiudad("Elche");
    int ferrol = g.agregarCiudad("Ferrol");
    g.agregarCiudad("Gijón");

    g.agregarArista(avila, bilbao, tramo(true, 60, 100), tramo(true, 90, 90));
    g.agregarArista(avila, cadiz, tramo(true, 200, 300), tramo(true, 150, 250));
    // Elche se mete antes que Dénia para probar que los vecinos se ordenan
    g.agregarArista(bilbao, elche, tramo(true, 60, 100), NO_HAY);
    g.agregarArista(bilbao, denia, NO_HAY, tramo(true, 120, 200));
    g.agregarArista(elche, denia, tramo(true, 30, 50), NO_HAY);
    g.agregarArista(cadiz, denia, tramo(true, 30, 50), tramo(true, 40, 60));
    g.agregarArista(denia, avila, tramo(true, 100, 150), tramo(true, 100, 150));
    g.agregarArista(ferrol, avila, tramo(true, 10, 10), tramo(true, 10, 10));
    return g;
}

// Pasa una lista de indices a nombres, para comparar facil
static vector<string> nombres(const Grafo& g, const vector<int>& indices) {
    vector<string> resultado;
    for (int v : indices) {
        resultado.push_back(g.nombre(v));
    }
    return resultado;
}

static void pruebasGrafo() {
    cout << endl << "Grafo" << endl;
    Grafo g = grafoDePrueba();
    int avila = g.buscarCiudad("Ávila");
    int bilbao = g.buscarCiudad("Bilbao");
    int denia = g.buscarCiudad("Dénia");

    revisar(g.numCiudades() == 7 && g.getNumAristas() == 8, "7 ciudades y 8 aristas");
    revisar(g.buscarCiudad("avila") == avila && g.buscarCiudad("ÁVILA") == avila &&
            g.buscarCiudad("AVILA") == avila, "Ávila se encuentra con o sin acento y mayusculas");
    revisar(g.buscarCiudad("Zaragoza") == -1, "ciudad que no existe: -1");
    revisar(g.agregarCiudad("CADIZ") == g.buscarCiudad("Cádiz") && g.numCiudades() == 7 &&
            g.nombre(g.buscarCiudad("cadiz")) == "Cádiz",
            "agregar CADIZ otra vez no crea otra ciudad y se queda el nombre original");
    revisar(g.getTabla().getN() == 7, "la tabla hash tiene las 7 ciudades");

    revisar(!g.agregarArista(avila, bilbao, tramo(true, 1, 1), tramo(true, 1, 1)) &&
            g.getNumAristas() == 8 && g.buscarArista(avila, bilbao)->tren.km == 100,
            "arista repetida: se rechaza y se queda la primera");
    revisar(g.buscarArista(avila, denia) == nullptr && g.buscarArista(denia, avila) != nullptr,
            "dirigido: Dénia -> Ávila existe pero Ávila -> Dénia no");
    const Arista* bilbaoDenia = g.buscarArista(bilbao, denia);
    revisar(bilbaoDenia != nullptr && !bilbaoDenia->tren.existe && bilbaoDenia->carro.existe,
            "Bilbao -> Dénia: sin tren, con carro");
    revisar(nombres(g, {g.vecinos(bilbao)[0].destino, g.vecinos(bilbao)[1].destino}) ==
            vector<string>({"Dénia", "Elche"}), "vecinos de Bilbao en orden alfabetico");

    ResultadoBFS bfs = g.bfs(avila);
    revisar(nombres(g, bfs.orden) == vector<string>({"Ávila", "Bilbao", "Cádiz", "Dénia", "Elche"}),
            "BFS desde Ávila: Ávila, Bilbao, Cádiz, Dénia, Elche");
    revisar(bfs.nivel[avila] == 0 && bfs.nivel[bilbao] == 1 && bfs.nivel[g.buscarCiudad("Cádiz")] == 1 &&
            bfs.nivel[denia] == 2 && bfs.nivel[g.buscarCiudad("Elche")] == 2,
            "BFS: niveles 0, 1, 1, 2, 2");
    revisar(bfs.nivel[g.buscarCiudad("Ferrol")] == -1 && bfs.nivel[g.buscarCiudad("Gijón")] == -1,
            "BFS: Ferrol y Gijón no se alcanzan");

    revisar(nombres(g, g.dfs(avila)) == vector<string>({"Ávila", "Bilbao", "Dénia", "Elche", "Cádiz"}),
            "DFS desde Ávila: Ávila, Bilbao, Dénia, Elche, Cádiz");
    revisar(nombres(g, g.dfs(g.buscarCiudad("Ferrol"))) ==
            vector<string>({"Ferrol", "Ávila", "Bilbao", "Dénia", "Elche", "Cádiz"}),
            "DFS desde Ferrol llega a todas menos Gijón");
    revisar(g.bfs(g.buscarCiudad("Gijón")).orden.size() == 1, "BFS desde Gijón: solo Gijón");

    bool lanzo = false;
    try {
        g.bfs(99);
    } catch (out_of_range&) {
        lanzo = true;
    }
    revisar(lanzo, "BFS desde una ciudad que no existe lanza out_of_range");
}

static void pruebasDijkstra() {
    cout << endl << "Dijkstra" << endl;
    Grafo g = grafoDePrueba();
    int avila = g.buscarCiudad("Ávila");
    int bilbao = g.buscarCiudad("Bilbao");
    int denia = g.buscarCiudad("Dénia");
    int elche = g.buscarCiudad("Elche");

    MinHeap<int> heap;
    for (int x : {5, 3, 8, 1}) {
        heap.push(x);
    }
    revisar(heap.top() == 1, "MinHeap de la Evidencia 3: top es el menor");

    // Tren por km: Ávila-Bilbao-Elche-Dénia = 100 + 100 + 50 = 250 km
    ResultadoDijkstra trenKm = dijkstra(g, avila, Medio::Tren, Metrica::Km);
    vector<int> ruta = reconstruirRuta(trenKm, avila, denia);
    TotalesRuta totales = calcularTotales(g, ruta, Medio::Tren);
    revisar(nombres(g, ruta) == vector<string>({"Ávila", "Bilbao", "Elche", "Dénia"}),
            "tren por km Ávila -> Dénia: Ávila, Bilbao, Elche, Dénia");
    revisar(trenKm.distancia[denia] == 250 && totales.km == 250 && totales.minutos == 150 &&
            totales.tramos == 3, "tren: 250 km, 2:30, 3 tramos");
    revisar(trenKm.pushes == 5 && trenKm.pops == 5 && trenKm.popsDescartados == 0 &&
            trenKm.relajaciones == 6, "tren por km: 5 push, 5 pop, 0 descartados, 6 relajaciones");

    // Carro por km: Ávila-Bilbao-Dénia = 90 + 200 = 290 km (3:30)
    ResultadoDijkstra carroKm = dijkstra(g, avila, Medio::Carro, Metrica::Km);
    ruta = reconstruirRuta(carroKm, avila, denia);
    totales = calcularTotales(g, ruta, Medio::Carro);
    revisar(nombres(g, ruta) == vector<string>({"Ávila", "Bilbao", "Dénia"}) &&
            totales.km == 290 && totales.minutos == 210,
            "carro mas corto Ávila -> Dénia: por Bilbao, 290 km, 3:30");
    revisar(carroKm.pushes == 4 && carroKm.pops == 4 && carroKm.popsDescartados == 0 &&
            carroKm.relajaciones == 5, "carro por km: 4 push, 4 pop, 0 descartados, 5 relajaciones");

    // Carro por minutos: Ávila-Cádiz-Dénia = 150 + 40 = 190 min (310 km).
    // Dénia entra al heap con 210 (por Bilbao) y luego con 190 (por Cádiz):
    // el 210 se saca al final y se descarta.
    ResultadoDijkstra carroMin = dijkstra(g, avila, Medio::Carro, Metrica::Minutos);
    ruta = reconstruirRuta(carroMin, avila, denia);
    totales = calcularTotales(g, ruta, Medio::Carro);
    revisar(nombres(g, ruta) == vector<string>({"Ávila", "Cádiz", "Dénia"}) &&
            totales.minutos == 190 && totales.km == 310,
            "carro mas rapido Ávila -> Dénia: por Cádiz, 3:10, 310 km (distinta a la mas corta)");
    revisar(carroMin.pushes == 5 && carroMin.pops == 5 && carroMin.popsDescartados == 1 &&
            carroMin.relajaciones == 5, "carro por minutos: 5 push, 5 pop, 1 descartado, 5 relajaciones");

    revisar(reconstruirRuta(carroKm, avila, elche).empty() && carroKm.distancia[elche] == INFINITO,
            "a Elche no se llega en carro");
    revisar(trenKm.distancia[elche] == 200, "a Elche si se llega en tren (200 km)");
    revisar(reconstruirRuta(trenKm, avila, g.buscarCiudad("Ferrol")).empty() &&
            reconstruirRuta(carroKm, avila, g.buscarCiudad("Ferrol")).empty(),
            "a Ferrol no se llega por ningun medio");

    // Dirigido: ida y vuelta no cuestan lo mismo
    int ida = dijkstra(g, bilbao, Medio::Tren, Metrica::Km).distancia[denia];
    int vuelta = dijkstra(g, denia, Medio::Tren, Metrica::Km).distancia[bilbao];
    revisar(ida == 150 && vuelta == 250, "tren Bilbao -> Dénia 150 km, Dénia -> Bilbao 250 km");

    ruta = reconstruirRuta(trenKm, avila, avila);
    revisar(ruta.size() == 1 && calcularTotales(g, ruta, Medio::Tren).tramos == 0,
            "de Ávila a Ávila: ruta de una ciudad y 0 tramos");

    bool lanzo = false;
    try {
        dijkstra(g, -1, Medio::Tren, Metrica::Km);
    } catch (out_of_range&) {
        lanzo = true;
    }
    revisar(lanzo, "Dijkstra desde una ciudad que no existe lanza out_of_range");

    Grafo negativo;
    int a = negativo.agregarCiudad("A");
    int b = negativo.agregarCiudad("B");
    negativo.agregarArista(a, b, tramo(true, -5, 10), NO_HAY);
    lanzo = false;
    try {
        dijkstra(negativo, a, Medio::Tren, Metrica::Minutos);
    } catch (invalid_argument&) {
        lanzo = true;
    }
    revisar(lanzo, "Dijkstra con un peso negativo lanza invalid_argument");
}

const string ARCHIVO = "data/EuropeCities2026.csv";

static void pruebasLector() {
    cout << endl << "Lector del CSV" << endl;
    int minutos = -1;
    revisar(leerTiempo("5:36", minutos) && minutos == 336, "5:36 son 336 minutos");
    revisar(leerTiempo("25:30", minutos) && minutos == 1530, "las horas pueden pasar de 24");
    revisar(!leerTiempo("1:75", minutos) && !leerTiempo("1:5", minutos) && !leerTiempo(":30", minutos) &&
            !leerTiempo("10", minutos) && !leerTiempo("a:bc", minutos) && !leerTiempo("", minutos),
            "tiempos invalidos: 1:75, 1:5, :30, 10, a:bc y vacio");
    int km = -1;
    revisar(leerDistancia("576", km) && km == 576, "576 km");
    revisar(!leerDistancia("-170", km) && !leerDistancia("0", km) && !leerDistancia("12.5", km) &&
            !leerDistancia("", km), "distancias invalidas: -170, 0, 12.5 y vacio");
    revisar(separarCampos("Akureyri,Höfn,,,,").size() == 6 && separarCampos("Graz,Vienna,2:35,210").size() == 4,
            "separar campos cuenta tambien los vacios");
    revisar(separarCampos(" Santiago de Compostela , Madrid")[0] == "Santiago de Compostela",
            "los campos quedan sin espacios en las orillas");
    revisar(formatoTiempo(125) == "2:05" && formatoTiempo(1530) == "25:30" && formatoTiempo(0) == "0:00",
            "formato h:mm");

    Grafo grafo;
    ResultadoCarga carga = cargarArchivo(ARCHIVO, grafo);
    if (!carga.abrioArchivo) {
        revisar(false, "abrir " + ARCHIVO + " (corre las pruebas desde la carpeta Evidence4)");
        return;
    }
    vector<int> lineas;
    for (const Descartado& malo : carga.descartados) {
        lineas.push_back(malo.linea);
    }
    revisar(carga.renglonesLeidos == 237 && carga.rutas.size() == 230 && carga.descartados.size() == 7,
            "archivo real: 237 renglones, 230 validos, 7 descartados");
    revisar(lineas == vector<int>({44, 55, 68, 103, 118, 191, 236}),
            "descarta las lineas 44, 55, 68, 103, 118, 191 y 236");
    revisar(grafo.numCiudades() == 85 && grafo.getNumAristas() == 230, "85 ciudades y 230 conexiones");
    revisar(grafo.buscarCiudad("Geneva") == -1 && grafo.buscarCiudad("Graz") == -1 &&
            grafo.buscarCiudad("Vigo") == -1,
            "Geneva, Graz y Vigo solo salen en renglones malos: no existen");
    revisar(grafo.buscarCiudad("malaga") != -1 && grafo.buscarCiudad("OSTERSUND") != -1,
            "malaga y OSTERSUND se encuentran");

    // Variantes con acento y mayusculas: el lector compara nombres normalizados
    const string prueba = "build/prueba_lector.csv";
    ofstream archivo(prueba);
    archivo << "City A,City B,Time by train,Distance by train,Time by car,Distance by car\n"
            << "Málaga,Madrid,2:40,504,5:15,450\n"
            << "MALAGA,madrid,9:00,999,9:00,999\n"
            << "MADRID,Madrid,1:00,10,1:00,10\n"
            << "Madrid,Málaga,2:40,504,,\n"
            << "Madrid,Sevilla,2:35,474,2:55\n";
    archivo.close();
    Grafo chico;
    ResultadoCarga variantes = cargarArchivo(prueba, chico);
    revisar(variantes.rutas.size() == 2 && variantes.descartados.size() == 3,
            "archivo con variantes: 2 validos y 3 descartados");
    revisar(variantes.descartados.size() == 3 && variantes.descartados[0].linea == 3 &&
            variantes.descartados[1].linea == 4 && variantes.descartados[2].linea == 6,
            "MALAGA,madrid es repetida, MADRID,Madrid es la misma ciudad, el de 5 campos se descarta");
    revisar(chico.numCiudades() == 2 && chico.nombre(chico.buscarCiudad("malaga")) == "Málaga",
            "solo 2 ciudades y se queda el nombre de la primera vez");
    const Arista* madridMalaga = chico.buscarArista(chico.buscarCiudad("madrid"), chico.buscarCiudad("malaga"));
    revisar(madridMalaga != nullptr && madridMalaga->tren.existe && !madridMalaga->carro.existe,
            "Madrid -> Málaga sin carro (los dos campos vacios) sigue siendo valida");
}

// Experimento B.3: la misma tabla con la misma regla de rehash, una vez con
// la polinomial base 31 y otra con el codigo del primer caracter mod m.
static void experimentoB3() {
    cout << endl << "===== Experimento B.3: que tan importante es la funcion hash =====" << endl;
    Grafo grafo;
    if (!cargarArchivo(ARCHIVO, grafo).abrioArchivo) {
        cout << "No se pudo abrir " << ARCHIVO << endl;
        return;
    }

    // Las mismas claves, en el mismo orden en que se crearon las ciudades
    TablaHash polinomial(hashPolinomial);
    TablaHash primeraLetra(hashPrimeraLetra);
    for (int v = 0; v < grafo.numCiudades(); v++) {
        polinomial.insert(grafo.clave(v), v);
        primeraLetra.insert(grafo.clave(v), v);
    }

    cout << grafo.numCiudades() << " ciudades, m inicial = 11, rehash al primer primo >= 2m cuando alfa > 0.75" << endl;
    cout << left << setw(32) << "Funcion" << right << setw(9) << "m final" << setw(7) << "alfa"
         << setw(9) << "vacias" << setw(17) << "lista mas larga" << setw(11) << "rehashes"
         << setw(22) << "promedio exitosa" << endl;
    TablaHash* tablas[2] = {&polinomial, &primeraLetra};
    string nombres[2] = {"Polinomial base 31", "Codigo del primer caracter"};
    for (int i = 0; i < 2; i++) {
        cout << left << setw(32) << nombres[i] << right << setw(9) << tablas[i]->getM()
             << setw(7) << fixed << setprecision(2) << tablas[i]->getAlfa()
             << setw(9) << tablas[i]->casillasVacias() << setw(17) << tablas[i]->listaMasLarga()
             << setw(11) << tablas[i]->getRehashes()
             << setw(15) << setprecision(2) << tablas[i]->promedioBusquedaExitosa() << " comp." << endl;
    }

    // Por que: con la primera letra solo hay tantas casillas usadas como letras iniciales
    int porLetra[256] = {0};
    for (int v = 0; v < grafo.numCiudades(); v++) {
        porLetra[(unsigned char)grafo.clave(v)[0]]++;
    }
    int letras = 0;
    int masComun = 0;
    for (int c = 0; c < 256; c++) {
        if (porLetra[c] > 0) {
            letras++;
        }
        if (porLetra[c] > porLetra[masComun]) {
            masComun = c;
        }
    }
    cout << "Con la primera letra solo se usan " << letras << " casillas (una por letra inicial);"
         << " la lista mas larga es la de la '" << (char)masComun << "' con "
         << porLetra[masComun] << " ciudades:" << endl << " ";
    for (int v = 0; v < grafo.numCiudades(); v++) {
        if ((unsigned char)grafo.clave(v)[0] == masComun) {
            cout << " " << grafo.nombre(v);
        }
    }
    cout << endl;
}

int main() {
    pruebasNormalizar();
    pruebasTablaHash();
    pruebasGrafo();
    pruebasDijkstra();
    pruebasLector();
    cout << endl << pasadas << " pasadas, " << fallidas << " fallidas" << endl;
    experimentoB3();
    return fallidas == 0 ? 0 : 1;
}
