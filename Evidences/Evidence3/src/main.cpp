// Diego Contreras
// A00845716

// Programa principal de la Evidencia 3: lee la bitacora JSON, arma el BST
// de IPs una sola vez y despues muestra el menu. La forma del menu viene
// del main de la Evidencia 2.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include "registro.h"
#include "lector.h"
#include "entrada.h"
#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"

const std::string ARCHIVO = "data/log607-3.json";
const std::string SALIDA_MAYOR = "out/output608-1.out";
const std::string SALIDA_MENOR = "out/output608-2.out";

// Las cuatro respuestas posibles de la prediccion, en el orden del menu.
const std::string PREDICCIONES[4] = {
    "aprox. igual", "aprox. el doble", "aprox. un poco mas del doble", "aprox. cuatro veces"
};

// Muestra cuantos registros se leyeron, cuantos sirven y cuales no.
void mostrarReporteLectura(int leidos, const std::vector<Registro>& validos,
                           const std::vector<Invalido>& invalidos) {
    std::cout << "\nLectura de " << ARCHIVO << std::endl;
    std::cout << "  Registros leidos:    " << leidos << std::endl;
    std::cout << "  Registros validos:   " << validos.size() << std::endl;
    std::cout << "  Registros invalidos: " << invalidos.size() << std::endl;
    if (!invalidos.empty()) {
        std::cout << "\n  Registros omitidos:" << std::endl;
        for (const Invalido& malo : invalidos) {
            std::cout << "    Registro " << std::setw(4) << malo.posicion
            << " (linea " << std::setw(4) << malo.linea << "): " << malo.motivo << std::endl;
        }
    }
}

// Escribe un registro por linea. Regresa false si no se pudo crear el archivo.
bool guardarSalida(const std::string& ruta, const std::vector<Registro>& registros) {
    std::ofstream salida(ruta);
    if (!salida.is_open()) {
        return false;
    }
    for (const Registro& reg : registros) {
        salida << registroATexto(reg) << "\n";
    }
    return true;
}

// Revisa que cada registro vaya despues del anterior en el sentido pedido.
bool estaOrdenado(const std::vector<Registro>& v, bool mayorAMenor) {
    for (int i = 0; i + 1 < (int)v.size(); i++) {
        bool alReves = mayorAMenor ? (v[i] < v[i + 1]) : (v[i + 1] < v[i]);
        if (alReves) {
            return false;
        }
    }
    return true;
}

// Ordena con el heap que toque y regresa cuantas comparaciones hizo.
ResultadoHeapSort ordenarCon(std::vector<Registro>& v, bool mayorAMenor) {
    if (mayorAMenor) {
        return heapSortMayorAMenor(v);
    }
    return heapSortMenorAMayor(v);
}

// Decide a cual de las cuatro respuestas se parece el crecimiento medido.
// Heap Sort hace del orden de n log n comparaciones, asi que con el doble
// de datos deberia salir 2 * log(2n) / log(n), que para n = 7301 es
// aprox. 2.16. Por eso el corte entre "el doble" y "un poco mas del doble"
// esta en 2.05: lo que pasa de 2.05 ya no es solo el doble.
int clasificarCrecimiento(double razon) {
    if (razon < 1.5) return 1;   // aprox. igual
    if (razon < 2.05) return 2;  // aprox. el doble
    if (razon < 3.0) return 3;   // aprox. un poco mas del doble
    return 4;                    // aprox. cuatro veces
}

