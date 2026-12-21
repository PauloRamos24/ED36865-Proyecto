#ifndef BUSQUEDABINARIA_H
#define BUSQUEDABINARIA_H
#include "ArbolRojoNegro.h"
#include "ListaDoble.h"

// Lista dinamica temporal ordenada por (grupo, hora, NRC) + busqueda binaria usando ListaDoble.
class BusquedaBinaria {
public:
    static bool menor(Asignatura* a, Asignatura* b);
private:
    static int primeraPosicion(const ListaDoble<Asignatura*>& lista, int n, int grupo, int hora);
public:
    // grupo = 0 busca en los dos grupos. Llena "resultado" y devuelve cuantas hay.
    static int buscar(const ArbolRojoNegro& arbol, int hora, int grupo,
                      ListaDoble<Asignatura*>& resultado);
};
#endif
