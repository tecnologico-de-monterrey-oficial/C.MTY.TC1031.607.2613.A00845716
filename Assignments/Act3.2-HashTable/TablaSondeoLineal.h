// Diego Contreras
// A00845716

#ifndef TABLA_SONDEO_LINEAL_H
#define TABLA_SONDEO_LINEAL_H

#include <iomanip>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Hash.h"

using namespace std;

// Los tres estados que puede tener una casilla
enum Estado { VACIA, OCUPADA, BORRADA };

// Una casilla guarda una matricula y su estado.
// BORRADA es la "lapida": alguien estuvo ahi y se dio de baja.
struct Casilla {
    string matricula;
    Estado estado;

    Casilla() {
        matricula = "";
        estado = VACIA;
    }
};

// Tabla hash con sondeo lineal (direccionamiento abierto, linear probing).
// Todo se guarda en el mismo arreglo. Si la casilla h esta ocupada se
// prueba h+1, h+2, ... (mod m) hasta encontrar lugar.
class TablaSondeoLineal {
private:
    vector<Casilla> tabla;
    int n;                   // cuantas matriculas hay guardadas
    FuncionHash funcionHash; // dice en que casilla empieza cada matricula
    bool sinLapidas;         // modo de prueba: eliminar deja la casilla VACIA

public:
    // Crea la tabla con m casillas, todas VACIAS
    TablaSondeoLineal(int m, FuncionHash funcionHash = hashNumero) {
        if (m <= 0) {
            throw invalid_argument("m tiene que ser mayor que 0");
        }
        tabla = vector<Casilla>(m);
        n = 0;
        this->funcionHash = funcionHash;
        sinLapidas = false;
    }

    int getM() const { return (int) tabla.size(); }
    int getN() const { return n; }

    // Prende o apaga el modo de prueba "sin lapidas"
    void setSinLapidas(bool valor) { sinLapidas = valor; }
    bool getSinLapidas() const { return sinLapidas; }

    // La casilla donde empieza a buscarse la matricula: h(k)
    int casillaDe(const string& matricula) const {
        return funcionHash(matricula, getM());
    }

    // Busca la matricula empezando en h y avanzando de una en una.
    // Cada casilla que se revisa es un sondeo, incluida la VACIA donde
    // termina una busqueda sin exito.
    // No se detiene en una BORRADA (la matricula puede estar mas adelante),
    // solo en una VACIA.
    // Regresa la casilla donde esta, o -1 si no esta.
    int buscar(const string& matricula, int& sondeos) const {
        sondeos = 0;
        int m = getM();
        int h = casillaDe(matricula);
        // A lo mucho se revisan las m casillas una vez
        for (int i = 0; i < m; i++) {
            int casilla = (h + i) % m;
            sondeos++;
            if (tabla[casilla].estado == VACIA) {
                return -1;
            }
            if (tabla[casilla].estado == OCUPADA && tabla[casilla].matricula == matricula) {
                return casilla;
            }
        }
        return -1;
    }

    // Alta. Puede reutilizar la primera casilla BORRADA que encuentre, pero
    // antes sigue avanzando hasta una VACIA para confirmar que la matricula
    // no este ya mas adelante.
    // Regresa true si la inserto y en casilla deja donde quedo.
    // Regresa false si se rechazo: casilla es donde ya estaba,
    // o -1 si la tabla esta llena.
    bool insertar(const string& matricula, int& casilla, int& sondeos) {
        sondeos = 0;
        int m = getM();
        int h = casillaDe(matricula);
        int primeraBorrada = -1;
        int vacia = -1;
        for (int i = 0; i < m; i++) {
            int actual = (h + i) % m;
            sondeos++;
            if (tabla[actual].estado == VACIA) {
                vacia = actual;
                break;
            }
            if (tabla[actual].estado == BORRADA) {
                // Nos acordamos de la primera, pero seguimos buscando
                if (primeraBorrada == -1) {
                    primeraBorrada = actual;
                }
            } else if (tabla[actual].matricula == matricula) {
                // Ya estaba: se rechaza
                casilla = actual;
                return false;
            }
        }

        // No estaba. Se usa la primera BORRADA si hubo; si no, la VACIA.
        if (primeraBorrada != -1) {
            casilla = primeraBorrada;
        } else if (vacia != -1) {
            casilla = vacia;
        } else {
            casilla = -1;  // no hay lugar
            return false;
        }
        tabla[casilla].matricula = matricula;
        tabla[casilla].estado = OCUPADA;
        n++;
        return true;
    }

    // Igual que la anterior, para cuando no importan la casilla ni los sondeos
    bool insertar(const string& matricula) {
        int casilla, sondeos;
        return insertar(matricula, casilla, sondeos);
    }

