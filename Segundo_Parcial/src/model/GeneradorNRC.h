#ifndef GENERADORNRC_H
#define GENERADORNRC_H
#include "ArbolRojoNegro.h"
#include "ListaDoble.h"

// NRC secuenciales desde 10001; los liberados se reutilizan (primero el menor).
class GeneradorNRC {
public:
    static const int INICIAL = 10001;
private:
    int siguiente;
    ListaDoble<int> libres;                  // ascendente y sin repetidos
    void insertarOrdenado(int nrc);
public:
    GeneradorNRC() : siguiente(INICIAL) {}
    int generar(const ArbolRojoNegro& arbol);
    bool liberar(int nrc, const ArbolRojoNegro& arbol);
    int getSiguiente() const { return siguiente; }
    const ListaDoble<int>& getLibres() const { return libres; }
    void restaurarSiguiente(int valor);      // al cargar de disco
};
#endif
