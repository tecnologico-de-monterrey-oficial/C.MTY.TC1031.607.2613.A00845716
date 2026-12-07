# Evidencia 4

**Autor:** Diego Contreras Alvarez
**Matrícula:** A00845716
**Curso:** Programación de Estructuras de Datos y Algoritmos Fundamentales

Aplicación para una agencia de viajes: con los tiempos y distancias entre
ciudades de Europa (`data/EuropeCities2026.csv`) encuentra la ruta más corta
(menos km) y la más rápida (menos tiempo) entre dos ciudades, en tren y en
carro. Todo usa estructuras propias: tabla hash con encadenamiento para
encontrar cada ciudad por su nombre, grafo dirigido con lista de adyacencias,
BFS, DFS, Dijkstra con min-heap y Merge Sort.

## Video

Enlace: *(pendiente)*

## Cómo compilar y correr

Todo se corre desde la carpeta `Evidence4`, porque el programa lee
`data/EuropeCities2026.csv` y escribe en `out/`. Se necesita un compilador con
C++20.

Con los scripts:

    bash scripts/run.sh       # compila y abre el menú
    bash scripts/tests.sh     # compila y corre las pruebas y el experimento B.3

O a mano:

    mkdir -p build
    g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/Dijkstra.cpp src/Grafo.cpp src/TablaHash.cpp src/entrada.cpp src/lector.cpp src/main.cpp src/normalizar.cpp -o build/app
    ./build/app

    g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/tests.cpp src/normalizar.cpp src/TablaHash.cpp src/Grafo.cpp src/Dijkstra.cpp src/lector.cpp -o build/tests
    ./build/tests

`src/tests.cpp` se compila aparte porque tiene su propio `main`.

## Lo que hace

### Carga del archivo (B.1)

Al abrir, el programa lee el archivo, descarta los renglones con errores
(con su número de línea y el motivo, sin corregirlos) y construye el grafo
solo con los válidos. La clave de la tabla hash es el nombre en minúsculas y
sin acentos (`Málaga` → `malaga`), así que `malaga`, `MALAGA` y `Málaga`
encuentran la misma ciudad; en pantalla y en los archivos se muestra el nombre
original. Geneva, Graz y Vigo solo aparecen en renglones descartados, por eso
no existen en el grafo.

```
===== Carga de data/EuropeCities2026.csv =====
Renglones descartados:
  Linea  44: el origen y el destino son la misma ciudad (Bern)
             "Bern,Bern,0:00,0,0:00,0"
  Linea  55: el tiempo de tren "1:75" no tiene formato h:mm con minutos de 00 a 59
             "Lyon,Geneva,1:75,150,1:40,151"
  Linea  68: tiene 4 campos en lugar de 6
             "Graz,Vienna,2:35,210"
  Linea 103: la ciudad de destino viene vacia
             "Turku,,2:10,180,2:00,170"
  Linea 118: la distancia de tren "-170" no es un entero positivo
             "Porto,Vigo,2:20,-170,1:45,160"
  Linea 191: repite la conexion Riga -> Tallinn de la linea 189 (se conserva la primera)
             "Riga,Tallinn,5:50,342,4:30,330"
  Linea 236: vienen vacios los datos de tren y los de carro
             "Akureyri,Höfn,,,,"
Resumen:
  Renglones leidos:   237 (sin el encabezado)
  Validos:            230
  Descartados:        7
  Ciudades:           85
  Conexiones:         230
  Tabla hash: m = 197, n = 85, alfa = 0.43, casillas vacias = 127, lista mas larga = 3, rehashes = 4
```

### Menú (B.2)

1. **Ciudades en orden alfabético.** Antes de ordenar pide la predicción de
   la posición de Málaga y Östersund. Ordena con Merge Sort por nombre
   normalizado (si empatan, por nombre original), muestra el algoritmo, el
   número de ciudades y de comparaciones, y genera `out/output602-1.out`.
   Al final compara la predicción con el resultado y dice en qué posición
   quedarían si se compararan los `string` sin normalizar.
