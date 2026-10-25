# Act 2.5 - BST

Diego Contreras - A00845716

Árbol Binario de Búsqueda con template (`bst.h`) y un menú para probarlo (`bst.cpp`).

```
g++ -std=c++17 -o bst bst.cpp
./bst
```

Métodos: `insert`, `remove` (es el `delete` de la especificación, pero `delete` ya es palabra reservada de C++), `print`, `find`, `visit` (1 preorder, 2 inorder, 3 postorder, 4 por nivel), `height`, `ancestors` y `whatLevelAmI`. La raíz está en el nivel 1 y un árbol vacío tiene altura 0.

## Reflexión

**¿Qué aprendiste al implementar estos métodos más complejos?**
Que casi todo en un árbol sale con recursión: si sabes resolverlo para un nodo y sus dos hijos, ya está. Lo más difícil fue `delete` cuando el nodo tiene dos hijos, porque hay que reemplazarlo por el menor de la derecha para no romper el orden.

**¿Qué tan útil fue Copilot en esta actividad?**
Bastante para lo repetitivo, como los tres recorridos y el menú. Me ahorró tiempo escribiendo, pero igual tuve que revisar todo.

**¿Hubo momentos en los que Copilot no te dio la solución correcta? ¿Cómo lo resolviste?**
Sí. En `delete` me sugirió borrar el nodo sin reconectar a sus hijos, y en la altura contaba distinto a como yo definía los niveles. Lo resolví dibujando el árbol en papel y probando con casos chicos en el menú.

**¿Consideras que usar Copilot te ayuda a aprender o puede limitar tu comprensión si se usa mal?**
Las dos. Ayuda si primero entiendes qué tiene que hacer el método y luego comparas; si solo aceptas lo que sugiere, terminas con código que no sabes explicar.

**¿Qué harías diferente la próxima vez para aprender más?**
Escribir yo primero la versión de cada método y usar Copilot solo para revisar o cuando me atore, además de hacer más pruebas con árboles chuecos o vacíos.