    // Baja: marca la casilla como BORRADA (lapida); no se vacia.
    // En el modo sin lapidas la deja VACIA.
    // Regresa la casilla donde estaba, o -1 si no la encontro.
    int eliminar(const string& matricula) {
        int sondeos;
        int casilla = buscar(matricula, sondeos);
        if (casilla == -1) {
            return -1;
        }
        tabla[casilla].matricula = "";
        if (sinLapidas) {
            tabla[casilla].estado = VACIA;
        } else {
            tabla[casilla].estado = BORRADA;
        }
        n--;
        return casilla;
    }

    // Imprime cada casilla, por ejemplo:
    // [9] A00845219 (h=4)
    // [10] BORRADA
    // [0] VACIA
    void imprimir(ostream& out) const {
        for (int i = 0; i < getM(); i++) {
            out << "[" << i << "] ";
            if (tabla[i].estado == OCUPADA) {
                out << tabla[i].matricula << " (h=" << casillaDe(tabla[i].matricula) << ")";
            } else if (tabla[i].estado == BORRADA) {
                out << "BORRADA";
            } else {
                out << "VACIA";
            }
            out << endl;
        }
    }

    // ----- Estadisticas -----

    // Cuenta las casillas que tienen cierto estado
    int contar(Estado estado) const {
        int total = 0;
        for (const Casilla& casilla : tabla) {
            if (casilla.estado == estado) {
                total++;
            }
        }
        return total;
    }

    int vacias() const { return contar(VACIA); }
    int borradas() const { return contar(BORRADA); }

    // Colisiones: matriculas que no quedaron en su casilla h porque
    // estaba ocupada y tuvieron que recorrerse
    int colisiones() const {
        int total = 0;
        for (int i = 0; i < getM(); i++) {
            if (tabla[i].estado == OCUPADA && casillaDe(tabla[i].matricula) != i) {
                total++;
            }
        }
        return total;
    }

    // Bloque mas largo de casillas seguidas OCUPADAS o BORRADAS.
    // Como el sondeo da la vuelta (despues de m-1 sigue la 0), un bloque
    // que pasa de la ultima casilla a la primera se cuenta como uno solo.
    int bloqueMasLargo() const {
        int m = getM();
        // Empezamos a contar justo despues de una casilla VACIA
        int inicio = -1;
        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == VACIA) {
                inicio = i;
                break;
            }
        }
        if (inicio == -1) {
            return m;  // no hay ninguna VACIA: todo es un solo bloque
        }
        int masLargo = 0;
        int actual = 0;
        for (int i = 1; i <= m; i++) {
            int casilla = (inicio + i) % m;
            if (tabla[casilla].estado == VACIA) {
                actual = 0;
            } else {
                actual++;
                if (actual > masLargo) {
                    masLargo = actual;
                }
            }
        }
        return masLargo;
    }

    // Suma de los sondeos que cuesta encontrar cada matricula guardada
    int sondeosExitosos() const {
        int total = 0;
        for (const Casilla& casilla : tabla) {
            if (casilla.estado == OCUPADA) {
                int sondeos;
                buscar(casilla.matricula, sondeos);
                total += sondeos;
            }
        }
        return total;
    }

    // Promedio de sondeos de una busqueda exitosa
    double promedioBusquedaExitosa() const {
        if (n == 0) {
            return 0;
        }
        return (double) sondeosExitosos() / n;
    }

    void imprimirEstadisticas(ostream& out) const {
        out << fixed << setprecision(2);
        out << "Estadisticas (sondeo lineal):" << endl;
        out << "  n = " << n << ", m = " << getM()
            << ", factor de carga = " << (double) n / getM() << endl;
        out << "  Casillas VACIAS: " << vacias() << endl;
        out << "  Casillas BORRADAS: " << borradas() << endl;
        out << "  Colisiones (matriculas fuera de su casilla h): " << colisiones() << endl;
        out << "  Bloque mas largo de casillas ocupadas/borradas: " << bloqueMasLargo() << endl;
        out << "  Promedio de sondeos (busqueda exitosa): "
            << sondeosExitosos() << "/" << n << " = "
            << promedioBusquedaExitosa() << endl;
    }

    // Crea una tabla de tamano nuevoM y vuelve a meter las matriculas,
    // recorriendo la tabla vieja de la casilla 0 a la m-1.
    // Las lapidas (BORRADAS) no se copian.
    void rehash(int nuevoM) {
        if (nuevoM < n || nuevoM <= 0) {
            throw invalid_argument("en la tabla nueva no caben las matriculas");
        }
        vector<Casilla> vieja = tabla;
        tabla = vector<Casilla>(nuevoM);
        n = 0;
        for (int i = 0; i < (int) vieja.size(); i++) {
            if (vieja[i].estado == OCUPADA) {
                insertar(vieja[i].matricula);
            }
        }
    }
};

#endif
