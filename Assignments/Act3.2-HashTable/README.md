# Act 3.2 - Tablas hash

Diego Contreras - A00845716

Las matrículas de `Students.csv` se guardan en dos tablas hash: una con encadenamiento (`TablaEncadenamiento.h`, `vector<list<string>>`) y otra con sondeo lineal (`TablaSondeoLineal.h`, casillas con estado VACIA, OCUPADA o BORRADA). Las funciones hash están en `Hash.h` y `main.cpp` corre el escenario completo.

```
g++ -std=c++17 -o main main.cpp
./main
```

El programa imprime cada paso en pantalla y además lo escribe en `encadenamiento.out` y `sondeo.out`. Al final agrega la comparación de funciones hash que está más abajo.

## Cómo se cuenta

- **Comparación** (encadenamiento): cada matrícula de la lista que se compara con la buscada. Buscar en una lista vacía cuesta 0.
- **Sondeo** (sondeo lineal): cada casilla que se revisa, incluida la VACIA donde termina una búsqueda sin éxito. La búsqueda no se detiene en una BORRADA y revisa a lo mucho las m casillas.
- **Colisiones**: en encadenamiento, las matrículas que cayeron en una lista que ya tenía a alguien (una lista de tamaño t tiene t − 1). En sondeo, las matrículas que no quedaron en su casilla h.
- **Bloque más largo**: casillas seguidas OCUPADAS o BORRADAS. Como el sondeo da la vuelta, un bloque que pasa de la casilla m − 1 a la 0 cuenta como uno solo.
- **Promedio de búsqueda exitosa**: se busca cada matrícula guardada, se suman sus comparaciones o sondeos y se divide entre n.
- **Modo sin lápidas**: al terminar el paso 1 se hace una copia de la tabla de sondeo con `setSinLapidas(true)` y recibe las mismas bajas del paso 2. En ese modo eliminar deja la casilla VACIA.

## Predicciones

### Paso 1: ¿cuál tendrá peor promedio de búsqueda?

**Predicción:** sondeo lineal. α = 28/31 ≈ 0.90 es muy alto. En encadenamiento cada colisión solo alarga su propia lista, pero en sondeo lineal la matrícula se recorre a la casilla de al lado, los bloques se juntan y una búsqueda tiene que pasar por todo el bloque. Con las fórmulas del libro esperaba unas 1 + α/2 ≈ 1.45 comparaciones en encadenamiento y ½(1 + 1/(1 − α)) ≈ 5.7 sondeos en sondeo lineal.

**Resultado:** encadenamiento 43/28 = 1.54 y sondeo lineal 79/28 = 2.82. Sí salió peor el sondeo lineal, aunque menos de lo que daba la fórmula: con estas matrículas h(k) dejó solo 3 casillas VACIAS, pero el bloque más largo ya ocupa 26 de las 31 casillas (de la 4 a la 29).

### Paso 3: ¿cuántas búsquedas fallan sin lápidas?

**Predicción:** viendo la tabla del paso 2, las bajas dejan VACIAS las casillas 10, 17 y 21. Una búsqueda falla si tiene que pasar por una de ellas antes de llegar a la matrícula:

| Matrícula | h | Está en | Pasa por | ¿Falla? |
|---|---|---|---|---|
| A01724225 | 5 | 11 | 10 | sí |
| A00846007 | 17 | 18 | 17 | sí |
| A00844457 | 17 | 28 | 17 | sí |
| A00845422 | 21 | 24 | 21 | sí |
| A00843645 | 11 | 19 | 17 | sí |
| A01287161 | 10 | (dada de baja) | | no está, y está bien |

Predije que fallan las 5 matrículas que sí están inscritas.

**Resultado:** fallaron 5 de 5. Con lápidas las cinco se encuentran (con 7, 2, 12, 4 y 9 sondeos).

### Polinomial base 31 con m = 31

**Predicción:** le va a ir muy mal. La polinomial es c0·31⁸ + c1·31⁷ + … + c7·31 + c8. Al sacar mod 31, todos los términos que llevan 31 se hacen 0 y solo queda c8, el último carácter. Ni la A ni los otros dígitos cuentan. El último carácter es un dígito ('0' = 48 hasta '9' = 57), así que solo puede caer en las casillas 17 a 26: a lo mucho 10 listas con algo y por lo menos 21 vacías.

