// Diego Contreras
// A00845716

#ifndef TABLA_ENCADENAMIENTO_H
#define TABLA_ENCADENAMIENTO_H

#include <iomanip>
#include <list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Hash.h"

using namespace std;

// Tabla hash con encadenamiento (separate chaining o hashing abierto).
// Cada casilla tiene una lista ligada. Cuando dos matriculas caen en la
// misma casilla (colision) las dos se quedan ahi, una detras de la otra.
class TablaEncadenamiento {
private:
    vector< list<string> > tabla;  // una lista por casilla
    int n;                         // cuantas matriculas hay guardadas
    FuncionHash funcionHash;       // dice en que casilla va cada matricula

public:
    // Crea la tabla con m casillas, todas con la lista vacia
    TablaEncadenamiento(int m, FuncionHash funcionHash = hashNumero) {
        if (m <= 0) {
            throw invalid_argument("m tiene que ser mayor que 0");
        }
        tabla = vector< list<string> >(m);
        n = 0;
        this->funcionHash = funcionHash;
    }

    int getM() const { return (int) tabla.size(); }
    int getN() const { return n; }

    // La casilla que le toca a la matricula: h(k)
    int casillaDe(const string& matricula) const {
        return funcionHash(matricula, getM());
    }

    // Busca la matricula en la lista de su casilla.
    // Cada matricula de la lista que se compara con la buscada es una
    // comparacion; buscar en una lista vacia cuesta 0.
    // Regresa true si la encontro.
    bool buscar(const string& matricula, int& comparaciones) const {
        comparaciones = 0;
        const list<string>& lista = tabla[casillaDe(matricula)];
        for (const string& actual : lista) {
            comparaciones++;
            if (actual == matricula) {
                return true;
            }
        }
        return false;
    }

    // Agrega la matricula al final de la lista de su casilla.
    // Si ya estaba la rechaza y regresa false.
    // comparaciones dice cuantas se hicieron para revisar si estaba repetida.
    bool insertar(const string& matricula, int& comparaciones) {
        if (buscar(matricula, comparaciones)) {
            return false;
        }
        tabla[casillaDe(matricula)].push_back(matricula);
        n++;
        return true;
    }

    // Igual que la anterior, para cuando no importan las comparaciones
    bool insertar(const string& matricula) {
        int comparaciones;
        return insertar(matricula, comparaciones);
    }

    // Baja: quita la matricula de su lista. Regresa false si no estaba.
    bool eliminar(const string& matricula) {
        list<string>& lista = tabla[casillaDe(matricula)];
        for (list<string>::iterator it = lista.begin(); it != lista.end(); it++) {
            if (*it == matricula) {
                lista.erase(it);
                n--;
                return true;
            }
        }
        return false;
    }

    // Imprime cada casilla con su lista, por ejemplo:
    // [5] A01287373 -> A01572201 -> A00845716
    // [7] -
    void imprimir(ostream& out) const {
        for (int i = 0; i < getM(); i++) {
            out << "[" << i << "] ";
            if (tabla[i].empty()) {
                out << "-";
            }
            bool primera = true;
            for (const string& matricula : tabla[i]) {
                if (!primera) {
                    out << " -> ";
                }
                out << matricula;
                primera = false;
            }
            out << endl;
        }
    }

    // ----- Estadisticas -----

    // Casillas con la lista vacia
    int vacias() const {
        int total = 0;
        for (const list<string>& lista : tabla) {
            if (lista.empty()) {
                total++;
            }
        }
        return total;
    }

    // Colisiones: matriculas que cayeron en una lista donde ya habia alguien.
    // En una lista de tamano t hay t - 1 colisiones.
    int colisiones() const {
        int total = 0;
        for (const list<string>& lista : tabla) {
            if (!lista.empty()) {
                total += (int) lista.size() - 1;
            }
        }
        return total;
    }

    int listaMasLarga() const {
        int masLarga = 0;
        for (const list<string>& lista : tabla) {
            if ((int) lista.size() > masLarga) {
                masLarga = (int) lista.size();
            }
        }
        return masLarga;
    }

    // Suma de las comparaciones que cuesta encontrar cada matricula guardada
    int comparacionesExitosas() const {
        int total = 0;
        for (const list<string>& lista : tabla) {
            for (const string& matricula : lista) {
                int comparaciones;
                buscar(matricula, comparaciones);
                total += comparaciones;
            }
        }
        return total;
    }

    // Promedio de comparaciones de una busqueda exitosa
    double promedioBusquedaExitosa() const {
        if (n == 0) {
            return 0;
        }
        return (double) comparacionesExitosas() / n;
    }

    void imprimirEstadisticas(ostream& out) const {
        out << fixed << setprecision(2);
        out << "Estadisticas (encadenamiento):" << endl;
        out << "  n = " << n << ", m = " << getM()
            << ", factor de carga = " << (double) n / getM() << endl;
        out << "  Casillas vacias (lista vacia): " << vacias() << endl;
        out << "  Colisiones: " << colisiones() << endl;
        out << "  Lista mas larga: " << listaMasLarga() << endl;
        out << "  Promedio de comparaciones (busqueda exitosa): "
            << comparacionesExitosas() << "/" << n << " = "
            << promedioBusquedaExitosa() << endl;
    }

    // Crea una tabla de tamano nuevoM y vuelve a meter las matriculas,
    // recorriendo la tabla vieja de la casilla 0 a la m-1 y cada lista
    // de principio a fin.
    void rehash(int nuevoM) {
        if (nuevoM <= 0) {
            throw invalid_argument("m tiene que ser mayor que 0");
        }
        vector< list<string> > vieja = tabla;
        tabla = vector< list<string> >(nuevoM);
        n = 0;
        for (int i = 0; i < (int) vieja.size(); i++) {
            for (const string& matricula : vieja[i]) {
                insertar(matricula);
            }
        }
    }
};

#endif
