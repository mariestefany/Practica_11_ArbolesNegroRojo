// rn.h -- Arbol Rojo-Negro generico -- SIS210 S11
#pragma once
#include <memory>
#include <cassert>
#include <functional>
#include <sstream>
#include <string>
#include <utility>

enum class Color { ROJO, NEGRO };

template<typename K, typename V>
struct NodoRN {
    K clave;  V valor;
    Color color { Color::ROJO };
    NodoRN* padre { nullptr };
    std::unique_ptr<NodoRN<K,V>> izq, der;
    NodoRN(K k, V v): clave{std::move(k)}, valor{std::move(v)} {}
};

template<typename K, typename V>
class ArbolRN {
    using Nodo = NodoRN<K,V>;
    using PtrN = std::unique_ptr<Nodo>;

    PtrN raiz_;

    // Devuelve el unique_ptr que es dueno de n (raiz_ o el hijo del padre)
    PtrN& enlace(Nodo* n) {
        if (!n->padre) return raiz_;
        return (n->padre->izq.get() == n) ? n->padre->izq : n->padre->der;
    }

    // TODO 1 -- rotar_derecha(Nodo* x)
    //   Precondicion: x->izq != nullptr
    //   x->izq sube, x baja a su der
    void rotar_derecha(Nodo* x) {
        assert(x && x->izq);
        PtrN& slot = enlace(x);          // quien es dueno de x
        PtrN xp = std::move(slot);       // tomamos x
        PtrN yp = std::move(xp->izq);    // y = x->izq
        Nodo* y = yp.get();

        xp->izq = std::move(y->der);     // subarbol beta pasa a ser hijo izq de x
        if (xp->izq) xp->izq->padre = xp.get();

        y->padre  = xp->padre;           // y ocupa el lugar de x
        xp->padre = y;
        y->der    = std::move(xp);       // x baja a la derecha de y
        slot      = std::move(yp);       // el antiguo dueno de x ahora posee y
    }

    // TODO 2 -- rotar_izquierda(Nodo* x)
    //   x->der sube, x baja a su izq
    void rotar_izquierda(Nodo* x) {
        assert(x && x->der);
        PtrN& slot = enlace(x);
        PtrN xp = std::move(slot);
        PtrN yp = std::move(xp->der);    // y = x->der
        Nodo* y = yp.get();

        xp->der = std::move(y->izq);     // subarbol beta pasa a ser hijo der de x
        if (xp->der) xp->der->padre = xp.get();

        y->padre  = xp->padre;
        xp->padre = y;
        y->izq    = std::move(xp);       // x baja a la izquierda de y
        slot      = std::move(yp);
    }

    // TODO 3 -- insertar_fixup(Nodo* z)
    //   Restaura propiedades RN tras insertar z (ROJO). Casos 1, 2, 3 y simetricos
    void insertar_fixup(Nodo* z) {
        while (z->padre && z->padre->color == Color::ROJO) {
            Nodo* p = z->padre;
            Nodo* g = p->padre;          // existe: un padre rojo nunca es la raiz
            if (p == g->izq.get()) {
                Nodo* tio = g->der.get();
                if (tio && tio->color == Color::ROJO) {      // Caso 1: tio ROJO
                    p->color   = Color::NEGRO;
                    tio->color = Color::NEGRO;
                    g->color   = Color::ROJO;
                    z = g;                                    // sube el problema
                } else {
                    if (z == p->der.get()) {                  // Caso 2: triangulo (LR)
                        z = p;
                        rotar_izquierda(z);
                        p = z->padre;
                    }
                    p->color = Color::NEGRO;                  // Caso 3: linea (LL)
                    g->color = Color::ROJO;
                    rotar_derecha(g);
                }
            } else {                                          // simetrico
                Nodo* tio = g->izq.get();
                if (tio && tio->color == Color::ROJO) {      // Caso 1
                    p->color   = Color::NEGRO;
                    tio->color = Color::NEGRO;
                    g->color   = Color::ROJO;
                    z = g;
                } else {
                    if (z == p->izq.get()) {                  // Caso 2: triangulo (RL)
                        z = p;
                        rotar_derecha(z);
                        p = z->padre;
                    }
                    p->color = Color::NEGRO;                  // Caso 3: linea (RR)
                    g->color = Color::ROJO;
                    rotar_izquierda(g);
                }
            }
        }
        raiz_->color = Color::NEGRO;                          // Propiedad 2
    }