// Opciones 1 y 2: pide la prediccion, ordena, guarda el archivo y muestra
// el tiempo, las comparaciones, la altura del heap y si se cumplio.
void opcionOrdenar(const std::vector<Registro>& registros, bool mayorAMenor) {
    std::string heap = mayorAMenor ? "MaxHeap" : "MinHeap";
    std::string sentido = mayorAMenor ? "de mayor a menor" : "de menor a mayor";
    std::string ruta = mayorAMenor ? SALIDA_MAYOR : SALIDA_MENOR;
    int n = (int)registros.size();

    std::cout << "\nVas a ordenar " << n << " registros " << sentido
    << " con Heap Sort (" << heap << ")." << std::endl;

    // La prediccion se pide antes de medir, para que el tiempo que tarda
    // el usuario en contestar no cuente como tiempo del algoritmo.
    std::cout << "\nAntes de ordenar, haz tu prediccion." << std::endl;
    std::cout << "Si el archivo tuviera el doble de registros, el numero de"
    << " comparaciones crece..." << std::endl;
    for (int i = 0; i < 4; i++) {
        std::cout << (i + 1) << ". " << PREDICCIONES[i] << std::endl;
    }
    int prediccion = leerEntero("Prediccion: ", 1, 4);

    // Se mide solo el ordenamiento.
    std::vector<Registro> ordenados = registros;
    auto inicio = std::chrono::steady_clock::now();
    ResultadoHeapSort resultado = ordenarCon(ordenados, mayorAMenor);
    auto fin = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(fin - inicio).count();

    // Para saber si se cumplio la prediccion no basta con adivinar: se ordena
    // de verdad una lista con el doble de registros (los mismos dos veces) y
    // se comparan los dos conteos.
    std::vector<Registro> doble = registros;
    for (int i = 0; i < n; i++) {
        doble.push_back(registros[i]);
    }
    long long comparacionesDoble = ordenarCon(doble, mayorAMenor).comparaciones;
    double razon = resultado.comparaciones > 0
                 ? (double)comparacionesDoble / resultado.comparaciones : 0.0;
    int real = clasificarCrecimiento(razon);

    bool guardado = guardarSalida(ruta, ordenados);

    std::cout << "\nResultado (" << heap << ")" << std::endl;
    std::cout << "  Tiempo de ejecucion:   " << std::fixed << std::setprecision(3)
    << ms << " ms" << std::endl;
    std::cout << "  Comparaciones:         " << resultado.comparaciones << std::endl;
    std::cout << "  Altura del heap:       " << resultado.altura << " niveles (con "
    << n << " registros)" << std::endl;
    std::cout << "  Orden verificado:      " << (estaOrdenado(ordenados, mayorAMenor) ? "si" : "NO")
    << std::endl;
    std::cout << "  Con el doble (" << 2 * n << "): " << comparacionesDoble
    << " comparaciones, " << std::setprecision(2) << razon << " veces mas" << std::endl;
    std::cout << "  Tu prediccion:         " << PREDICCIONES[prediccion - 1] << std::endl;
    std::cout << "  Lo que paso:           " << PREDICCIONES[real - 1] << std::endl;
    if (prediccion == real) {
        std::cout << "  Acertaste. Heap Sort hace del orden de n log n comparaciones: al"
        << " duplicar n se duplica el trabajo y ademas el heap crece un nivel." << std::endl;
    } else {
        std::cout << "  No coincidio. Heap Sort hace del orden de n log n comparaciones:"
        << " al duplicar n se duplica el trabajo y ademas el heap crece un nivel,"
        << " por eso sale un poco mas del doble." << std::endl;
    }

    if (guardado) {
        std::cout << "  Archivo generado:      " << ruta << std::endl;
    } else {
        std::cout << "  No se pudo crear " << ruta << " (existe la carpeta out/?)" << std::endl;
    }
}

// Una IP con cuantas veces aparece, para el top 10.
struct ConteoIP {
    unsigned int ip = 0;
    int registros = 0;
};

// Va arriba la IP con mas registros. Si empatan, va arriba la IP menor.
struct MasRegistrosPrimero {
    bool operator()(const ConteoIP& a, const ConteoIP& b) const {
        if (a.registros != b.registros) {
            return a.registros > b.registros;
        }
        return a.ip < b.ip;
    }
};

// Opcion 3: mete todas las IPs del BST a un MaxHeap por numero de
// registros y saca las 10 primeras.
void opcionTop10(const BST<unsigned int>& ips) {
    Heap<ConteoIP, MasRegistrosPrimero> heap;
    ips.inorden([&heap](unsigned int ip, int contador) {
        ConteoIP par;
        par.ip = ip;
        par.registros = contador;
        heap.push(par);
    });

    int distintas = heap.size();
    std::cout << "\nTop 10 de IPs con mas registros (" << distintas << " IPs distintas)" << std::endl;
    std::cout << "  Lugar  IP                Registros" << std::endl;

    int lugar = 0;
    int ultimoConteo = 0;
    while (lugar < 10 && !heap.empty()) {
        ConteoIP actual = heap.top();
        heap.pop();
        lugar++;
        ultimoConteo = actual.registros;
        std::cout << "  " << std::setw(5) << lugar << "  " << std::left << std::setw(18)
        << numeroAIp(actual.ip) << std::right << std::setw(9) << actual.registros << std::endl;
    }

    // Si las que siguen tienen el mismo numero que la decima, empataron
    // con ella pero se quedaron fuera.
    int empatadasFuera = 0;
    while (lugar == 10 && !heap.empty() && heap.top().registros == ultimoConteo) {
        heap.pop();
        empatadasFuera++;
    }
    if (empatadasFuera > 0) {
        std::cout << "\n  Hay " << empatadasFuera << (empatadasFuera == 1 ? " IP mas" : " IPs mas")
        << " con " << ultimoConteo << " registros fuera del top 10"
        << " (empatan con el lugar 10; entra la IP menor)." << std::endl;
    }
}

