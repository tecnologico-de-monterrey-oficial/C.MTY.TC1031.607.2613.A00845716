# Actividad 1.3 - Notación asintótica

Diego Contreras Álvarez - A00845716

Las mismas respuestas están en los archivos `Act-1.3.1_Notacion_Asintotica_Iterativos_A00845716.docx` y `Act-1.3.2_Notacion_Asintotica_Recursivos_A00845716.docx` de esta carpeta. El programa en C++ está en `act1-3big.cpp`.

## Act-1.3.1 Algoritmos iterativos

**1) Algoritmo `s = s + i*i` para i de 1 a n**

| Pregunta | Respuesta |
|---|---|
| a) ¿Qué realiza? | Suma los cuadrados de 1 a n (1² + 2² + ... + n²) |
| b) Operación básica | La multiplicación i * i |
| c) Veces que se realiza | n veces |
| d) Orden | O(n) |

**2) Orden de cada algoritmo**

| Inciso | Orden | Por qué |
|---|---|---|
| a | O(n³) | Tres ciclos anidados que dependen de n, aproximadamente n³/3 operaciones |
| b | O(1) | No tiene ciclos ni recursión |
| c | O(log n) | Cuando n es par, i se duplica en cada vuelta; cuando n es impar regresa de inmediato |
| d | O(n) | El ciclo da 2n vueltas con trabajo constante |
| e | O(n²) | El ciclo interno da n - i + 1 vueltas, en total n(n+1)/2 |
| f | O(n) | El while da n + 1 vueltas |
| g | O(n²) | Igual que e pero i avanza de 2 en 2, aproximadamente n²/4 operaciones |
| h | O(n log n) | El ciclo externo da log n vueltas y el interno hasta n/2 cada vez |

## Act-1.3.2 Algoritmos recursivos

**1) Orden de cada algoritmo**

| Inciso | Orden | Por qué |
|---|---|---|
| a | O(2ⁿ) | 4 llamadas por nivel y n/2 niveles, 4^(n/2) = 2ⁿ |
| b | O(3^(n/4)) | 3 llamadas por nivel y n/4 niveles |
| c | O(n²) | T(n) = 4T(n/2) + O(1), por el teorema maestro n^(log₂4) = n² |
| d | O(n^(log₄3)), aproximadamente O(n^0.79) | T(n) = 3T(n/4) + O(1), por el teorema maestro |

**2) Fórmula recursiva del tiempo de ejecución**

| Inciso | Fórmula | Caso base |
|---|---|---|
| a | T(n) = 4T(n - 2) + c, para n > 0 | T(n) = c, para n ≤ 0 |
| b | T(n) = 3T(n - 4) + c, para n > 0 | T(n) = c, para n ≤ 0 |
| c | T(n) = 4T(n / 2) + c, para n > 1 | T(1) = c |
| d | T(n) = 3T(n / 4) + c, para n > 1 | T(1) = c |
