// Diego Contreras
// A00845716

// Lector de la bitacora JSON, un objeto por linea:
//   {"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.14.131", "message": "SQL Injection Attempt"},
// Para cada campo se busca su nombre entre comillas, despues los dos puntos
// y despues el valor: si empieza con comillas es texto, si no es numero.

#include "lector.h"
#include <fstream>
#include <cctype>

// Busca "nombre": valor dentro de la linea. Si lo encuentra deja el valor
// en valor, marca si venia entre comillas y regresa true.
static bool buscarCampo(const std::string& linea, const std::string& nombre,
                        std::string& valor, bool& esTexto) {
    std::string buscado = "\"" + nombre + "\"";
    size_t pos = linea.find(buscado);
    if (pos == std::string::npos) {
        return false;
    }
    pos += buscado.size();

    // saltar espacios, los dos puntos y mas espacios
    while (pos < linea.size() && isspace((unsigned char)linea[pos])) pos++;
    if (pos >= linea.size() || linea[pos] != ':') return false;
    pos++;
    while (pos < linea.size() && isspace((unsigned char)linea[pos])) pos++;
    if (pos >= linea.size()) return false;

    valor = "";
    if (linea[pos] == '"') {
        // texto: todo hasta la siguiente comilla. Una \" no cierra el texto.
        esTexto = true;
        pos++;
        while (pos < linea.size() && linea[pos] != '"') {
            if (linea[pos] == '\\' && pos + 1 < linea.size()) {
                pos++;
            }
            valor += linea[pos];
            pos++;
        }
        return pos < linea.size(); // si no hubo comilla de cierre, esta roto
    }

    // numero: todo hasta la coma o la llave que cierra
    esTexto = false;
    while (pos < linea.size() && linea[pos] != ',' && linea[pos] != '}') {
        valor += linea[pos];
        pos++;
    }
    valor = limpiarEspacios(valor);
    return !valor.empty();
}

// Convierte un texto de puros digitos (maximo 4) en numero.
static bool textoAEntero(const std::string& texto, int& numero) {
    if (texto.empty() || texto.size() > 4) return false;
    for (char c : texto) {
        if (!isdigit((unsigned char)c)) return false;
    }
    numero = std::stoi(texto);
    return true;
}

bool parsearObjeto(const std::string& linea, Registro& reg, std::string& motivo) {
    std::string objeto = limpiarEspacios(linea);
    if (objeto.empty() || objeto.front() != '{' || objeto.back() != '}') {
        motivo = "la linea no es un objeto JSON {...}";
        return false;
    }

    // 1. Que esten los seis campos y cada uno sea del tipo correcto.
    const int NUM_CAMPOS = 6;
    const std::string NOMBRES[NUM_CAMPOS] = {"month", "day", "year", "time", "ip", "message"};
    const bool DE_TEXTO[NUM_CAMPOS]       = {true,    false, false,  true,   true, true};
    std::string valores[NUM_CAMPOS];
    for (int i = 0; i < NUM_CAMPOS; i++) {
        bool esTexto = false;
        if (!buscarCampo(objeto, NOMBRES[i], valores[i], esTexto)) {
            motivo = "falta el campo " + NOMBRES[i];
            return false;
        }
        if (esTexto != DE_TEXTO[i]) {
            motivo = "el campo " + NOMBRES[i] + (DE_TEXTO[i] ? " debe ser texto" : " debe ser numero");
            return false;
        }
    }
    std::string mes = valores[0], hora = valores[3], ip = valores[4];
    std::string mensaje = limpiarEspacios(valores[5]);

    // 2. El mes tiene que ser Jan a Dec.
    int numMes = mesANumero(mes);
    if (numMes == -1) {
        motivo = "mes invalido (" + mes + ")";
        return false;
    }

    // 3. El dia tiene que existir en ese mes y anio (Feb 30 o Apr 31 no existen).
    int dia = 0, anio = 0;
    if (!textoAEntero(valores[2], anio) || anio < 1) {
        motivo = "anio invalido (" + valores[2] + ")";
        return false;
    }
    if (!textoAEntero(valores[1], dia) || dia < 1 || dia > diasDelMes(numMes, anio)) {
        motivo = "fecha imposible (" + mes + " " + valores[1] + " " + valores[2] + ")";
        return false;
    }

    // 4. La hora va como HH:MM:SS y cada parte en su rango.
    if (!horaValida(hora)) {
        motivo = "hora invalida (" + hora + ")";
        return false;
    }

    // 5. La IP lleva 4 octetos de 0 a 255.
    unsigned int ipNum = 0;
    if (!ipANumero(ip, ipNum)) {
        motivo = "IP mal formada (" + ip + ")";
        return false;
    }

    // 6. El mensaje no puede venir vacio.
    if (mensaje.empty()) {
        motivo = "mensaje vacio";
        return false;
    }

    reg.mes = mes;
    reg.dia = dia;
    reg.anio = anio;
    reg.hora = hora;
    reg.ip = ip;
    reg.mensaje = mensaje;
    reg.ipNum = ipNum;
    // "04:46:01" -> 44601, y la fecha queda como AAAAMMDDhhmmss
    long long hhmmss = std::stoi(hora.substr(0, 2)) * 10000 +
                       std::stoi(hora.substr(3, 2)) * 100 +
                       std::stoi(hora.substr(6, 2));
    reg.fecha = ((long long)anio * 10000 + numMes * 100 + dia) * 1000000 + hhmmss;
    motivo = "";
    return true;
}

bool leerBitacora(const std::string& ruta, std::vector<Registro>& validos,
                  std::vector<Invalido>& invalidos, int& leidos) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return false;
    }

    validos.clear();
    invalidos.clear();
    leidos = 0;

    std::string linea;
    int numLinea = 0;
    while (std::getline(archivo, linea)) {
        numLinea++;
        std::string limpia = limpiarEspacios(linea);

        // Los corchetes del arreglo y las lineas en blanco no son registros.
        if (limpia.empty() || limpia == "[" || limpia == "]") {
            continue;
        }

        // Quitar la coma que separa un objeto del siguiente.
        if (limpia.back() == ',') {
            limpia.pop_back();
        }

        leidos++;
        Registro reg;
        std::string motivo;
        if (parsearObjeto(limpia, reg, motivo)) {
            validos.push_back(reg);
        } else {
            Invalido malo;
            malo.posicion = leidos;
            malo.linea = numLinea;
            malo.motivo = motivo;
            invalidos.push_back(malo);
        }
    }
    return true;
}
