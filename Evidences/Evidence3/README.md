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

## Cómo correrlo

Desde la carpeta `Evidence3`:

    bash scripts/run.sh       # compila y abre el menu
    bash scripts/pruebas.sh   # compila y corre las pruebas de la Parte A

Los `.out` se generan con las opciones 1 y 2 del menú y quedan en `out/`.

## Orden de los registros

Un registro va antes que otro si su IP es menor (comparada como número de 32
bits, no como texto); si la IP empata, si su fecha y hora es anterior; y si
también empata, por mensaje en orden alfabético. El archivo tiene 15 registros
que comparten IP, fecha y hora con otro; el mensaje los desempata, así que el
orden no depende de que Heap Sort no sea estable.

## Estructura de carpetas

- `include/` contiene los archivos de cabecera. `Heap.h`, `HeapSort.h` y `BST.h`
  son las plantillas de la Parte A.
- `src/` contiene el código fuente (.cpp). `pruebas.cpp` tiene su propio `main`
  con las pruebas de la Parte A.
- `data/` contiene `log607-3.json`.
- `out/` guarda las salidas que genera la app.
- `docs/` contiene el documento de la entrega.
- `scripts/` contiene `run.sh` y `pruebas.sh`.
- `build/` guarda los ejecutables compilados y no se sube al repositorio.
