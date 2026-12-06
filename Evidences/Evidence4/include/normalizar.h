// Diego Contreras
// A00845716

// Normaliza el nombre de una ciudad para usarlo como clave de la tabla hash:
// todo en minusculas y sin acentos. Asi "Málaga", "MALAGA" y "malaga" dan la
// misma clave ("malaga"), y "Östersund" da "ostersund".
// En pantalla y en los archivos se sigue mostrando el nombre original.

#pragma once

#include <string>

std::string normalizar(const std::string& nombre);
