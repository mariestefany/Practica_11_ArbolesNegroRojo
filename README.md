# Práctica Semana 11: Árboles Rojo-Negro, inserción y fixup

**Universidad Nacional del Altiplano**: Facultad de Ingeniería Mecánica, Eléctrica, Electrónica y Sistemas
**Escuela Profesional de Ingeniería de Sistemas**: Algoritmos y Estructuras de Datos (SIS210), 2026-II
**Docente:** Dr. Aldo Hernán Zanabria Gálvez

**Estudiantes:** Stefany Marie Pampa Yucra, Mehry Estefany Quispe Zela y Angheli Luana Cuevas Yucra

## Descripción

Implementación de un árbol Rojo-Negro (inserción con rotaciones y fixup, búsqueda y altura negra) en C++17 y Python 3.12, con un experimento que compara su altura frente a BST y AVL, y una aplicación real (SIGA-RN) para matricular estudiantes de la UNAP.

## Contenido

| Archivo | Actividad | Descripción |
|---|---|---|
| `rn.h` | 2 | Árbol Rojo-Negro genérico `ArbolRN<K,V>` en C++17 con `std::unique_ptr`: `rotar_derecha`, `rotar_izquierda`, `insertar_fixup` (Casos 1, 2, 3 y simétricos), `altura_negra`, `insertar` y `buscar`. |
| `rn.cpp` | 1 y 2 | Pruebas: Secuencias A y B, casos P1 a P4 y pruebas adicionales (10 000 claves aleatorias). |
| `rn.py` | 3 y 4 | Versión en Python con la misma lógica que `rn.h`. |
| `experimento_arboles.py` | 3 | Compara la altura de BST, AVL y Rojo-Negro con claves aleatorias, crecientes y decrecientes. |
| `siga_rn.py` | 4 | Clase `SIGA_RN`: matrícula, búsqueda con tiempo en ns y listado ordenado por código (recorrido inorden). |

## Requisitos

- `g++` con soporte C++17
- Python 3.12 o superior (solo biblioteca estándar)

## Ejecución en Google Colab

Sube los archivos (o clona el repositorio) y ejecuta:

```bash
# C++: pruebas del árbol
!g++ -std=c++17 -Wall -Wextra rn.cpp -o rn
!./rn

# Python: experimento y SIGA-RN
!python3 experimento_arboles.py
!python3 siga_rn.py
```

Verificación opcional de memoria y comportamiento indefinido:

```bash
!g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined rn.cpp -o rn && ./rn
```

## Salida esperada de `./rn`

```text
Secuencia A: OK   20N(10N(,15R),30N(25R,))
Secuencia B: OK   7N(3N,18R(10N(8R,11R),22N(,26R)))   bh=2
P1: OK
P2: OK   20N(10R,30R)
P3: OK   20N(10R,30R)
P4: OK   bh=3  4N(2N(1N,3N),8R(6N(5N,7N),10N(9N,12R(11N,14N(13R,15R)))))
Aleatorio n=10000: valido, altura=16
Todos los tests pasaron!
```

La notación `20N(10R,30R)` significa: nodo 20 negro (N) con hijo izquierdo 10 rojo (R) e hijo derecho 30 rojo (R).

## Resultados principales

- Con `n = 10 000` y claves crecientes: **BST = 10 000**, **AVL = 14** y **Rojo-Negro = 24** niveles. El BST se degenera en una lista; AVL y Rojo-Negro siguen siendo logarítmicos.
- Todas las alturas respetan las cotas teóricas: AVL ≤ 1.44·log₂(n+2) y Rojo-Negro ≤ 2·log₂(n+1).
- SIGA-RN con 10 estudiantes: altura 4 y búsquedas del orden de microsegundos (los tiempos cambian en cada ejecución).

## Notas

- La altura negra cuenta el propio nodo (las hojas `nil` valen 0), como exigen los `assert` de la guía.
- Los `assert` de `rn.cpp` requieren compilar sin `-DNDEBUG`.
- El experimento usa `random.seed(42)` para que los resultados aleatorios sean reproducibles.