**Resultado:** 21 listas vacías, una lista de 7 en la casilla 19 (las 7 matrículas que terminan en 2) y en sondeo lineal un solo bloque de 28 casillas con 10.68 sondeos de promedio. No me sorprendió porque ya había hecho la cuenta, pero sí lo exagerado: es casi 4 veces peor que h(k) con la misma m. Con m = 67 la misma función queda igual de bien que h(k), porque 31 no divide a 67 y ya no se borra ningún carácter.

## Paso 5: ¿cambió el promedio?

Hay 28 alumnos en las dos tablas, igual que en el paso 1 (salieron 3 y entraron 3; A00846007 se rechazó porque ya estaba).

- **Encadenamiento:** bajó de 43/28 = 1.54 a 42/28 = 1.50. Al quitar A01287044, que era la primera de la lista 17, las otras dos subieron un lugar, y A01700009 entró sola a la lista 0. A01700026 quedó tercera en la lista 17.
- **Sondeo lineal:** se quedó igual, 79/28 = 2.82. Las tres que salieron y las tres que entraron estaban en su propia casilla h (1 sondeo cada una), y la lápida de la casilla 21 se sigue contando como sondeo para quien pasa por ahí (A00845422 sigue costando 4). Pero la tabla sí quedó peor para las búsquedas que fallan: solo quedan 2 VACIAS (3 y 30) y una BORRADA.

Después del rehash a m = 67 la lápida desaparece y quedan 31/28 = 1.11 en encadenamiento y 33/28 = 1.18 en sondeo lineal.

## Mi función hash: pares en base 17

Idea (`hashPares17` en `Hash.h`):

1. Quito la A porque todas las matrículas la tienen y no sirve para distinguirlas.
2. Parto los 8 dígitos en 4 pares: A00845716 → 00 | 84 | 57 | 16.
3. Junto los pares como un número en base 17, pero al revés: el último par, que es el que más cambia entre alumnos, es el que más pesa. h = (16·17³ + 57·17² + 84·17 + 00) mod m.
4. Uso 17 porque es primo y no es 31 ni 67, así que con esas m no se borra ningún par como le pasa a la polinomial base 31.

Además, con h(k) dos matrículas seguidas caen en casillas pegadas (A00844802 → 21 y A00844803 → 22), y en sondeo lineal eso junta bloques. Con la mía, sumar 1 a la matrícula mueve 17³ = 4913 lugares, que con m = 31 son 15 casillas (A00844802 → 16 y A00844803 → 0).

Probé otras ideas (polinomial base 37 sobre los dígitos, multiplicar el número por una constante) y me quedé con esta porque fue la que mejor salió con m = 31 y m = 67.

Tabla con las 28 matrículas, sin bajas:

| Función | m | Vacías | Lista más larga | Bloque más largo | Promedio encadenamiento | Promedio sondeo |
|---|---|---|---|---|---|---|
| h(k) = número mod m | 31 | 14 | 4 | 26 | 1.54 | 2.82 |
| h(k) = número mod m | 67 | 42 | 2 | 4 | 1.11 | 1.18 |
| Polinomial base 31 (con la A) | 31 | 21 | 7 | 28 | 2.54 | 10.68 |
| Polinomial base 31 (con la A) | 67 | 42 | 2 | 6 | 1.11 | 1.11 |
| La mía (pares en base 17) | 31 | 10 | 3 | 24 | 1.29 | 1.79 |
| La mía (pares en base 17) | 67 | 41 | 2 | 5 | 1.07 | 1.07 |

*Vacías* son las listas vacías del encadenamiento. En sondeo lineal sin bajas siempre quedan m − n VACIAS (3 con m = 31 y 39 con m = 67).

Con m = 31 la mía gana en todo: menos vacías, lista más corta, bloque más corto y casi un sondeo menos de promedio (1.79 contra 2.82). Con m = 67 hay tanto espacio que las tres quedan casi igual; la mía tiene una lista vacía menos pero un bloque de 5 contra 4. Con solo 28 matrículas parte de la ventaja puede ser suerte, porque h(k) con m primo ya es una buena función. Y la mía tiene la misma trampa que la polinomial: con m = 17 solo contaría el primer par (00 o 01) y todo caería en 2 casillas.

