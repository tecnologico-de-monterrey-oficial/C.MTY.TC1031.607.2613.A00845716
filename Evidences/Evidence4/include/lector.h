// Diego Contreras
// A00845716

// Lectura y validacion de EuropeCities2026.csv (Parte B.1).
// Cada renglon trae 6 campos: Ciudad A, Ciudad B, tiempo y km en tren,
// tiempo y km en carro. Los renglones validos se guardan en un vector<Ruta>
// y con ellos se construye el grafo. Los que tienen errores se descartan y
// se reporta su numero de linea y el motivo; no se corrigen.

#pragma once

#include "Grafo.h"

#include <string>
#include <vector>

// Un renglon valido del archivo
struct Ruta {
    int linea;            // numero de linea en el archivo (el encabezado es la 1)
    std::string origen;   // nombres tal como vienen en el archivo
    std::string destino;
    Tramo tren;
    Tramo carro;
};

// Un renglon que se descarto y por que
struct Descartado {
    int linea;
    std::string texto;   // el renglon tal como viene
    std::string motivo;
};

struct ResultadoCarga {
    bool abrioArchivo = false;
    int renglonesLeidos = 0;   // renglones de datos, sin contar el encabezado
    std::vector<Ruta> rutas;   // los validos
    std::vector<Descartado> descartados;
};

// Lee el archivo, valida cada renglon y agrega al grafo las ciudades y
// aristas de los renglones validos.
ResultadoCarga cargarArchivo(const std::string& nombreArchivo, Grafo& grafo);

// Quita espacios, tabs y saltos de linea (\r de Windows) de las orillas.
std::string limpiarEspacios(const std::string& texto);

// Parte el renglon en los campos separados por comas (ya sin espacios en
// las orillas). "a,,b," da 4 campos: "a", "", "b" y "".
std::vector<std::string> separarCampos(const std::string& linea);

// Lee un tiempo h:mm (las horas pueden pasar de 24, los minutos van de 00 a 59)
// y lo deja en minutos. Regresa false si no tiene ese formato.
bool leerTiempo(const std::string& texto, int& minutos);

// Lee una distancia en km que debe ser un entero positivo.
bool leerDistancia(const std::string& texto, int& km);

// Minutos a texto h:mm, por ejemplo 125 -> "2:05" y 1530 -> "25:30".
std::string formatoTiempo(int minutos);
