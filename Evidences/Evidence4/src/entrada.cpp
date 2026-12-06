// Diego Contreras
// A00845716

// Lee lo que escribe el usuario y no avanza hasta que el dato sea valido.

#include "entrada.h"
#include "lector.h"
#include "normalizar.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

// Lee una linea completa. Si la entrada se cerro (Ctrl + D) termina el programa,
// porque si no se quedaria pidiendo el dato para siempre.
static std::string leerLinea(const std::string& mensaje) {
    std::cout << mensaje;
    std::string linea;
    if (!std::getline(std::cin, linea)) {
        std::cout << "\nEntrada terminada, saliendo del programa." << std::endl;
        std::exit(0);
    }
    return limpiarEspacios(linea);
}

// Pide un numero entero entre min y max. Vuelve a preguntar hasta que sea valido.
int leerEntero(const std::string& mensaje, int min, int max) {
    while (true) {
        std::string texto = leerLinea(mensaje);

        // Solo digitos. Asi se rechazan "", "abc", "2abc", "1.5" y "-3".
        bool soloDigitos = !texto.empty();
        for (char c : texto) {
            if (!isdigit((unsigned char)c)) {
                soloDigitos = false;
                break;
            }
        }
        // Un numero de mas de 9 digitos no cabe en un int y haria que stoi truene.
        if (!soloDigitos || texto.size() > 9) {
            std::cout << "Entrada invalida. Escribe un numero entre " << min
                      << " y " << max << "." << std::endl;
            continue;
        }

        int valor = std::stoi(texto);
        if (valor < min || valor > max) {
            std::cout << "Entrada invalida. Escribe un numero entre " << min
                      << " y " << max << "." << std::endl;
            continue;
        }
        return valor;
    }
}

// Pide un texto y no lo acepta vacio. Regresa el texto sin espacios en las orillas.
std::string leerTextoNoVacio(const std::string& mensaje) {
    while (true) {
        std::string texto = leerLinea(mensaje);
        if (texto.empty()) {
            std::cout << "El texto no puede ir vacio, intenta de nuevo." << std::endl;
            continue;
        }
        return texto;
    }
}

bool leerSiNo(const std::string& mensaje) {
    return leerEleccion(mensaje, {"si", "no"}) == 0;
}

int leerEleccion(const std::string& mensaje, const std::vector<std::string>& opciones) {
    while (true) {
        std::string texto = normalizar(leerLinea(mensaje));
        for (int i = 0; i < (int)opciones.size(); i++) {
            // Se acepta la palabra completa o solo su primera letra ("s", "t"...)
            if (texto == opciones[i] || (texto.size() == 1 && texto[0] == opciones[i][0])) {
                return i;
            }
        }
        std::cout << "Respuesta invalida. Escribe una de estas:";
        for (const std::string& opcion : opciones) {
            std::cout << " " << opcion;
        }
        std::cout << "." << std::endl;
    }
}
