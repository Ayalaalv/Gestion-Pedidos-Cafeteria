# Gestión de Pedidos - Cafetería

Proyecto de Estructuras de Datos hecho en C++. Es un programa de consola para registrar
los productos de una cafetería y manejar sus pedidos.

## Cómo ejecutarlo
1. Abrir `Gestion Pedidos Cafeteria.slnx` en Visual Studio.
2. Presionar **Ctrl + F5**.

## Qué hace el programa
El menú principal tiene estas opciones:

1. **Menú de productos:** registrar, listar y consultar productos (código, nombre, categoría, precio y disponibilidad).
2. **Ordenamiento y búsqueda:** ordenar los productos por código, nombre o precio, y buscarlos con búsqueda secuencial o binaria.
3. **Registrar pedido:** se elige el producto, el cliente y la cantidad, y el programa calcula el total.
4. **Atención de pedidos:** ver los pedidos pendientes, cuál sigue y atenderlo.
5. **Consultas de pedidos:** ver todos los pedidos, solo los pendientes o los procesados, buscar uno por número, ver su estado y eliminar procesados.
6. **Historial:** ver las operaciones hechas, de la más reciente a la más antigua.
7. **Árbol de productos:** insertar, buscar y mostrar los productos con los recorridos inorden, preorden y postorden.

## Estructuras de datos que usé
- **Arreglo dinámico:** guarda los productos. Cuando se llena, se crea uno del doble de tamaño y se copian los datos.
- **Cola:** guarda los pedidos pendientes. Se atiende primero el que llegó primero (FIFO).
- **Lista enlazada:** guarda los pedidos ya entregados. Se pueden agregar, mostrar, buscar y eliminar.
- **Pila:** guarda el historial de operaciones. Se muestra primero la última operación (LIFO).
- **Árbol binario de búsqueda:** guarda los productos ordenados por código. El recorrido inorden los muestra de menor a mayor.

## Algoritmos
- **QuickSort** para ordenar los productos. El usuario elige si ordenar por código, nombre o precio.
- **Búsqueda secuencial:** revisa los productos uno por uno.
- **Búsqueda binaria:** antes de buscar, ordena los productos por el mismo criterio y luego va partiendo la lista a la mitad.
