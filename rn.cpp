// rn.cpp -- Pruebas del Arbol Rojo-Negro -- SIS210 S11
// Compilar: g++ -std=c++17 -Wall -Wextra rn.cpp -o rn && ./rn
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <cmath>
#include "rn.h"

int main() {
    // ---------- Actividad 1.1: Secuencia A ----------
    {
        ArbolRN<int,int> arbol;
        for (int k : {10, 20, 30, 15, 25})
            arbol.insertar(k, k);

        assert(arbol.raiz()->color == Color::NEGRO);          // P2
        assert(arbol.altura_negra(arbol.raiz()) == 2);        // bh = 2
        assert(arbol.buscar(15) != nullptr);
        std::cout << "Secuencia A: OK   " << arbol.texto() << "\n";
    }

    // ---------- Actividad 1.2: Secuencia B ----------
    {
        ArbolRN<int,int> arbol;
        for (int k : {7, 3, 18, 10, 22, 8, 11, 26})
            arbol.insertar(k, k);
        assert(arbol.valido());
        std::cout << "Secuencia B: OK   " << arbol.texto()
                  << "   bh=" << arbol.altura_negra(arbol.raiz()) << "\n";
    }

    // ---------- Actividad 2.1: casos de prueba obligatorios ----------
    // P1: insercion simple -- no viola propiedades
    ArbolRN<int,int> arbol;
    arbol.insertar(10, 10);
    assert(arbol.raiz()->color == Color::NEGRO);
    std::cout << "P1: OK\n";

    // P2: 10, 20, 30 (tio nulo = negro: Caso 3, rotacion simple)
    ArbolRN<int,int> a2;
    for (int k : {10, 20, 30}) a2.insertar(k, k);
    assert(a2.raiz()->clave == 20);                           // raiz debe ser 20
    assert(a2.altura_negra(a2.raiz()) == 1);                  // bh = 1
    std::cout << "P2: OK   " << a2.texto() << "\n";

    // P3: Caso 2+3 (LR) -- doble rotacion
    ArbolRN<int,int> a3;
    for (int k : {30, 10, 20}) a3.insertar(k, k);
    assert(a3.raiz()->clave == 20);                           // 20 sube
    assert(a3.raiz()->color == Color::NEGRO);
    std::cout << "P3: OK   " << a3.texto() << "\n";

    // P4: consistencia de altura negra tras 15 inserciones
    ArbolRN<int,int> a4;
    for (int k = 1; k <= 15; k++) a4.insertar(k, k);
    assert(a4.altura_negra(a4.raiz()) >= 0);                  // -1 = inconsistente
    assert(a4.raiz()->color == Color::NEGRO);
    std::cout << "P4: OK   bh=" << a4.altura_negra(a4.raiz())
              << "  " << a4.texto() << "\n";

    // ---------- Pruebas adicionales ----------
    // Actualizacion de clave repetida
    ArbolRN<int,int> a5;
    a5.insertar(5, 1); a5.insertar(5, 2);
    assert(a5.buscar(5)->valor == 2);

    // 10000 claves aleatorias: propiedades RN y cota h <= 2 log2(n+1)
    std::mt19937 gen(42);
    std::vector<int> v(10000);
    for (int i = 0; i < 10000; ++i) v[i] = i;
    std::shuffle(v.begin(), v.end(), gen);
    ArbolRN<int,int> a6;
    for (int k : v) a6.insertar(k, k);
    assert(a6.valido());
    assert(a6.altura() <= 2 * std::log2(10000 + 1));
    int previo = -1; bool ordenado = true; int cuenta = 0;
    a6.inorden([&](const int& k, const int&) { if (k <= previo) ordenado = false; previo = k; ++cuenta; });
    assert(ordenado && cuenta == 10000);
    std::cout << "Aleatorio n=10000: valido, altura=" << a6.altura() << "\n";

    std::cout << "Todos los tests pasaron!\n";
    return 0;
}