## Preguntas

**1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?**

En sondeo lineal una matrícula puede quedar lejos de su casilla h, y para encontrarla hay que seguir el mismo camino que siguió al insertarse. La búsqueda se detiene en la primera VACIA porque piensa: "si estuviera, habría quedado aquí o antes". Si una baja deja VACIA una casilla a la mitad de ese camino, la búsqueda se corta ahí y dice que no está, aunque la matrícula siga más adelante. Por ejemplo, A00846007 tiene h = 17 y está en la 18; al vaciar la 17 la búsqueda se detiene en 1 sondeo. En el paso 3 fallaron las 5. En encadenamiento cada matrícula vive en la lista de su propia casilla y nunca en la de otra, así que quitar un nodo no corta el camino de nadie: los demás de la lista siguen ligados.

**2. Buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?**

Cuesta 21. Su h es 10, y esa casilla quedó BORRADA, así que la búsqueda no puede detenerse ahí. Tiene que recorrer todo el bloque de la 11 a la 29 hasta la VACIA de la 30. Una búsqueda que falla cuesta lo que queda del bloque, y este bloque es casi toda la tabla. Con cientos de bajas las lápidas nunca vuelven a ser VACIAS, las pocas VACIAS que quedan se van llenando con las altas y los bloques se juntan. Al final una búsqueda que falla (y también cada alta, que tiene que llegar a una VACIA para revisar que no esté repetida) recorrería casi las m casillas, aunque haya pocos alumnos inscritos. Por eso hay que hacer rehash de vez en cuando: las lápidas no se copian y vuelven a aparecer las VACIAS.

**3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?**

Su h es 17 y la casilla 17 estaba BORRADA (era de A01287044). Se habría metido ahí sin ver que ya estaba en la 18, y el mismo alumno quedaría dos veces: n = 29 con 28 alumnos reales. Buscarlo encontraría la copia de la 17, y si después se diera de baja solo se borraría esa; la de la 18 seguiría ahí, así que el alumno seguiría apareciendo como inscrito después de darlo de baja. Como insertar sí sigue hasta encontrarla, la rechazó con 2 sondeos.

**4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?**

El sondeo lineal. Con m = 31 encadenamiento queda en 1.54 comparaciones y sondeo en 2.82; la búsqueda que falla de A01287161 cuesta 0 comparaciones contra 21 sondeos, y hay un bloque de 26 de las 31 casillas. En encadenamiento una colisión solo alarga su lista y el costo crece poco a poco con α (≈ 1 + α/2). En sondeo lineal las colisiones ocupan las casillas de los vecinos, los bloques se juntan y crecen cada vez más rápido; el costo crece como 1/(1 − α), que se dispara cuando α se acerca a 1, y con α = 1 ya no cabe nada. Con m = 67 (α ≈ 0.42) los dos quedan casi iguales: 1.11 contra 1.18, el bloque más largo es de 4 y hay 39 VACIAS, así que una búsqueda que falla se detiene rápido. Se gasta más memoria a cambio de que todo vuelva a costar casi 1.

**5. ¿Qué hace buena o mala a una función hash para matrículas?**

Buena: que use los dígitos que cambian entre alumnos, que reparta parejo y que no comparta factores con m. Mala: que dependa de algo que casi no cambia (la A o el 00/01 del principio) o que m se coma parte de la matrícula. La polinomial base 31 con m = 31 es el peor caso: solo usa el último dígito y queda con 21 vacías, una lista de 7, un bloque de 28 y 10.68 sondeos. La misma función con m = 67 queda tan bien como h(k) (42 vacías, lista de 2), así que una función es buena o mala junto con su m. h(k) con m primo ya reparte bien (14 vacías con m = 31), pero deja las matrículas seguidas en casillas pegadas, y eso en sondeo lineal junta bloques. La mía reparte un poco mejor con m = 31 (10 vacías, lista de 3, bloque de 24) y separa las matrículas seguidas, pero con m = 67 casi no hay diferencia, porque con α bajo cualquier función razonable funciona.
