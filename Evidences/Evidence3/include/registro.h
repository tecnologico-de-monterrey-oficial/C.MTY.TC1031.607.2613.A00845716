// Diego Contreras
// A00845716

// Estructura de un registro de la bitacora y funciones para validar sus
// partes. Viene del registro.h de la Evidencia 2, pero ahora los datos
// llegan de un JSON y el orden es primero por IP.

#pragma once
#include <string>

struct Registro {
    std::string mes;      // "Nov"
    int dia = 0;          // 13
    int anio = 0;         // 2024
    std::string hora;     // "04:46:01"
    std::string ip;       // "10.14.14.131"
    std::string mensaje;  // "SQL Injection Attempt"

    // Campos que se calculan una sola vez al leer, para que comparar sea rapido.
    unsigned int ipNum = 0;  // 10.14.14.131 se guarda como 10*256^3 + 14*256^2 + 14*256 + 131
    long long fecha = 0;     // Nov 13 2024 04:46:01 se guarda como 20241113044601
};

// Un registro va antes que otro si su IP es menor (como numero); si la IP
// empata, si su fecha y hora es anterior; y si tambien empata, por mensaje
// en orden alfabetico. El mensaje desempata los registros que comparten IP,
// fecha y hora, asi el orden no depende de como venian en el archivo.
inline bool operator<(const Registro& a, const Registro& b) {
    if (a.ipNum != b.ipNum) return a.ipNum < b.ipNum;
    if (a.fecha != b.fecha) return a.fecha < b.fecha;
    return a.mensaje < b.mensaje;
}

std::string limpiarEspacios(const std::string& texto);

// Recibe "Jan" a "Dec" y regresa 1 a 12. Si no es un mes regresa -1.
int mesANumero(const std::string& mes);

// Cuantos dias tiene un mes, considerando anios bisiestos.
int diasDelMes(int mes, int anio);

// Revisa que el texto sea "HH:MM:SS" con cada parte en su rango.
bool horaValida(const std::string& hora);

// Convierte "10.14.14.131" en su numero de 32 bits. Pide 4 octetos de
// 1 a 3 digitos y cada uno de 0 a 255. Si no sirve regresa false.
bool ipANumero(const std::string& texto, unsigned int& numero);

// Lo contrario: 168693379 -> "10.14.14.131".
std::string numeroAIp(unsigned int numero);

// La linea que va en los archivos de salida, igual que en las evidencias
// anteriores: "Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt".
std::string registroATexto(const Registro& reg);
