// Diego Contreras
// A00845716

// Funciones para leer datos del usuario sin que el programa se rompa.
// Vienen de la Evidencia 3 (leerEntero y leerTextoNoVacio) y se agregan
// leerSiNo y leerEleccion para las predicciones de la opcion 4.
// Todo se lee con getline, porque hay nombres con espacios.

#pragma once

#include <string>
#include <vector>

int leerEntero(const std::string& mensaje, int min, int max);
std::string leerTextoNoVacio(const std::string& mensaje);

// Pregunta si/no. Acepta "s", "si", "sí", "n", "no" en mayusculas o minusculas.
bool leerSiNo(const std::string& mensaje);

// Pide que escriba una de las opciones (sin importar mayusculas ni acentos)
// y regresa su posicion en el vector.
int leerEleccion(const std::string& mensaje, const std::vector<std::string>& opciones);
