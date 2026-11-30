# Evidencia 3

**Autor:** Diego Contreras Alvarez
**Matrícula:** A00845716
**Curso:** Programación de Estructuras de Datos y Algoritmos Fundamentales

Analizador de la bitácora de incidentes en JSON con estructuras propias:
Heap binario (MaxHeap y MinHeap), Heap Sort y un BST que cuenta cuántas veces
aparece cada IP.

## Nota sobre los nombres de archivos

- **log608 contra log607.** Las instrucciones hablan de `log608-3.json`, pero el
  archivo que nos entregaron se llama `log607-3.json`. Se usa con el nombre con
  el que llegó, igual que en la Evidencia 2.
- **Archivos de salida.** Se llaman `output608-1.out` (de mayor a menor, opción 1)
  y `output608-2.out` (de menor a mayor, opción 2), tal cual los piden las
  instrucciones.

## Video

Enlace al video: (pendiente)

## Cómo compilar y correr

Todo se corre desde la carpeta `Evidence3`, porque el programa busca
`data/log607-3.json` y escribe en `out/`. Se necesita un compilador con C++20.

Con los scripts:

    bash scripts/run.sh       # compila y abre el menu
    bash scripts/tests.sh     # compila y corre las pruebas de la Parte A

O a mano:

    g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/entrada.cpp src/lector.cpp src/main.cpp src/registro.cpp -o build/app
    ./build/app

    g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/tests.cpp -o build/tests
    ./build/tests

`src/tests.cpp` se compila aparte porque tiene su propio `main`.

Al abrir, el programa muestra el reporte de lectura (registros leídos, válidos
e inválidos con su motivo) y después el menú:

1. Ordenar de mayor a menor con MaxHeap: genera `out/output608-1.out`.
2. Ordenar de menor a mayor con MinHeap: genera `out/output608-2.out`.
3. Top 10 de IPs con más registros.
4. Buscar una IP con el BST.
5. Salir.

## Orden de los registros

Un registro va antes que otro si su IP es menor (comparada como número de 32
bits, no como texto); si la IP empata, si su fecha y hora es anterior; y si
también empata, por mensaje en orden alfabético. El archivo tiene 15 registros
que comparten IP, fecha y hora con otro; el mensaje los desempata, así que el
orden no depende de que Heap Sort no sea estable.

## Uso de IA

Usé GitHub Copilot desde la terminal (Copilot CLI, `copilot -p`), sin permiso
para editar archivos ni correr comandos, para que cada sugerencia llegara como
texto y se pudiera revisar antes de usarla. Lo usé de dos formas:

- **Revisión de la Parte A:** le pasé `Heap.h`, `HeapSort.h` y `BST.h` para que
  buscara errores. No encontró errores reales y una de sus sugerencias
  contradecía la instrucción: que `size()` del BST regresara el total de
  inserciones en lugar del número de nodos.
- **Piezas de la Parte B:** le pedí el comparador del registro, el lector del
  JSON, el top 10 y la predicción. Cada respuesta la compilé y la probé con el
  archivo real antes de decidir. Lo que falló:
  - El comparador convertía la IP de texto a número en cada comparación: mismo
    orden, pero unas 12 veces más lento (~120 ms contra ~10 ms). Además
    convertía `10.14.256.7` en `10.15.0.7` sin avisar. Aquí la IP se convierte
    una sola vez al leer (`ipNum`).
  - El lector usaba `std::map`, que está prohibido, y con una sola línea rota
    rechazaba todo el archivo. El lector de aquí revisa línea por línea y solo
    omite la mala.
  - El top 10 llamaba `Registro` a la pareja (IP, conteo) y chocaba con el
    `Registro` del programa. Aquí se llama `ConteoIP`.
  - La predicción se leía con `cin >>` sin validar. Aquí se usa `leerEntero`.

Los prompts completos y el análisis de cada caso están en la sección 6 de
`docs/ReflexEvidencia3.pdf`.

## Estructura de carpetas

- `include/` contiene los archivos de cabecera. `Heap.h`, `HeapSort.h` y `BST.h`
  son las plantillas de la Parte A.
- `src/` contiene el código fuente (.cpp). `tests.cpp` tiene su propio `main`
  con las pruebas de la Parte A.
- `data/` contiene `log607-3.json`.
- `out/` guarda las salidas que genera la app.
- `docs/` contiene el documento de la entrega (`ReflexEvidencia3.docx` y `ReflexEvidencia3.pdf`).
- `scripts/` contiene `run.sh` y `tests.sh`.
- `build/` guarda los ejecutables compilados y no se sube al repositorio.