2. **Lista de adyacencias.** Una línea por ciudad y sus vecinos, todo en
   orden alfabético, con el formato del enunciado. Genera
   `out/output602-2.out` y al final muestra las estadísticas de la tabla hash.
3. **Recorridos.** Pide la ciudad de inicio hasta que exista. Muestra el BFS
   con el nivel de cada ciudad y el DFS (preorden recursivo); una arista
   cuenta si existe por tren o por carro. Genera `out/output602-3.out` (BFS)
   y `out/output602-4.out` (DFS). **Los que se entregan son el recorrido
   desde Madrid**, la última ciudad que recorrí.
4. **Rutas entre dos ciudades.** Pide origen y destino (si alguno no existe
   dice cuál y lo vuelve a pedir; si son la misma ciudad lo avisa), pide la
   predicción y corre Dijkstra cuatro veces: tren y carro, por km y por
   minutos. Para cada caso muestra la ruta, los km, el tiempo, los tramos y
   los contadores de Dijkstra.
5. **Salir.**

El programa no se cierra con ninguna entrada inválida (letras donde va un
número, renglones vacíos, ciudades que no existen); solo termina con la
opción 5 o si se cierra la entrada (Ctrl + D).

### Cómo se cuenta

- **Comparaciones de Merge Sort:** cada vez que se comparan dos ciudades.
- **Comparaciones de la tabla hash:** cada clave de la lista que se compara
  con la buscada (buscar en una lista vacía cuesta 0).
- **Dijkstra:** *push* son los datos que entran al min-heap; *pop* los que
  salen; *pops descartados* los que salen viejos, porque esa ciudad ya tenía
  su distancia final (eliminación perezosa); *relajaciones* las aristas que
  se revisan para intentar mejorar la distancia de un vecino.

## Pruebas obligatorias (opción 4)

En estas corridas la predicción que se escribió fue siempre "no" y "tren".

| Caso | Qué muestra |
|---|---|
| Lisboa → Helsinki | Ruta larga. En tren la más corta (4691 km, 63:50 h) no es la más rápida (46:51 h, 5642 km); en carro coinciden (5207 km, 55:57 h). Gana el tren. |
| Barcelona → Sevilla y Sevilla → Barcelona | En tren la más corta es el directo (550 km) en los dos sentidos, pero la más rápida, por Madrid, tarda 5:20 h de ida y 5:05 h de vuelta, porque Madrid → Barcelona (2:30) y Barcelona → Madrid (2:45) no valen lo mismo. En carro la ida directa es la más corta y la más rápida; de vuelta la más rápida es por Madrid. |
| Madrid → Dubrovnik | No hay ruta en tren (Split ↔ Dubrovnik solo tiene carro). En carro sí: 2719 km, 32:22 h. |
| Madrid → Reykjavik | No existe ninguna ruta: Reykjavik, Akureyri y Höfn solo se conectan entre ellas. |
| Geneva | Solo aparece en la línea 55, que se descartó (`1:75`): el programa dice que no existe y la vuelve a pedir. También se ve el aviso de origen = destino. |
| Belgrade → Sofia (elegida) | En tren la más corta es el directo (482 km, 11:25 h) y la más rápida va por Skopje (514 km, 9:05 h). |

### Lisboa → Helsinki

