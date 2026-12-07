# rn.py -- Arbol Rojo-Negro en Python 3.12 -- SIS210 S11
# Misma logica que rn.h (C++17). Hojas = None (nil, cuenta como NEGRO).

ROJO, NEGRO = "R", "N"


class NodoRN:
    __slots__ = ("clave", "valor", "color", "padre", "izq", "der")

    def __init__(self, clave, valor):
        self.clave, self.valor = clave, valor
        self.color = ROJO                  # todo nodo nuevo nace ROJO
        self.padre = self.izq = self.der = None


class ArbolRN:
    def __init__(self):
        self.raiz = None
        self.eventos = []                  # casos aplicados en la ultima insercion

    # ---------- rotaciones ----------
    def _rotar_izquierda(self, x):         # x->der sube, x baja a su izq
        y = x.der
        x.der = y.izq
        if y.izq: y.izq.padre = x
        y.padre = x.padre
        if x.padre is None:        self.raiz = y
        elif x is x.padre.izq:     x.padre.izq = y
        else:                      x.padre.der = y
        y.izq, x.padre = x, y

    def _rotar_derecha(self, x):           # x->izq sube, x baja a su der
        y = x.izq
        x.izq = y.der
        if y.der: y.der.padre = x
        y.padre = x.padre
        if x.padre is None:        self.raiz = y
        elif x is x.padre.der:     x.padre.der = y
        else:                      x.padre.izq = y
        y.der, x.padre = x, y

    # ---------- insercion ----------
    def insertar(self, clave, valor):
        self.eventos = []
        padre, cur = None, self.raiz
        while cur:
            padre = cur
            if clave < cur.clave:   cur = cur.izq
            elif clave > cur.clave: cur = cur.der
            else:
                cur.valor = valor           # clave repetida: solo actualiza
                return
        z = NodoRN(clave, valor)
        z.padre = padre
        if padre is None:        self.raiz = z
        elif clave < padre.clave: padre.izq = z
        else:                     padre.der = z
        self._insertar_fixup(z)

    def _insertar_fixup(self, z):
        while z.padre and z.padre.color == ROJO:
            p, g = z.padre, z.padre.padre
            izquierda = p is g.izq
            tio = g.der if izquierda else g.izq
            if tio and tio.color == ROJO:                    # Caso 1
                p.color = tio.color = NEGRO
                g.color = ROJO
                self.eventos.append(f"Caso 1 (recolorear; sube {g.clave})")
                z = g
                continue
            if izquierda:
                if z is p.der:                               # Caso 2 (LR)
                    z = p
                    self._rotar_izquierda(z)
                    p = z.padre
                    self.eventos.append(f"Caso 2 (rotar izquierda en {z.clave})")
                p.color, g.color = NEGRO, ROJO               # Caso 3 (LL)
                self._rotar_derecha(g)
                self.eventos.append(f"Caso 3 (rotar derecha en {g.clave})")
            else:
                if z is p.izq:                               # Caso 2 (RL)
                    z = p
                    self._rotar_derecha(z)
                    p = z.padre
                    self.eventos.append(f"Caso 2 (rotar derecha en {z.clave})")
                p.color, g.color = NEGRO, ROJO               # Caso 3 (RR)
                self._rotar_izquierda(g)
                self.eventos.append(f"Caso 3 (rotar izquierda en {g.clave})")
        self.raiz.color = NEGRO                              # Propiedad 2

    # ---------- consultas ----------
    def buscar(self, clave):
        n = self.raiz
        while n:
            if clave < n.clave:   n = n.izq
            elif clave > n.clave: n = n.der
            else:                 return n
        return None

    def altura(self):
        """Altura en niveles (arbol vacio = 0). Iterativa: sin limite de recursion."""
        if not self.raiz: return 0
        nivel, h = [self.raiz], 0
        while nivel:
            h += 1
            nivel = [h_ for n in nivel for h_ in (n.izq, n.der) if h_]
        return h

    def altura_negra(self, n="raiz"):
        """bh(n): nodos negros de n a una hoja (n cuenta, nil no). -1 si inconsistente."""
        if n == "raiz": n = self.raiz
        if n is None: return 0
        a, b = self.altura_negra(n.izq), self.altura_negra(n.der)
        if a < 0 or b < 0 or a != b: return -1
        return a + (1 if n.color == NEGRO else 0)

    def valido(self):
        def sin_rojo_rojo(n):
            if n is None: return True
            if n.color == ROJO and any(h and h.color == ROJO for h in (n.izq, n.der)):
                return False
            return sin_rojo_rojo(n.izq) and sin_rojo_rojo(n.der)
        return ((self.raiz is None or self.raiz.color == NEGRO)
                and sin_rojo_rojo(self.raiz) and self.altura_negra() >= 0)

    def inorden(self, f):
        """Recorrido inorden: llama f(clave, valor) en orden creciente de clave."""
        pila, n = [], self.raiz
        while pila or n:
            while n:
                pila.append(n); n = n.izq
            n = pila.pop()
            f(n.clave, n.valor)
            n = n.der

    def texto(self):
        def t(n):
            s = f"{n.clave}{n.color}"
            if n.izq or n.der:
                s += "(" + (t(n.izq) if n.izq else "") + "," + (t(n.der) if n.der else "") + ")"
            return s
        return t(self.raiz) if self.raiz else ""


if __name__ == "__main__":
    a = ArbolRN()
    for k in (10, 20, 30, 15, 25): a.insertar(k, k)
    assert a.raiz.clave == 20 and a.raiz.color == NEGRO and a.altura_negra() == 2
    print("Secuencia A:", a.texto())
    b = ArbolRN()
    for k in (7, 3, 18, 10, 22, 8, 11, 26): b.insertar(k, k)
    assert b.valido()
    print("Secuencia B:", b.texto())