// Pide una IP hasta que tenga el formato correcto y la regresa como numero.
unsigned int leerIP(const std::string& mensaje) {
    while (true) {
        std::string texto = leerTextoNoVacio(mensaje);
        unsigned int numero = 0;
        if (ipANumero(texto, numero)) {
            return numero;
        }
        std::cout << "IP invalida. Deben ser 4 numeros de 0 a 255 separados por punto,"
        << " por ejemplo 10.14.9.200." << std::endl;
    }
}

// El techo de log2(n): el menor k con 2^k >= n.
int techoLog2(int n) {
    int k = 0;
    long long potencia = 1;
    while (potencia < n) {
        potencia *= 2;
        k++;
    }
    return k;
}

// Opcion 4: busca una IP en el BST y dice cuantas veces aparece.
void opcionBuscarIP(const BST<unsigned int>& ips) {
    unsigned int ip = leerIP("\nIP a buscar: ");
    int comparaciones = 0;
    int veces = ips.search(ip, comparaciones);

    std::cout << std::endl;
    if (veces > 0) {
        std::cout << "  " << numeroAIp(ip) << " aparece " << veces
        << (veces == 1 ? " vez" : " veces") << " en el archivo." << std::endl;
    } else {
        std::cout << "  No hay registros para " << numeroAIp(ip) << "." << std::endl;
    }

    int n = ips.size();
    int altura = ips.height();
    int minimo = techoLog2(n);
    std::cout << "  Comparaciones de la busqueda: " << comparaciones << std::endl;
    std::cout << "  Altura actual del BST:        " << altura << " niveles" << std::endl;
    std::cout << "  techo(log2 n) con n = " << n << ":   " << minimo << std::endl;
    std::cout << "  El arbol es " << std::fixed << std::setprecision(1)
    << (minimo > 0 ? (double)altura / minimo : 0.0)
    << " veces mas alto que un arbol balanceado. Una busqueda nunca pasa de "
    << altura << " comparaciones." << std::endl;
}

void mostrarMenu(int registros, int ipsDistintas) {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  Analizador de bitacora - Evidencia 3" << std::endl;
    std::cout << "  " << registros << " registros validos, " << ipsDistintas
    << " IPs distintas" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Ordenar de mayor a menor (MaxHeap)" << std::endl;
    std::cout << "2. Ordenar de menor a mayor (MinHeap)" << std::endl;
    std::cout << "3. Top 10 de IPs con mas registros" << std::endl;
    std::cout << "4. Buscar una IP" << std::endl;
    std::cout << "5. Salir" << std::endl;
}

int main() {
    std::vector<Registro> registros;
    std::vector<Invalido> invalidos;
    int leidos = 0;

    if (!leerBitacora(ARCHIVO, registros, invalidos, leidos)) {
        std::cout << "No se pudo abrir " << ARCHIVO
        << ". Corre el programa desde la carpeta Evidence3." << std::endl;
        return 1;
    }
    mostrarReporteLectura(leidos, registros, invalidos);

    // El BST de IPs se arma una sola vez, aqui. Las IPs repetidas solo
    // suben el contador de su nodo.
    BST<unsigned int> ips;
    for (const Registro& reg : registros) {
        ips.insert(reg.ipNum);
    }

    while (true) {
        mostrarMenu((int)registros.size(), ips.size());
        int opcion = leerEntero("Opcion: ", 1, 5);

        if (opcion == 1) {
            opcionOrdenar(registros, true);
        } else if (opcion == 2) {
            opcionOrdenar(registros, false);
        } else if (opcion == 3) {
            opcionTop10(ips);
        } else if (opcion == 4) {
            opcionBuscarIP(ips);
        } else {
            std::cout << "Hasta luego." << std::endl;
            break;
        }
    }
    return 0;
}
