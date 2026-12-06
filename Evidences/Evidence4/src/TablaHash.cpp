// Diego Contreras
// A00845716

#include "TablaHash.h"

#include <iomanip>
#include <list>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

int hashPolinomial(const std::string& clave, int m) {
    long long h = 0;
    for (char c : clave) {
        // unsigned char para que los bytes de las letras con acento no salgan negativos
        h = (h * 31 + (unsigned char)c) % m;
    }
    return (int)h;
}

int hashPrimeraLetra(const std::string& clave, int m) {
    if (clave.empty()) {
        return 0;
    }
    return (unsigned char)clave[0] % m;
}

bool esPrimo(int numero) {
    if (numero < 2) {
        return false;
    }
    // Basta con probar divisores hasta la raiz cuadrada
    for (int divisor = 2; divisor * divisor <= numero; divisor++) {
        if (numero % divisor == 0) {
            return false;
        }
    }
    return true;
}

int primoMayorOIgual(int numero) {
    while (!esPrimo(numero)) {
        numero++;
    }
    return numero;
}

TablaHash::TablaHash(FuncionHash funcion) {
    this->funcion = funcion;
    casillas = std::vector<std::list<Entrada>>(M_INICIAL);
}

bool TablaHash::insert(const std::string& clave, int valor) {
    if (search(clave) != -1) {
        return false;  // ya estaba
    }
    casillas[funcion(clave, getM())].push_back({clave, valor});
    n++;
    if (getAlfa() > 0.75) {
        rehash(primoMayorOIgual(2 * getM()));
    }
    return true;
}

int TablaHash::search(const std::string& clave, int& comparaciones) const {
    comparaciones = 0;
    const std::list<Entrada>& lista = casillas[funcion(clave, getM())];
    for (const Entrada& entrada : lista) {
        comparaciones++;
        if (entrada.clave == clave) {
            return entrada.valor;
        }
    }
    return -1;
}

int TablaHash::search(const std::string& clave) const {
    int comparaciones;
    return search(clave, comparaciones);
}

// Crea casillas nuevas de tamano nuevoM y vuelve a meter cada clave,
// recorriendo las casillas viejas de la 0 a la m-1 y cada lista de principio a fin.
// Hay que volver a calcular la casilla de todas porque depende de m.
void TablaHash::rehash(int nuevoM) {
    std::vector<std::list<Entrada>> viejas = casillas;
    casillas = std::vector<std::list<Entrada>>(nuevoM);
    for (const std::list<Entrada>& lista : viejas) {
        for (const Entrada& entrada : lista) {
            casillas[funcion(entrada.clave, nuevoM)].push_back(entrada);
        }
    }
    rehashes++;
}

int TablaHash::getM() const {
    return (int)casillas.size();
}

int TablaHash::getN() const {
    return n;
}

double TablaHash::getAlfa() const {
    return (double)n / getM();
}

int TablaHash::casillasVacias() const {
    int vacias = 0;
    for (const std::list<Entrada>& lista : casillas) {
        if (lista.empty()) {
            vacias++;
        }
    }
    return vacias;
}

int TablaHash::listaMasLarga() const {
    int masLarga = 0;
    for (const std::list<Entrada>& lista : casillas) {
        if ((int)lista.size() > masLarga) {
            masLarga = (int)lista.size();
        }
    }
    return masLarga;
}

int TablaHash::getRehashes() const {
    return rehashes;
}

double TablaHash::promedioBusquedaExitosa() const {
    if (n == 0) {
        return 0;
    }
    long long total = 0;
    for (const std::list<Entrada>& lista : casillas) {
        for (const Entrada& entrada : lista) {
            int comparaciones;
            search(entrada.clave, comparaciones);
            total += comparaciones;
        }
    }
    return (double)total / n;
}

void TablaHash::imprimirEstadisticas(std::ostream& out) const {
    // alfa con 2 decimales, sin cambiar el formato de out para lo que siga
    std::ostringstream alfa;
    alfa << std::fixed << std::setprecision(2) << getAlfa();
    out << "Tabla hash: m = " << getM()
        << ", n = " << getN()
        << ", alfa = " << alfa.str()
        << ", casillas vacias = " << casillasVacias()
        << ", lista mas larga = " << listaMasLarga()
        << ", rehashes = " << getRehashes() << std::endl;
}
