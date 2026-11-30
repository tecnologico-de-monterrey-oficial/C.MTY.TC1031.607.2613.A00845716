// Diego Contreras
// A00845716

// Validaciones de las partes de un registro y conversiones de la IP.
// mesANumero, limpiarEspacios y diasDelMes vienen de la Evidencia 2.

#include "registro.h"
#include <cctype>

// Los meses van en orden, asi la posicion en el arreglo mas 1 es el numero del mes.
static const std::string MESES[12] = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

int mesANumero(const std::string& mes) {
    for (int i = 0; i < 12; i++) {
        if (mes == MESES[i]) {
            return i + 1;
        }
    }
    return -1;
}

// Quita los espacios de los extremos del texto.
std::string limpiarEspacios(const std::string& texto) {
    int inicio = 0;
    int fin = (int)texto.size() - 1;
    while (inicio <= fin && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    while (fin >= inicio && isspace((unsigned char)texto[fin])) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio + 1);
}

int diasDelMes(int mes, int anio) {
    if (mes == 2) {
        bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
        return bisiesto ? 29 : 28;
    }
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        return 30;
    }
    return 31;
}

// Revisa que todos los caracteres de un pedazo del texto sean digitos.
static bool sonDigitos(const std::string& texto, int desde, int cuantos) {
    for (int i = desde; i < desde + cuantos; i++) {
        if (!isdigit((unsigned char)texto[i])) {
            return false;
        }
    }
    return true;
}

bool horaValida(const std::string& hora) {
    if (hora.size() != 8 || hora[2] != ':' || hora[5] != ':' ||
        !sonDigitos(hora, 0, 2) || !sonDigitos(hora, 3, 2) || !sonDigitos(hora, 6, 2)) {
        return false;
    }
    int h = std::stoi(hora.substr(0, 2));
    int m = std::stoi(hora.substr(3, 2));
    int s = std::stoi(hora.substr(6, 2));
    return h <= 23 && m <= 59 && s <= 59;
}

// Lee la IP octeto por octeto. Cada octeto se va armando digito por digito
// y al terminarlo se recorre el numero 8 bits (se multiplica por 256).
bool ipANumero(const std::string& texto, unsigned int& numero) {
    unsigned int resultado = 0;
    int octetos = 0;  // cuantos octetos van completos
    int digitos = 0;  // cuantos digitos lleva el octeto actual
    int valor = 0;    // el valor del octeto actual

    for (int i = 0; i <= (int)texto.size(); i++) {
        // al final del texto se cierra el ultimo octeto, igual que con un punto
        char c = (i == (int)texto.size()) ? '.' : texto[i];
        if (isdigit((unsigned char)c)) {
            digitos++;
            if (digitos > 3) return false;   // "1234" no es octeto
            valor = valor * 10 + (c - '0');
        } else if (c == '.') {
            if (digitos == 0) return false;  // "10..14" o ".10"
            if (valor > 255) return false;   // "256"
            resultado = resultado * 256 + valor;
            octetos++;
            digitos = 0;
            valor = 0;
        } else {
            return false;                    // letras, espacios, etc.
        }
    }
    if (octetos != 4) return false;          // "10.14.12" o "1.2.3.4.5"

    numero = resultado;
    return true;
}

std::string numeroAIp(unsigned int numero) {
    return std::to_string((numero >> 24) & 255) + "." +
           std::to_string((numero >> 16) & 255) + "." +
           std::to_string((numero >> 8) & 255) + "." +
           std::to_string(numero & 255);
}

std::string registroATexto(const Registro& reg) {
    // El dia lleva dos digitos, igual que en los logs de las evidencias anteriores.
    std::string dia = (reg.dia < 10 ? "0" : "") + std::to_string(reg.dia);
    return reg.mes + " " + dia + " " + std::to_string(reg.anio) + " " +
           reg.hora + " " + reg.ip + " " + reg.mensaje;
}
