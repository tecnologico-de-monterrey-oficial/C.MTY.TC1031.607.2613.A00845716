// Diego Contreras
// A00845716

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Hash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

using namespace std;

// Revisa que el texto tenga el formato A00000000: una A y 8 digitos
bool esMatricula(const string& texto) {
    if (texto.size() != 9 || texto[0] != 'A') {
        return false;
    }
    for (int i = 1; i < 9; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    return true;
}

// Lee las matriculas del csv en el orden del archivo (una por linea, sin encabezado).
// Las lineas vacias se saltan y las que no tienen el formato se avisan y se saltan.
vector<string> leerMatriculas(const string& nombreArchivo) {
    vector<string> matriculas;
    ifstream archivo(nombreArchivo);
    if (!archivo) {
        return matriculas;  // main avisa que no se pudo leer
    }
    string linea;
    while (getline(archivo, linea)) {
        // Quitamos espacios, tabs y el \r que dejan los archivos de Windows
        size_t inicio = linea.find_first_not_of(" \t\r");
        if (inicio == string::npos) {
            continue;
        }
        size_t fin = linea.find_last_not_of(" \t\r");
        linea = linea.substr(inicio, fin - inicio + 1);
        if (esMatricula(linea)) {
            matriculas.push_back(linea);
        } else {
            cout << "Se ignora la linea \"" << linea << "\": no es una matricula A00000000" << endl;
        }
    }
    return matriculas;
}

// Escribe el mismo texto en la pantalla y en su archivo .out
void mostrar(const ostringstream& texto, ofstream& archivo) {
    cout << texto.str();
    archivo << texto.str();
}

// Titulo de cada paso, dice tambien de que tabla es
void titulo(ostringstream& out, const string& paso, const string& tabla) {
    out << endl << "========== " << paso << " | " << tabla << " ==========" << endl;
}

int main(int argc, char* argv[]) {
    // Se puede pasar otro csv como argumento; si no, se usa Students.csv
    string nombreCsv = "Students.csv";
    if (argc > 1) {
        nombreCsv = argv[1];
    }

    vector<string> matriculas = leerMatriculas(nombreCsv);
    if (matriculas.empty()) {
        cout << "No se pudo leer ninguna matricula de " << nombreCsv << endl;
        return 1;
    }

    ofstream archivoEnc("encadenamiento.out");
    ofstream archivoSon("sondeo.out");
    if (!archivoEnc || !archivoSon) {
        cout << "No se pudieron crear los archivos .out" << endl;
        return 1;
    }

    TablaEncadenamiento encadenamiento(31);
    TablaSondeoLineal sondeo(31);

    // Copia de la tabla de sondeo en modo "sin lapidas" para el paso 3.
    // Se llena al final del paso 1.
    TablaSondeoLineal sinLapidas(31);

    // Promedios del paso 1, para compararlos en el paso 5
    int nPaso1Enc, nPaso1Son;
    double promedioPaso1Enc, promedioPaso1Son;

    // ===== Paso 1: cargar el csv con m = 31 =====
    {
        ostringstream enc, son;
        string paso = "Paso 1: cargar " + nombreCsv + " con m = 31";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        for (const string& matricula : matriculas) {
            if (!encadenamiento.insertar(matricula)) {
                enc << "Se rechazo " << matricula << ": viene repetida en el csv" << endl;
            }
            if (!sondeo.insertar(matricula)) {
                son << "Se rechazo " << matricula << ": viene repetida en el csv o no hay lugar" << endl;
            }
        }
        enc << "Se leyeron " << matriculas.size() << " matriculas en el orden del archivo." << endl;
        son << "Se leyeron " << matriculas.size() << " matriculas en el orden del archivo." << endl;

        encadenamiento.imprimir(enc);
        encadenamiento.imprimirEstadisticas(enc);
        sondeo.imprimir(son);
        sondeo.imprimirEstadisticas(son);

        nPaso1Enc = encadenamiento.getN();
        nPaso1Son = sondeo.getN();
        promedioPaso1Enc = encadenamiento.promedioBusquedaExitosa();
        promedioPaso1Son = sondeo.promedioBusquedaExitosa();

        // La copia sin lapidas empieza igual que la tabla de sondeo
        sinLapidas = sondeo;
        sinLapidas.setSinLapidas(true);

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Paso 2: bajas =====
    {
        ostringstream enc, son;
        string paso = "Paso 2: bajas";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        vector<string> bajas = {"A01287161", "A01287044", "A00844802"};
        ostringstream copia;  // lo que pasa en la copia sin lapidas
        for (const string& matricula : bajas) {
            int casillaEnc = encadenamiento.casillaDe(matricula);
            if (encadenamiento.eliminar(matricula)) {
                enc << "Baja de " << matricula << ": se quito de la lista de la casilla "
                    << casillaEnc << endl;
            } else {
                enc << "Baja de " << matricula << ": no estaba en la tabla" << endl;
            }

            int casillaSon = sondeo.eliminar(matricula);
            if (casillaSon != -1) {
                son << "Baja de " << matricula << ": la casilla " << casillaSon
                    << " queda BORRADA" << endl;
            } else {
                son << "Baja de " << matricula << ": no estaba en la tabla" << endl;
            }

            int casillaCopia = sinLapidas.eliminar(matricula);
            if (casillaCopia != -1) {
                copia << "  Baja de " << matricula << ": la casilla " << casillaCopia
                      << " queda VACIA" << endl;
            } else {
                copia << "  Baja de " << matricula << ": no se encontro" << endl;
            }
        }

        enc << "Tabla despues de las bajas:" << endl;
        encadenamiento.imprimir(enc);
        son << "Tabla despues de las bajas:" << endl;
        sondeo.imprimir(son);
        son << "Las mismas bajas en la copia sin lapidas (se usa en el paso 3):" << endl;
        son << copia.str();

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Paso 3: busquedas, con y sin lapidas =====
    {
        ostringstream enc, son;
        string paso = "Paso 3: busquedas";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        vector<string> busquedas = {"A01724225", "A00846007", "A00844457",
                                    "A00845422", "A00843645", "A01287161"};

        for (const string& matricula : busquedas) {
            int comparaciones;
            if (encadenamiento.buscar(matricula, comparaciones)) {
                enc << "Buscar " << matricula << ": encontrada en la casilla "
                    << encadenamiento.casillaDe(matricula);
            } else {
                enc << "Buscar " << matricula << ": no esta";
            }
            enc << " (" << comparaciones << " comparaciones)" << endl;
        }

        son << "Con lapidas (normal):" << endl;
        for (const string& matricula : busquedas) {
            int sondeos;
            int casilla = sondeo.buscar(matricula, sondeos);
            if (casilla != -1) {
                son << "  Buscar " << matricula << ": encontrada en la casilla " << casilla
                    << " (h=" << sondeo.casillaDe(matricula) << ")";
            } else {
                son << "  Buscar " << matricula << ": no esta";
            }
            son << " (" << sondeos << " sondeos)" << endl;
        }

        son << endl << "Modo sin lapidas: misma carga y mismas bajas, pero eliminar dejo las casillas VACIAS." << endl;
        sinLapidas.imprimir(son);
        int inscritas = 0;
        int fallas = 0;
        for (const string& matricula : busquedas) {
            int sondeos;
            int casilla = sinLapidas.buscar(matricula, sondeos);
            // Para saber si de verdad esta inscrita usamos la tabla normal
            int sondeosNormal;
            bool inscrita = sondeo.buscar(matricula, sondeosNormal) != -1;
            if (inscrita) {
                inscritas++;
            }
            if (casilla != -1) {
                son << "  Buscar " << matricula << ": encontrada en la casilla " << casilla
                    << " (h=" << sinLapidas.casillaDe(matricula) << ")";
            } else {
                son << "  Buscar " << matricula << ": no esta";
            }
            son << " (" << sondeos << " sondeos)";
            if (casilla == -1 && inscrita) {
                son << "  <- FALLA: si esta inscrita";
                fallas++;
            }
            son << endl;
        }
        son << "Sin lapidas fallaron " << fallas << " de " << inscritas
            << " busquedas de matriculas que si estan inscritas." << endl;

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Paso 4: altas =====
    {
        ostringstream enc, son;
        string paso = "Paso 4: altas";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        vector<string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};
        for (const string& matricula : altas) {
            int comparaciones;
            int casillaEnc = encadenamiento.casillaDe(matricula);
            if (encadenamiento.insertar(matricula, comparaciones)) {
                enc << "Alta de " << matricula << ": insertada en la casilla " << casillaEnc;
            } else {
                enc << "Alta de " << matricula << ": rechazada, ya estaba en la casilla " << casillaEnc;
            }
            enc << " (" << comparaciones << " comparaciones)" << endl;

            int casilla, sondeos;
            int borradasAntes = sondeo.borradas();
            if (sondeo.insertar(matricula, casilla, sondeos)) {
                son << "Alta de " << matricula << ": insertada en la casilla " << casilla
                    << " (h=" << sondeo.casillaDe(matricula) << ")";
                if (sondeo.borradas() < borradasAntes) {
                    son << ", reutilizo una casilla BORRADA";
                }
            } else if (casilla != -1) {
                son << "Alta de " << matricula << ": rechazada, ya estaba en la casilla " << casilla
                    << " (h=" << sondeo.casillaDe(matricula) << ")";
            } else {
                son << "Alta de " << matricula << ": no se pudo, la tabla esta llena";
            }
            son << " (" << sondeos << " sondeos)" << endl;
        }

        enc << "Tabla despues de las altas:" << endl;
        encadenamiento.imprimir(enc);
        son << "Tabla despues de las altas:" << endl;
        sondeo.imprimir(son);

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Paso 5: estadisticas y comparacion con el paso 1 =====
    {
        ostringstream enc, son;
        string paso = "Paso 5: estadisticas";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        encadenamiento.imprimirEstadisticas(enc);
        enc << "Comparacion con el paso 1:" << endl;
        enc << "  Paso 1: n = " << nPaso1Enc << ", promedio = " << promedioPaso1Enc << endl;
        enc << "  Ahora:  n = " << encadenamiento.getN() << ", promedio = "
            << encadenamiento.promedioBusquedaExitosa() << endl;

        sondeo.imprimirEstadisticas(son);
        son << "Comparacion con el paso 1:" << endl;
        son << "  Paso 1: n = " << nPaso1Son << ", promedio = " << promedioPaso1Son << endl;
        son << "  Ahora:  n = " << sondeo.getN() << ", promedio = "
            << sondeo.promedioBusquedaExitosa() << endl;

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Paso 6: rehash a m = 67 =====
    {
        ostringstream enc, son;
        string paso = "Paso 6: rehash a m = 67";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        encadenamiento.rehash(67);
        encadenamiento.imprimir(enc);
        encadenamiento.imprimirEstadisticas(enc);

        sondeo.rehash(67);
        sondeo.imprimir(son);
        sondeo.imprimirEstadisticas(son);

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    // ===== Comparacion de funciones hash (sin bajas, solo cargar el csv) =====
    {
        ostringstream enc, son;
        string paso = "Comparacion de funciones hash (sin bajas)";
        titulo(enc, paso, "Encadenamiento");
        titulo(son, paso, "Sondeo lineal");

        vector<string> nombres = {"h(k) = numero mod m",
                                  "Polinomial base 31 (con la A)",
                                  "La mia: pares en base 17"};
        vector<FuncionHash> funciones = {hashNumero, hashPolinomial31, hashPares17};
        vector<int> tamanos = {31, 67};

        enc << fixed << setprecision(2);
        son << fixed << setprecision(2);
        enc << left << setw(32) << "Funcion" << setw(5) << "m" << setw(8) << "Vacias"
            << setw(12) << "Colisiones" << setw(17) << "Lista mas larga" << "Promedio" << endl;
        son << left << setw(32) << "Funcion" << setw(5) << "m" << setw(8) << "Vacias"
            << setw(12) << "Colisiones" << setw(18) << "Bloque mas largo" << "Promedio" << endl;

        for (int f = 0; f < (int) funciones.size(); f++) {
            for (int m : tamanos) {
                TablaEncadenamiento te(m, funciones[f]);
                TablaSondeoLineal ts(m, funciones[f]);
                for (const string& matricula : matriculas) {
                    te.insertar(matricula);
                    ts.insertar(matricula);
                }
                enc << setw(32) << nombres[f] << setw(5) << m << setw(8) << te.vacias()
                    << setw(12) << te.colisiones() << setw(17) << te.listaMasLarga()
                    << te.promedioBusquedaExitosa() << endl;
                son << setw(32) << nombres[f] << setw(5) << m << setw(8) << ts.vacias()
                    << setw(12) << ts.colisiones() << setw(18) << ts.bloqueMasLargo()
                    << ts.promedioBusquedaExitosa() << endl;
            }
        }

        mostrar(enc, archivoEnc);
        mostrar(son, archivoSon);
    }

    return 0;
}
