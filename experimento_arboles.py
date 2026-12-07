# experimento_arboles.py -- Actividad 3: altura BST vs AVL vs Rojo-Negro -- SIS210 S11
import random
import math
from rn import ArbolRN          # Rojo-Negro (esta practica)

random.seed(42)                 # resultados reproducibles


# -- Arboles a comparar ------------------------------------------
class BST:
    """BST simple -- implementacion minima para medir altura (iterativo)."""
    def __init__(self):
        self.raiz = None            # nodo = [clave, izq, der]
        self._h = 0

    def insertar(self, k):
        nuevo, prof = [k, None, None], 1
        if self.raiz is None:
            self.raiz = nuevo
        else:
            n = self.raiz
            while True:
                prof += 1
                i = 1 if k < n[0] else 2
                if n[i] is None:
                    n[i] = nuevo
                    break
                n = n[i]
        if prof > self._h: self._h = prof

    def altura(self):
        return self._h              # altura en niveles


class AVL:
    """AVL -- version compacta de la practica S10 (insercion con rotaciones)."""
    class N:
        __slots__ = ("k", "izq", "der", "h")
        def __init__(self, k): self.k, self.izq, self.der, self.h = k, None, None, 1

    def __init__(self): self.raiz = None

    @staticmethod
    def _h(n): return n.h if n else 0

    def _act(self, n): n.h = 1 + max(self._h(n.izq), self._h(n.der))

    def _rot_der(self, y):
        x = y.izq; y.izq = x.der; x.der = y
        self._act(y); self._act(x); return x

    def _rot_izq(self, x):
        y = x.der; x.der = y.izq; y.izq = x
        self._act(x); self._act(y); return y

    def _ins(self, n, k):
        if n is None: return AVL.N(k)
        if k < n.k: n.izq = self._ins(n.izq, k)
        else:       n.der = self._ins(n.der, k)
        self._act(n)
        fb = self._h(n.izq) - self._h(n.der)
        if fb > 1:
            if k > n.izq.k: n.izq = self._rot_izq(n.izq)
            return self._rot_der(n)
        if fb < -1:
            if k < n.der.k: n.der = self._rot_der(n.der)
            return self._rot_izq(n)
        return n

    def insertar(self, k, v=None): self.raiz = self._ins(self.raiz, k)

    def altura(self): return self._h(self.raiz)


# -- Experimento -------------------------------------------------
def experimento(n):
    claves_rnd = random.sample(range(1, n * 10), n)
    claves_asc = list(range(1, n + 1))
    claves_desc = list(range(n, 0, -1))
    teorico_avl = round(1.44 * math.log2(n + 2), 1)
    teorico_rn = round(2 * math.log2(n + 1), 1)

    for escenario, claves in [("aleatorio", claves_rnd),
                              ("creciente", claves_asc),
                              ("decreciente", claves_desc)]:
        bst = BST(); avl = AVL(); rn = ArbolRN()
        for k in claves:
            bst.insertar(k); avl.insertar(k, k); rn.insertar(k, k)
        print(f"n={n:6d} {escenario:12s} | "
              f"BST={bst.altura():4d} AVL={avl.altura():3d} RN={rn.altura():3d} | "
              f"teorico AVL<={teorico_avl} RN<={teorico_rn}")


print("n        escenario    | BST  AVL  RN  | cotas teoricas")
print("-" * 65)
for n in [100, 500, 1000, 5000, 10000]:
    experimento(n)