```
Ciudad de origen: Lisboa
Ciudad de destino: Helsinki

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Lisboa a Helsinki =====

En tren, ruta mas corta (km):
  Ruta:      Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki
  Distancia: 4691 km | Tiempo: 63:50 h | Tramos: 15
  Dijkstra:  push 83 | pop 83 | pops descartados 2 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  Ruta:      Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia: 5642 km | Tiempo: 46:51 h | Tramos: 14
  Dijkstra:  push 88 | pop 88 | pops descartados 7 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia: 5207 km | Tiempo: 55:57 h | Tramos: 11
  Dijkstra:  push 85 | pop 85 | pops descartados 3 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia: 5207 km | Tiempo: 55:57 h | Tramos: 11
  Dijkstra:  push 84 | pop 84 | pops descartados 2 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)          4691 km   63:50 h      15     83    83            2           224
  tren   mas rapida (tiempo)     5642 km   46:51 h      14     88    88            7           224
  carro  mas corta (km)          5207 km   55:57 h      11     85    85            3           226
  carro  mas rapida (tiempo)     5207 km   55:57 h      11     84    84            2           226

En tren la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide 4691 km y tarda 63:50 h; la mas rapida tarda 46:51 h y mide 5642 km.
En carro la ruta mas corta y la mas rapida son la misma.
Lo mas rapido: tren 46:51 h contra carro 55:57 h -> gana el tren.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En tren no (acertaste). En carro si (no acertaste).
  Mas rapido: dijiste tren. Fue el tren (acertaste).
```

### Barcelona → Sevilla

```
Ciudad de origen: Barcelona
Ciudad de destino: Sevilla

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Barcelona a Sevilla =====

En tren, ruta mas corta (km):
  Ruta:      Barcelona -> Sevilla
  Distancia: 550 km | Tiempo: 5:40 h | Tramos: 1
  Dijkstra:  push 85 | pop 85 | pops descartados 4 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  Ruta:      Barcelona -> Madrid -> Sevilla
  Distancia: 1099 km | Tiempo: 5:20 h | Tramos: 2
  Dijkstra:  push 89 | pop 89 | pops descartados 8 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Barcelona -> Sevilla
  Distancia: 994 km | Tiempo: 9:49 h | Tramos: 1
  Dijkstra:  push 87 | pop 87 | pops descartados 5 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Barcelona -> Sevilla
  Distancia: 994 km | Tiempo: 9:49 h | Tramos: 1
  Dijkstra:  push 86 | pop 86 | pops descartados 4 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)           550 km    5:40 h       1     85    85            4           224
  tren   mas rapida (tiempo)     1099 km    5:20 h       2     89    89            8           224
  carro  mas corta (km)           994 km    9:49 h       1     87    87            5           226
  carro  mas rapida (tiempo)      994 km    9:49 h       1     86    86            4           226

En tren la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide 550 km y tarda 5:40 h; la mas rapida tarda 5:20 h y mide 1099 km.
En carro la ruta mas corta y la mas rapida son la misma.
Lo mas rapido: tren 5:20 h contra carro 9:49 h -> gana el tren.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En tren no (acertaste). En carro si (no acertaste).
  Mas rapido: dijiste tren. Fue el tren (acertaste).
```

### Sevilla → Barcelona

```
Ciudad de origen: Sevilla
Ciudad de destino: Barcelona

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Sevilla a Barcelona =====

En tren, ruta mas corta (km):
  Ruta:      Sevilla -> Barcelona
  Distancia: 550 km | Tiempo: 5:40 h | Tramos: 1
  Dijkstra:  push 83 | pop 83 | pops descartados 2 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  Ruta:      Sevilla -> Madrid -> Barcelona
  Distancia: 1099 km | Tiempo: 5:05 h | Tramos: 2
  Dijkstra:  push 88 | pop 88 | pops descartados 7 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Sevilla -> Barcelona
  Distancia: 993 km | Tiempo: 10:16 h | Tramos: 1
  Dijkstra:  push 85 | pop 85 | pops descartados 3 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Sevilla -> Madrid -> Barcelona
  Distancia: 1056 km | Tiempo: 9:20 h | Tramos: 2
  Dijkstra:  push 84 | pop 84 | pops descartados 2 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)           550 km    5:40 h       1     83    83            2           224
  tren   mas rapida (tiempo)     1099 km    5:05 h       2     88    88            7           224
  carro  mas corta (km)           993 km   10:16 h       1     85    85            3           226
  carro  mas rapida (tiempo)     1056 km    9:20 h       2     84    84            2           226

En tren la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide 550 km y tarda 5:40 h; la mas rapida tarda 5:05 h y mide 1099 km.
En carro la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide 993 km y tarda 10:16 h; la mas rapida tarda 9:20 h y mide 1056 km.
Lo mas rapido: tren 5:05 h contra carro 9:20 h -> gana el tren.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En tren no (acertaste). En carro no (acertaste).
  Mas rapido: dijiste tren. Fue el tren (acertaste).
```

