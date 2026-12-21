#include "BusquedaBinaria.h"

bool BusquedaBinaria::menor(Asignatura* a, Asignatura* b) {
    FranjaHoraria fa = a->getFranja(), fb = b->getFranja();
    if (fa.getGrupoDias() != fb.getGrupoDias()) return fa.getGrupoDias() < fb.getGrupoDias();
    int ha = fa.getHoraInicio().getHora(), hb = fb.getHoraInicio().getHora();
    if (ha != hb) return ha < hb;
    return a->getNrc() < b->getNrc();
}

// Función auxiliar para obtener el nodo en un índice dado de la ListaDoble sin usar []
static NodoDoble<Asignatura*>* obtenerNodoEn(const ListaDoble<Asignatura*>& lista, int indice) {
    NodoDoble<Asignatura*>* actual = lista.getCabeza();
    for (int i = 0; i < indice && actual; ++i) {
        actual = actual->getSiguiente();
    }
    return actual;
}

// Ordenamiento MergeSort adaptado para ListaDoble sin arreglos estáticos ni new[]/delete[]
static void dividirLista(ListaDoble<Asignatura*>& origen, ListaDoble<Asignatura*>& izq, ListaDoble<Asignatura*>& der) {
    int n = origen.getCantidad();
    int mitad = n / 2;
    NodoDoble<Asignatura*>* nodo = origen.getCabeza();
    for (int i = 0; i < mitad && nodo; ++i) {
        izq.insertarFinal(nodo->getDato());
        nodo = nodo->getSiguiente();
    }
    while (nodo) {
        der.insertarFinal(nodo->getDato());
        nodo = nodo->getSiguiente();
    }
}

static void merge(ListaDoble<Asignatura*>& izq, ListaDoble<Asignatura*>& der, ListaDoble<Asignatura*>& resultado) {
    NodoDoble<Asignatura*>* ni = izq.getCabeza();
    NodoDoble<Asignatura*>* nd = der.getCabeza();
    while (ni && nd) {
        if (!BusquedaBinaria::menor(nd->getDato(), ni->getDato())) {
            resultado.insertarFinal(ni->getDato());
            ni = ni->getSiguiente();
        } else {
            resultado.insertarFinal(nd->getDato());
            nd = nd->getSiguiente();
        }
    }
    while (ni) {
        resultado.insertarFinal(ni->getDato());
        ni = ni->getSiguiente();
    }
    while (nd) {
        resultado.insertarFinal(nd->getDato());
        nd = nd->getSiguiente();
    }
}

static void ordenarLista(ListaDoble<Asignatura*>& lista) {
    if (lista.getCantidad() < 2) return;
    ListaDoble<Asignatura*> izq;
    ListaDoble<Asignatura*> der;
    dividirLista(lista, izq, der);
    ordenarLista(izq);
    ordenarLista(der);
    lista.vaciar();
    merge(izq, der, lista);
}

// Búsqueda binaria sobre la ListaDoble usando acceso secuencial controlado por índice o punteros
int BusquedaBinaria::primeraPosicion(const ListaDoble<Asignatura*>& lista, int n, int grupo, int hora) {
    int bajo = 0, alto = n;
    while (bajo < alto) {
        int mid = bajo + (alto - bajo) / 2;
        NodoDoble<Asignatura*>* nodoMid = obtenerNodoEn(lista, mid);
        if (!nodoMid) break;
        FranjaHoraria f = nodoMid->getDato()->getFranja();
        int g = f.getGrupoDias(), h = f.getHoraInicio().getHora();
        if (g < grupo || (g == grupo && h < hora)) bajo = mid + 1;
        else alto = mid;
    }
    return bajo;
}

int BusquedaBinaria::buscar(const ArbolRojoNegro& arbol, int hora, int grupo,
                            ListaDoble<Asignatura*>& resultado) {
    resultado.vaciar();
    ListaDoble<Asignatura*> todas;
    arbol.inorden(todas);
    int n = todas.getCantidad();
    if (n == 0) return 0;

    ordenarLista(todas);

    for (int g = 1; g <= FranjaHoraria::CANTIDAD_GRUPOS; ++g) {
        if (grupo != 0 && g != grupo) continue;
        int inicioPos = primeraPosicion(todas, n, g, hora);
        NodoDoble<Asignatura*>* nodoActual = obtenerNodoEn(todas, inicioPos);
        for (int k = inicioPos; k < n && nodoActual; ++k, nodoActual = nodoActual->getSiguiente()) {
            FranjaHoraria f = nodoActual->getDato()->getFranja();
            if (f.getGrupoDias() != g || f.getHoraInicio().getHora() != hora) break;
            resultado.insertarFinal(nodoActual->getDato());
        }
    }
    return resultado.getCantidad();
}
