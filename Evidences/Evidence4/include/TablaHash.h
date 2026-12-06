// Diego Contreras
// A00845716

// Tabla hash con encadenamiento para encontrar un vertice por su nombre.
//   clave: nombre normalizado de la ciudad (minusculas y sin acentos)
//   valor: indice del vertice en el grafo
// Cada casilla tiene una lista ligada; si dos claves caen en la misma casilla
// (colision) las dos se quedan en esa lista.
// Empieza con m = 11. Despues de cada insercion, si alfa = n/m > 0.75,
// hace rehash al primer numero primo >= 2m.

#pragma once

#include <list>
#include <ostream>
#include <string>
#include <vector>

// Una funcion hash recibe la clave y m, y regresa una casilla de 0 a m-1.
// La tabla guarda cual usar, asi el experimento B.3 puede comparar dos.
typedef int (*FuncionHash)(const std::string& clave, int m);

// Polinomial base 31 con el metodo de Horner, sacando mod m en cada paso:
// h = (((c0 * 31 + c1) * 31 + c2) * 31 + ...) mod m
int hashPolinomial(const std::string& clave, int m);

// La del experimento B.3: el codigo del primer caracter mod m.
int hashPrimeraLetra(const std::string& clave, int m);

bool esPrimo(int numero);

// El primer numero primo que sea >= numero.
int primoMayorOIgual(int numero);

class TablaHash {
    private:
        struct Entrada {
            std::string clave;
            int valor;
        };

        std::vector<std::list<Entrada>> casillas;
        int n = 0;           // cuantas claves hay guardadas
        int rehashes = 0;    // cuantas veces crecio la tabla
        FuncionHash funcion;

        void rehash(int nuevoM);

    public:
        static const int M_INICIAL = 11;

        explicit TablaHash(FuncionHash funcion = hashPolinomial);

        // Agrega la clave con su valor. Si la clave ya estaba no la cambia
        // y regresa false.
        bool insert(const std::string& clave, int valor);

        // Regresa el valor de la clave, o -1 si no esta.
        // comparaciones cuenta cuantas claves de la lista se compararon
        // con la buscada (buscar en una lista vacia cuesta 0).
        int search(const std::string& clave, int& comparaciones) const;
        int search(const std::string& clave) const;

        // Estadisticas
        int getM() const;
        int getN() const;
        double getAlfa() const;
        int casillasVacias() const;
        int listaMasLarga() const;
        int getRehashes() const;

        // Promedio de comparaciones de una busqueda exitosa: se busca cada
        // clave guardada y se divide el total de comparaciones entre n.
        double promedioBusquedaExitosa() const;

        void imprimirEstadisticas(std::ostream& out) const;
};