### Madrid → Dubrovnik

```
Ciudad de origen: madrid
Ciudad de destino: DUBROVNIK

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Madrid a Dubrovnik =====

En tren, ruta mas corta (km):
  No hay ruta en tren de Madrid a Dubrovnik.
  Dijkstra:  push 83 | pop 83 | pops descartados 2 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  No hay ruta en tren de Madrid a Dubrovnik.
  Dijkstra:  push 87 | pop 87 | pops descartados 6 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
  Distancia: 2719 km | Tiempo: 32:22 h | Tramos: 10
  Dijkstra:  push 85 | pop 85 | pops descartados 3 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
  Distancia: 2719 km | Tiempo: 32:22 h | Tramos: 10
  Dijkstra:  push 83 | pop 83 | pops descartados 1 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)                -         -       -     83    83            2           224
  tren   mas rapida (tiempo)           -         -       -     87    87            6           224
  carro  mas corta (km)          2719 km   32:22 h      10     85    85            3           226
  carro  mas rapida (tiempo)     2719 km   32:22 h      10     83    83            1           226

En tren no hay ruta.
En carro la ruta mas corta y la mas rapida son la misma.
Solo hay ruta en carro.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En carro si (no acertaste).
  Mas rapido: dijiste tren. Fue el carro (no acertaste).
```

### Madrid → Reykjavik

```
Ciudad de origen: Madrid
Ciudad de destino: Reykjavik

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Madrid a Reykjavik =====

En tren, ruta mas corta (km):
  No hay ruta en tren de Madrid a Reykjavik.
  Dijkstra:  push 83 | pop 83 | pops descartados 2 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  No hay ruta en tren de Madrid a Reykjavik.
  Dijkstra:  push 87 | pop 87 | pops descartados 6 | relajaciones 224

En carro, ruta mas corta (km):
  No hay ruta en carro de Madrid a Reykjavik.
  Dijkstra:  push 85 | pop 85 | pops descartados 3 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  No hay ruta en carro de Madrid a Reykjavik.
  Dijkstra:  push 83 | pop 83 | pops descartados 1 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)                -         -       -     83    83            2           224
  tren   mas rapida (tiempo)           -         -       -     87    87            6           224
  carro  mas corta (km)                -         -       -     85    85            3           226
  carro  mas rapida (tiempo)           -         -       -     83    83            1           226

En tren no hay ruta.
En carro no hay ruta.
No existe ninguna ruta de Madrid a Reykjavik (ni en tren ni en carro).

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. No se puede comparar.
  Mas rapido: dijiste tren. No se puede comparar.
```

### Ciudad que solo aparece en un renglón inválido (Geneva)

