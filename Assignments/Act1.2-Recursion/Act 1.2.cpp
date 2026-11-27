// Diego Contreras
// A00845716
// Actividad 1.2 - Recursividad

#include <iostream>
#include <string>

using namespace std;

// Suma de 1 hasta n con un ciclo for
int sumIterative(int n) {
    int suma = 0;
    for (int i = 1; i <= n; i++) {
        suma += i;
    }
    return suma;
}

// Suma de 1 hasta n con recursion
int sumRecursive(int n) {
    if (n <= 0) {
        return 0;
    }
    return n + sumRecursive(n - 1);
}

// Suma de 1 hasta n con la formula de Gauss
int sumFormula(int n) {
    return n * (n + 1) / 2;
}

// Fibonacci con ciclo for, F(1) = 1 y F(2) = 1
long long fibonacciIterative(int n) {
    if (n <= 2) {
        return 1;
    }
    long long a = 1;
    long long b = 1;
    long long fib = 0;
    for (int i = 3; i <= n; i++) {
        fib = a + b;
        a = b;
        b = fib;
    }
    return fib;
}

// Fibonacci con recursion, F(n) = F(n-1) + F(n-2)
long long fibonacciRecursive(int n) {
    if (n <= 2) {
        return 1;
    }
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

// Bacterias con ciclo for. Cada dia nacen el 378% y mueren el 234%
// de las bacterias que hay, y los dos calculos se truncan a enteros.
long long bacteriasIterative(int n) {
    long long bac = 1;
    for (int i = 1; i <= n; i++) {
        long long nacen = (long long)(bac * 3.78);
        long long mueren = (long long)(bac * 2.34);
        bac = bac + nacen - mueren;
    }
    return bac;
}

// Bacterias con recursion. Se guarda el resultado del dia anterior
// en una variable para llamar a la funcion una sola vez por dia.
long long bacteriasRecursive(int n) {
    if (n <= 0) {
        return 1;
    }
    long long anterior = bacteriasRecursive(n - 1);
    long long nacen = (long long)(anterior * 3.78);
    long long mueren = (long long)(anterior * 2.34);
    return anterior + nacen - mueren;
}

// Inversion con ciclo for, interes mensual del 18.75%
double investmentIterative(double cantidad, int meses) {
    double monto = cantidad;
    for (int i = 1; i <= meses; i++) {
        monto = monto * 1.1875;
    }
    return monto;
}

// Inversion con recursion, interes mensual del 18.75%
double investmentRecursive(double cantidad, int meses) {
    if (meses <= 0) {
        return cantidad;
    }
    return investmentRecursive(cantidad, meses - 1) * 1.1875;
}

// n elevado a la potencia y con ciclo for
long long powIterative(int n, int y) {
    long long resultado = 1;
    for (int i = 1; i <= y; i++) {
        resultado *= n;
    }
    return resultado;
}

// n elevado a la potencia y con recursion
long long powRecursive(int n, int y) {
    if (y == 0) {
        return 1;
    }
    return n * powRecursive(n, y - 1);
}

int main() {
    cout << "Suma iterativa de 1 a 6: " << sumIterative(6) << endl;
    cout << "Suma recursiva de 1 a 6: " << sumRecursive(6) << endl;
    cout << "Suma con formula de 1 a 6: " << sumFormula(6) << endl;
    cout << endl;

    cout << "Fibonacci iterativo F(6): " << fibonacciIterative(6) << endl;
    cout << "Fibonacci recursivo F(6): " << fibonacciRecursive(6) << endl;
    cout << endl;

    cout << "Bacterias despues de 6 dias (iterativo): " << bacteriasIterative(6) << endl;
    cout << "Bacterias despues de 6 dias (recursivo): " << bacteriasRecursive(6) << endl;
    cout << endl;

    cout << "Inversion de 1000 en 12 meses (iterativo): " << investmentIterative(1000, 12) << endl;
    cout << "Inversion de 1000 en 12 meses (recursivo): " << investmentRecursive(1000, 12) << endl;
    cout << endl;

    cout << "2 elevado a la 10 (iterativo): " << powIterative(2, 10) << endl;
    cout << "2 elevado a la 10 (recursivo): " << powRecursive(2, 10) << endl;

    return 0;
}
