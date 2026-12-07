# siga_rn.py -- Actividad 4: SIGA-RN, matricula de estudiantes UNAP -- SIS210 S11
from dataclasses import dataclass
import time
from rn import ArbolRN   # implementacion de esta practica


@dataclass
class EstudianteUNAP:
    codigo: str          # PU-XXXXXXXXX
    nombres: str
    escuela: str
    ciclo: int
    promedio: float


class SIGA_RN:
    def __init__(self):
        self.arbol = ArbolRN()

    def matricular(self, est: EstudianteUNAP):
        self.arbol.insertar(est.codigo, est)

    def buscar(self, codigo: str):
        t0 = time.perf_counter_ns()
        nodo = self.arbol.buscar(codigo)
        t1 = time.perf_counter_ns()
        print(f"Busqueda '{codigo}': {t1 - t0} ns, "
              f"altura arbol = {self.arbol.altura()}")
        return nodo.valor if nodo else None

    def listar_ordenado(self):
        """Recorrido inorden -> lista ordenada por codigo"""
        resultado = []
        self.arbol.inorden(lambda k, v: resultado.append(v))
        return resultado


# -- Prueba con 10 estudiantes UNAP ------------------------------
siga = SIGA_RN()
estudiantes = [
    EstudianteUNAP("PU-20200101", "Mamani Quispe, J.", "Sistemas", 5, 14.2),
    EstudianteUNAP("PU-20200387", "Huanca Apaza, L.", "Sistemas", 5, 13.8),
    EstudianteUNAP("PU-20210045", "Ccopa Flores, M.", "IACD", 3, 15.1),
    EstudianteUNAP("PU-20210312", "Ticona Condori, R.", "Sistemas", 3, 12.9),
    EstudianteUNAP("PU-20220089", "Cutipa Larico, A.", "IACD", 1, 16.0),
    EstudianteUNAP("PU-20220154", "Pari Calisaya, Y.", "Sistemas", 1, 11.5),
    EstudianteUNAP("PU-20180023", "Coyla Mamani, H.", "Sistemas", 9, 15.7),
    EstudianteUNAP("PU-20190278", "Quispe Tito, B.", "IACD", 7, 14.8),
    EstudianteUNAP("PU-20230012", "Apaza Cruz, N.", "Sistemas", 1, 13.3),
    EstudianteUNAP("PU-20230198", "Larico Huanca, C.", "Sistemas", 1, 12.1),
]
for e in estudiantes:
    siga.matricular(e)

siga.buscar("PU-20200387")
siga.buscar("PU-20230198")
print("Lista ordenada:")
for e in siga.listar_ordenado():
    print(f"  {e.codigo} | {e.nombres} | ciclo {e.ciclo}")