```
Ciudad de origen: Geneva
La ciudad de origen "Geneva" no existe en el grafo. Escribela otra vez.
Ciudad de origen: Lyon
Ciudad de destino: Lyon
El origen y el destino son la misma ciudad (Lyon). Escribe un destino diferente.
Ciudad de destino: Geneva
La ciudad de destino "Geneva" no existe en el grafo. Escribela otra vez.
Ciudad de destino: Paris

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Lyon a Paris =====

En tren, ruta mas corta (km):
  Ruta:      Lyon -> Paris
  Distancia: 490 km | Tiempo: 2:00 h | Tramos: 1
  Dijkstra:  push 81 | pop 81 | pops descartados 0 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  Ruta:      Lyon -> Paris
  Distancia: 490 km | Tiempo: 2:00 h | Tramos: 1
  Dijkstra:  push 85 | pop 85 | pops descartados 4 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Lyon -> Paris
  Distancia: 480 km | Tiempo: 2:44 h | Tramos: 1
  Dijkstra:  push 86 | pop 86 | pops descartados 4 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Lyon -> Paris
  Distancia: 480 km | Tiempo: 2:44 h | Tramos: 1
  Dijkstra:  push 86 | pop 86 | pops descartados 4 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)           490 km    2:00 h       1     81    81            0           224
  tren   mas rapida (tiempo)      490 km    2:00 h       1     85    85            4           224
  carro  mas corta (km)           480 km    2:44 h       1     86    86            4           226
  carro  mas rapida (tiempo)      480 km    2:44 h       1     86    86            4           226

En tren la ruta mas corta y la mas rapida son la misma.
En carro la ruta mas corta y la mas rapida son la misma.
Lo mas rapido: tren 2:00 h contra carro 2:44 h -> gana el tren.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En tren si (no acertaste). En carro si (no acertaste).
  Mas rapido: dijiste tren. Fue el tren (acertaste).
```

### Pareja elegida: Belgrade → Sofia

```
Ciudad de origen: Belgrade
Ciudad de destino: Sofia

Antes de calcular, tu prediccion:
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, el tren o el carro? (tren/carro): tren

===== De Belgrade a Sofia =====

En tren, ruta mas corta (km):
  Ruta:      Belgrade -> Sofia
  Distancia: 482 km | Tiempo: 11:25 h | Tramos: 1
  Dijkstra:  push 86 | pop 86 | pops descartados 5 | relajaciones 224

En tren, ruta mas rapida (tiempo):
  Ruta:      Belgrade -> Skopje -> Sofia
  Distancia: 514 km | Tiempo: 9:05 h | Tramos: 2
  Dijkstra:  push 87 | pop 87 | pops descartados 6 | relajaciones 224

En carro, ruta mas corta (km):
  Ruta:      Belgrade -> Sofia
  Distancia: 391 km | Tiempo: 4:27 h | Tramos: 1
  Dijkstra:  push 92 | pop 92 | pops descartados 10 | relajaciones 226

En carro, ruta mas rapida (tiempo):
  Ruta:      Belgrade -> Sofia
  Distancia: 391 km | Tiempo: 4:27 h | Tramos: 1
  Dijkstra:  push 89 | pop 89 | pops descartados 7 | relajaciones 226

Resumen:
  Medio  Ruta                  Distancia    Tiempo  Tramos   Push   Pop  Descartados  Relajaciones
  tren   mas corta (km)           482 km   11:25 h       1     86    86            5           224
  tren   mas rapida (tiempo)      514 km    9:05 h       2     87    87            6           224
  carro  mas corta (km)           391 km    4:27 h       1     92    92           10           226
  carro  mas rapida (tiempo)      391 km    4:27 h       1     89    89            7           226

En tren la ruta mas corta y la mas rapida son DIFERENTES: la mas corta mide 482 km y tarda 11:25 h; la mas rapida tarda 9:05 h y mide 514 km.
En carro la ruta mas corta y la mas rapida son la misma.
Lo mas rapido: tren 9:05 h contra carro 4:27 h -> gana el carro.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: dijiste no. En tren no (acertaste). En carro si (no acertaste).
  Mas rapido: dijiste tren. Fue el carro (no acertaste).
```

## Pruebas de las estructuras y experimento B.3

`src/tests.cpp` prueba cada estructura con un grafo de 7 ciudades hecho a
mano cuyo resultado se calculó en papel (normalización, tabla hash con sus
rehashes, BFS, DFS, Dijkstra con sus contadores, rutas sin conexión), y
también el lector con el archivo real y con renglones con acentos y
mayúsculas. Resultado: `73 pasadas, 0 fallidas`.

