// Diego Contreras
// A00845716

#ifndef HASH_H
#define HASH_H

#include <string>

using namespace std;

// Una funcion hash recibe la matricula y el tamano de la tabla (m)
// y regresa la casilla que le toca, un numero entre 0 y m-1.
// Las tablas guardan cual usar, asi se pueden comparar varias funciones.
typedef int (*FuncionHash)(const string& matricula, int m);

// Las funciones van con "inline" para poder escribirlas completas en el .h

// h(k): el numero de la matricula sin la letra A, mod m
// Ejemplo: A01287044 -> 1287044 mod 31 = 17
inline int hashNumero(const string& matricula, int m) {
    int numero = stoi(matricula.substr(1));
    return numero % m;
}

// Polinomial base 31 usando toda la matricula, con la A.
// Cada caracter vale su codigo ASCII ('A' = 65, '0' = 48, ..., '9' = 57):
// h = ((c0 * 31 + c1) * 31 + c2) * 31 + ... mod m
// Se saca el mod en cada paso para que el numero no crezca de mas.
inline int hashPolinomial31(const string& matricula, int m) {
    long long h = 0;
    for (char c : matricula) {
        h = (h * 31 + c) % m;
    }
    return (int) h;
}

// La mia: pares de digitos en base 17.
// 1. Se quita la A, porque todas la tienen y no ayuda a distinguir.
// 2. Los 8 digitos se parten en 4 pares: A00845716 -> 00 | 84 | 57 | 16
// 3. Se juntan como un numero en base 17, pero al reves: el ultimo par
//    (el que mas cambia entre alumnos) es el que pesa mas.
//    h = (16 * 17^3 + 57 * 17^2 + 84 * 17 + 00) mod m
// 17 es primo y no es 31 ni 67, asi que ningun par se "borra" con el mod
// (eso es lo que le pasa a la polinomial base 31 cuando m = 31).
inline int hashPares17(const string& matricula, int m) {
    long long h = 0;
    // Recorremos los pares del ultimo al primero (posiciones 7-8, 5-6, 3-4, 1-2)
    for (int i = 7; i >= 1; i -= 2) {
        int par = (matricula[i] - '0') * 10 + (matricula[i + 1] - '0');
        h = (h * 17 + par) % m;
    }
    return (int) h;
}

#endif
