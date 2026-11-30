// Diego Contreras
// A00845716

// Lee la bitacora en JSON. No usa bibliotecas de JSON: aprovecha que el
// archivo trae un objeto por linea, asi que cada linea se revisa sola y
// una linea mala no echa a perder las demas.

#pragma once
#include "registro.h"
#include <string>
#include <vector>

// Un registro que no se pudo usar: donde estaba y por que.
struct Invalido {
    int posicion = 0;  // numero de objeto dentro del arreglo (el primero es 1)
    int linea = 0;     // linea del archivo donde esta
    std::string motivo;
};

// Revisa un objeto (una linea sin la coma del final) y si todo esta bien
// llena reg. Si no, deja en motivo la razon y regresa false.
bool parsearObjeto(const std::string& linea, Registro& reg, std::string& motivo);

// Lee todo el archivo. Los registros buenos van a validos y los malos a
// invalidos. En leidos deja cuantos objetos habia. Regresa false si el
// archivo no se pudo abrir.
bool leerBitacora(const std::string& ruta, std::vector<Registro>& validos,
                  std::vector<Invalido>& invalidos, int& leidos);