Después corre el experimento B.3: la misma tabla con la misma regla de
rehash, una vez con la función polinomial y otra con el código del primer
carácter mod m.

```
===== Experimento B.3: que tan importante es la funcion hash =====
85 ciudades, m inicial = 11, rehash al primer primo >= 2m cuando alfa > 0.75
Funcion                           m final   alfa   vacias  lista mas larga   rehashes      promedio exitosa
Polinomial base 31                    197   0.43      127                3          4           1.20 comp.
Codigo del primer caracter            197   0.43      176               15          4           3.65 comp.
Con la primera letra solo se usan 21 casillas (una por letra inicial); la lista mas larga es la de la 'b' con 15 ciudades:
  Barcelona Belfast Belgrade Bari Bucharest Berlin Bern Bialystok Bologna Bordeaux Brussels Budapest Birmingham Bristol Bergen
```

## Uso de IA

Usé GitHub Copilot desde la terminal (Copilot CLI, `copilot -p`), sin permiso
para editar archivos ni correr comandos, para que cada sugerencia llegara como
texto y se pudiera probar antes de usarla. Lo usé solo en algunas partes:

- **Normalizar nombres:** su función pasaba los cinco ejemplos que le di,
  pero con otros nombres fallaba: `Almería` se quedaba como `almería` porque
  no tenía la `í` ni la `Í`, y cambiaba `Ħ` por `i` y `Ŵ` por `u`. Alguien
  que escribiera "almeria" no la encontraría. Lo detecté probando más nombres
  de los que venían en el prompt. Aquí cada letra de la tabla se revisó.
- **Tabla hash:** funcionaba, pero si la clave ya estaba le cambiaba el valor
  sin avisar, y solo tenía una función hash (el B.3 necesita dos). Aquí
  `insert` rechaza la clave repetida y la función se pasa como parámetro.
- **Dijkstra:** estaba bien; con el grafo de prueba dio las mismas distancias
  y los mismos contadores que el de aquí.
- **Validación del CSV:** con el archivo real detectaba bien los 7
  renglones, pero comparaba los nombres sin normalizar: `Malaga,Madrid`
  después de `Málaga,Madrid` no salía como repetida y `MADRID,Madrid` no
  salía como misma ciudad. Además buscaba las repetidas recorriendo todas las
  rutas leídas, que con muchos renglones es O(n²). Aquí se compara el nombre
  normalizado y la repetida se busca con la tabla hash y la lista del origen.
- **Merge Sort:** ordenaba bien, pero cuando dos datos empataban tomaba el de
  la derecha, así que no era estable. Aquí no cambia el resultado porque no
  hay dos ciudades con el mismo nombre, pero el de aquí sí es estable.
- **Revisión del código:** en la Parte A encontró dos cosas reales que se
  corrigieron (un acento escrito como carácter aparte no se quitaba, y
  Dijkstra no rechazaba pesos negativos). En la Parte B no encontró errores;
  sugirió aceptar campos con comillas y horas de más de 5 dígitos, que no se
  aplicaron porque el archivo no usa comillas y 99,999 horas ya sobra.

## Estructura de carpetas

- `include/` tiene los archivos de cabecera. `TablaHash.h`, `Grafo.h`,
  `Dijkstra.h`, `Heap.h` (el de la Evidencia 3) y `normalizar.h` son la
  Parte A.
- `src/` tiene el código fuente (.cpp). `tests.cpp` tiene su propio `main`.
- `data/` tiene `EuropeCities2026.csv` tal como se descargó.
- `out/` guarda las salidas `output602-1.out` a `output602-4.out`.
- `docs/` tiene la reflexión `ReflexEvidencia4.pdf` y el `.docx` del que sale.
- `scripts/` tiene `run.sh` y `tests.sh`.
- `build/` guarda los ejecutables compilados y no se sube al repositorio.