    // TODO 4 -- altura_negra_impl(Nodo* n)
    //   bh(n): nodos NEGROS de n hasta una hoja (nullptr no cuenta; n si cuenta)
    //   Retorna -1 si hay inconsistencia (arbol invalido)
    int altura_negra_impl(Nodo* n) const {
        if (!n) return 0;
        int bh_izq = altura_negra_impl(n->izq.get());
        int bh_der = altura_negra_impl(n->der.get());
        if (bh_izq < 0 || bh_der < 0 || bh_izq != bh_der) return -1;
        return bh_izq + (n->color == Color::NEGRO ? 1 : 0);
    }

    bool sin_rojo_rojo(const Nodo* n) const {
        if (!n) return true;
        if (n->color == Color::ROJO &&
            ((n->izq && n->izq->color == Color::ROJO) ||
             (n->der && n->der->color == Color::ROJO))) return false;
        return sin_rojo_rojo(n->izq.get()) && sin_rojo_rojo(n->der.get());
    }

    int altura_impl(const Nodo* n) const {
        if (!n) return 0;
        int a = altura_impl(n->izq.get()), b = altura_impl(n->der.get());
        return 1 + (a > b ? a : b);
    }

    void inorden_impl(const Nodo* n, const std::function<void(const K&, const V&)>& f) const {
        if (!n) return;
        inorden_impl(n->izq.get(), f);
        f(n->clave, n->valor);
        inorden_impl(n->der.get(), f);
    }

    void texto_impl(const Nodo* n, std::ostringstream& os) const {
        os << n->clave << (n->color == Color::ROJO ? 'R' : 'N');
        if (n->izq || n->der) {
            os << '(';
            if (n->izq) texto_impl(n->izq.get(), os);
            os << ',';
            if (n->der) texto_impl(n->der.get(), os);
            os << ')';
        }
    }

public:
    // insercion BST + fixup (si la clave existe, solo actualiza el valor)
    void insertar(K clave, V valor) {
        Nodo* padre = nullptr;
        Nodo* cur = raiz_.get();
        while (cur) {
            padre = cur;
            if (clave < cur->clave)      cur = cur->izq.get();
            else if (cur->clave < clave) cur = cur->der.get();
            else { cur->valor = std::move(valor); return; }
        }
        auto nuevo = std::make_unique<Nodo>(std::move(clave), std::move(valor));
        Nodo* z = nuevo.get();
        z->padre = padre;
        if (!padre)                      raiz_ = std::move(nuevo);
        else if (z->clave < padre->clave) padre->izq = std::move(nuevo);
        else                              padre->der = std::move(nuevo);
        insertar_fixup(z);
    }

    // busqueda BST estandar
    Nodo* buscar(const K& k) const {
        Nodo* n = raiz_.get();
        while (n) {
            if (k < n->clave)      n = n->izq.get();
            else if (n->clave < k) n = n->der.get();
            else return n;
        }
        return nullptr;
    }

    Nodo* raiz() const { return raiz_.get(); }
    int   altura_negra(Nodo* n) const { return altura_negra_impl(n); }

    // utilidades adicionales (verificacion y depuracion)
    int  altura() const { return altura_impl(raiz_.get()); }      // altura en niveles
    bool valido() const {
        return (!raiz_ || raiz_->color == Color::NEGRO)
            && sin_rojo_rojo(raiz_.get())
            && altura_negra_impl(raiz_.get()) >= 0;
    }
    void inorden(const std::function<void(const K&, const V&)>& f) const { inorden_impl(raiz_.get(), f); }
    std::string texto() const {                                    // ej: 20N(10N,30N)
        std::ostringstream os;
        if (raiz_) texto_impl(raiz_.get(), os);
        return os.str();
    }
};
