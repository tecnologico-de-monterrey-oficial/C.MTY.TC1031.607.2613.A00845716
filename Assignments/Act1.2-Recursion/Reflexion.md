# Reflexión - Actividad 1.2 Recursión

Diego Contreras Álvarez - A00845716

**¿En qué casos notaste que la versión recursiva fue más lenta o usó más memoria que la iterativa? ¿A qué se debió?**

La más lenta fue fibonacciRecursive, porque cada llamada abre otras dos y muchas repiten el mismo cálculo, así que el número de llamadas crece casi al doble con cada n. En las demás funciones recursivas (suma, bacterias, inversión y potencia) el tiempo es parecido al de la versión con ciclo, pero gastan más memoria porque cada llamada se queda guardada en la pila hasta que llega al caso base. La versión iterativa solo usa un par de variables sin importar qué tan grande sea n.

**Para la suma 1..n, sumFormula resuelve en un solo paso lo que a sumIterative y sumRecursive les toma n pasos. ¿Qué te dice esto sobre buscar una fórmula antes de escribir código?**

Que vale la pena pensar el problema antes de programarlo. Si existe una fórmula, el resultado sale en una sola operación aunque n sea enorme, mientras que el ciclo o la recursión tienen que dar n vueltas. Un rato analizando el problema puede ahorrar mucho tiempo de ejecución.

**Si bacteriasRecursive tuviera que calcular n = 100,000 días, ¿qué problema esperarías encontrar y cómo lo resolverías?**

Esperaría un desbordamiento de pila (stack overflow), porque serían 100,000 llamadas guardadas al mismo tiempo antes de llegar al día 0. Además el número de bacterias crece tan rápido que se pasaría del límite de un long long mucho antes de esos días. Para lo primero usaría la versión iterativa, que hace lo mismo con un solo ciclo y no llena la pila, y para lo segundo tendría que usar un tipo de dato más grande o una librería de números grandes.
