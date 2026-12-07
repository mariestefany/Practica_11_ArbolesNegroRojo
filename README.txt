Practica Semana 11 -- Arboles Rojo-Negro: Insercion y Fixup (SIS210)
Universidad Nacional del Altiplano -- Escuela Profesional de Ingenieria de Sistemas

Archivos
  rn.h                    Arbol Rojo-Negro generico en C++17 (rotaciones, fixup, altura negra)
  rn.cpp                  Pruebas: Secuencias A y B, casos P1-P4 y pruebas adicionales
  rn.py                   Arbol Rojo-Negro en Python 3.12 (misma logica que rn.h)
  experimento_arboles.py  Actividad 3: altura BST vs AVL vs Rojo-Negro
  siga_rn.py              Actividad 4: SIGA-RN con 10 estudiantes UNAP

Ejecucion (Google Colab; subir los archivos a /content o clonar el repositorio)
  C++:     !g++ -std=c++17 -Wall -Wextra rn.cpp -o rn
           !./rn
  Python:  !python3 experimento_arboles.py
           !python3 siga_rn.py

Verificacion extra (opcional)
  !g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined rn.cpp -o rn && ./rn

Salida esperada de ./rn: ... "Todos los tests pasaron!"
Nota: los tiempos de siga_rn.py (ns) cambian en cada ejecucion.
