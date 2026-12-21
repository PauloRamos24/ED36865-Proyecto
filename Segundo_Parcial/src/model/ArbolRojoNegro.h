#ifndef ARBOLROJONEGRO_H
#define ARBOLROJONEGRO_H
#include "NodoRN.h"
#include "ListaDoble.h"
#include <string>

class LienzoASCII;

// Indice de asignaturas por NRC. Propiedades que mantiene:
//   1. Cada nodo es rojo o negro.
//   2. La raiz es negra.
//   3. Las hojas (el centinela "nulo") son negras.
//   4. Un nodo rojo no puede tener hijos rojos.
//   5. Todos los caminos de un nodo a sus hojas tienen la misma cantidad de nodos negros.
class ArbolRojoNegro {
private:
    NodoRN* nulo;     // centinela: hace de hoja negra
    NodoRN* raiz;
    int cantidad;

    ArbolRojoNegro(const ArbolRojoNegro&);              // no se permite copiar
    ArbolRojoNegro& operator=(const ArbolRojoNegro&);

    NodoRN* buscarNodo(int nrc) const;
    NodoRN* minimo(NodoRN* nodo) const;
    void rotarIzquierda(NodoRN* x);
    void rotarDerecha(NodoRN* x);
    void corregirInsercion(NodoRN* z);
    void transplantar(NodoRN* viejo, NodoRN* nuevo);
    void corregirEliminacion(NodoRN* x);
    void liberar(NodoRN* nodo);
    int alturaNegra(NodoRN* nodo, const int* min, const int* max) const;
    std::string etiquetaNodo(const NodoRN* nodo) const;
    int dibujarNodo(NodoRN* nodo, int x, int y, int separacion, LienzoASCII& lienzo, int& raizX) const;
public:
    ArbolRojoNegro();
    ~ArbolRojoNegro();

    void inordenDesde(NodoRN* nodo, ListaDoble<Asignatura*>& salida) const;
public:
    // El arbol es DUENO de las asignaturas. false si el NRC ya existe (no toma posesion).
    bool insertar(Asignatura* asignatura);
    Asignatura* buscar(int nrc) const;          // nullptr si no existe
    bool eliminar(int nrc);                                    // tambien libera la asignatura
    int getCantidad() const { return cantidad; }
    void inorden(ListaDoble<Asignatura*>& salida) const;       // referencias ordenadas por NRC
    bool esValido() const;                                     // comprueba las propiedades (pruebas)
    void dibujar(LienzoASCII& lienzo) const;                   // grafico jerarquico en ASCII
};
#endif
