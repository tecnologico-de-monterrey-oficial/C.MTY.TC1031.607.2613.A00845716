// Diego Contreras
// A00845716

#include "lector.h"
#include "normalizar.h"

#include <fstream>
#include <string>
#include <vector>

std::string limpiarEspacios(const std::string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) {
        return "";
    }
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

std::vector<std::string> separarCampos(const std::string& linea) {
    std::vector<std::string> campos;
    std::string actual;
    for (char c : linea) {
        if (c == ',') {
            campos.push_back(limpiarEspacios(actual));
            actual = "";
        } else {
            actual += c;
        }
    }
    campos.push_back(limpiarEspacios(actual));  // el ultimo campo (puede ir vacio)
    return campos;
}

// true si el texto no esta vacio y todos sus caracteres son digitos
static bool soloDigitos(const std::string& texto) {
    if (texto.empty()) {
        return false;
    }
    for (char c : texto) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

bool leerTiempo(const std::string& texto, int& minutos) {
    size_t dosPuntos = texto.find(':');
    if (dosPuntos == std::string::npos) {
        return false;
    }
    std::string horas = texto.substr(0, dosPuntos);
    std::string mins = texto.substr(dosPuntos + 1);
    // Horas: de 1 a 5 digitos (para que no se desborde el int).
    // Minutos: exactamente 2 digitos, de 00 a 59.
    if (!soloDigitos(horas) || horas.size() > 5 || !soloDigitos(mins) || mins.size() != 2) {
        return false;
    }
    int m = std::stoi(mins);
    if (m > 59) {
        return false;
    }
    minutos = std::stoi(horas) * 60 + m;
    return true;
}

bool leerDistancia(const std::string& texto, int& km) {
    // Solo digitos: asi se rechazan "-170", "+5", "12.5" y "abc".
    // Mas de 9 digitos no cabe en un int.
    if (!soloDigitos(texto) || texto.size() > 9) {
        return false;
    }
    int valor = std::stoi(texto);
    if (valor <= 0) {
        return false;
    }
    km = valor;
    return true;
}

std::string formatoTiempo(int minutos) {
    int horas = minutos / 60;
    int resto = minutos % 60;
    return std::to_string(horas) + ":" + (resto < 10 ? "0" : "") + std::to_string(resto);
}

// Lee los dos campos de un medio (tiempo y km).
// Si los dos vienen vacios el medio no existe y eso es valido.
// Regresa false y deja el motivo si los datos estan mal.
static bool leerMedio(const std::string& medio, const std::string& tiempo,
                      const std::string& distancia, Tramo& tramo, std::string& motivo) {
    tramo = Tramo();
    if (tiempo.empty() && distancia.empty()) {
        return true;  // no hay conexion por este medio
    }
    if (tiempo.empty() || distancia.empty()) {
        motivo = "los datos de " + medio + " estan incompletos (viene " +
                 (tiempo.empty() ? "la distancia sin el tiempo)" : "el tiempo sin la distancia)");
        return false;
    }
    if (!leerTiempo(tiempo, tramo.minutos)) {
        motivo = "el tiempo de " + medio + " \"" + tiempo +
                 "\" no tiene formato h:mm con minutos de 00 a 59";
        return false;
    }
    if (!leerDistancia(distancia, tramo.km)) {
        motivo = "la distancia de " + medio + " \"" + distancia + "\" no es un entero positivo";
        return false;
    }
    tramo.existe = true;
    return true;
}

// Revisa un renglon. Si es valido llena la ruta y regresa true;
// si no, deja el motivo y regresa false.
// Para ver si la conexion esta repetida usa el grafo, que ya tiene todas
// las conexiones validas leidas antes.
static bool validarRenglon(const std::vector<std::string>& campos, const Grafo& grafo,
                           const std::vector<Ruta>& rutas, Ruta& ruta, std::string& motivo) {
    if (campos.size() != 6) {
        motivo = "tiene " + std::to_string(campos.size()) + " campos en lugar de 6";
        return false;
    }
    ruta.origen = campos[0];
    ruta.destino = campos[1];
    if (ruta.origen.empty()) {
        motivo = "la ciudad de origen viene vacia";
        return false;
    }
    if (ruta.destino.empty()) {
        motivo = "la ciudad de destino viene vacia";
        return false;
    }
    // Se compara normalizado: "Bern" y "BERN" son la misma ciudad
    if (normalizar(ruta.origen) == normalizar(ruta.destino)) {
        motivo = "el origen y el destino son la misma ciudad (" + ruta.origen + ")";
        return false;
    }
    if (!leerMedio("tren", campos[2], campos[3], ruta.tren, motivo)) {
        return false;
    }
    if (!leerMedio("carro", campos[4], campos[5], ruta.carro, motivo)) {
        return false;
    }
    if (!ruta.tren.existe && !ruta.carro.existe) {
        motivo = "vienen vacios los datos de tren y los de carro";
        return false;
    }

    // Repetida: las dos ciudades ya existen y ya hay arista origen -> destino
    int origen = grafo.buscarCiudad(ruta.origen);
    int destino = grafo.buscarCiudad(ruta.destino);
    if (origen != -1 && destino != -1 && grafo.buscarArista(origen, destino) != nullptr) {
        // Buscar en que linea venia la primera, para decirlo en el reporte
        int lineaPrimera = 0;
        for (const Ruta& anterior : rutas) {
            if (grafo.buscarCiudad(anterior.origen) == origen &&
                grafo.buscarCiudad(anterior.destino) == destino) {
                lineaPrimera = anterior.linea;
                break;
            }
        }
        motivo = "repite la conexion " + ruta.origen + " -> " + ruta.destino +
                 " de la linea " + std::to_string(lineaPrimera) + " (se conserva la primera)";
        return false;
    }
    return true;
}

ResultadoCarga cargarArchivo(const std::string& nombreArchivo, Grafo& grafo) {
    ResultadoCarga resultado;
    std::ifstream archivo(nombreArchivo);
    if (!archivo) {
        return resultado;  // abrioArchivo se queda en false
    }
    resultado.abrioArchivo = true;

    std::string linea;
    int numeroLinea = 0;
    while (std::getline(archivo, linea)) {
        numeroLinea++;
        if (numeroLinea == 1) {
            continue;  // el encabezado
        }
        resultado.renglonesLeidos++;
        std::string texto = limpiarEspacios(linea);

        std::string motivo;
        Ruta ruta;
        bool valido;
        if (texto.empty()) {
            motivo = "renglon vacio";
            valido = false;
        } else {
            valido = validarRenglon(separarCampos(texto), grafo, resultado.rutas, ruta, motivo);
        }

        if (!valido) {
            resultado.descartados.push_back({numeroLinea, texto, motivo});
            continue;
        }

        // Valido: se guarda y se agrega al grafo. Las ciudades solo se crean
        // aqui, asi una ciudad que solo sale en renglones malos no existe.
        ruta.linea = numeroLinea;
        resultado.rutas.push_back(ruta);
        int origen = grafo.agregarCiudad(ruta.origen);
        int destino = grafo.agregarCiudad(ruta.destino);
        grafo.agregarArista(origen, destino, ruta.tren, ruta.carro);
    }
    return resultado;
}
