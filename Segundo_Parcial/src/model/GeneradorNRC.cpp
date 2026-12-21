#include "GeneradorNRC.h"

int GeneradorNRC::generar(const ArbolRojoNegro& arbol) {
    while (!libres.estaVacia()) {
        int nrc = libres.extraerFrente();
        if (!arbol.buscar(nrc)) return nrc;
    }
    while (arbol.buscar(siguiente)) ++siguiente;
    return siguiente++;
}

void GeneradorNRC::insertarOrdenado(int nrc) {
    NodoDoble<int>* n = libres.getCabeza();
    while (n && n->getDato() < nrc) n = n->getSiguiente();
    if (n && n->getDato() == nrc) return;
    libres.insertarAntes(n, nrc);
}

// Solo se reutilizan NRC que este generador pudo haber entregado.
bool GeneradorNRC::liberar(int nrc, const ArbolRojoNegro& arbol) {
    if (nrc < INICIAL || nrc >= siguiente || arbol.buscar(nrc)) return false;
    insertarOrdenado(nrc);
    return true;
}

void GeneradorNRC::restaurarSiguiente(int valor) {
    if (valor > siguiente) siguiente = valor;
}
