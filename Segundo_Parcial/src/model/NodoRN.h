#ifndef NODORN_H
#define NODORN_H
#include "Asignatura.h"

class NodoRN {
private:
    Asignatura* asignatura;    // la libera el arbol, no el nodo
    NodoRN* izquierda;
    NodoRN* derecha;
    NodoRN* padre;
    bool rojo;
public:
    explicit NodoRN(Asignatura* a)
        : asignatura(a), izquierda(nullptr), derecha(nullptr), padre(nullptr), rojo(false) {}
    Asignatura* getAsignatura() const { return asignatura; }
    NodoRN* getIzquierda() const { return izquierda; }
    NodoRN* getDerecha() const { return derecha; }
    NodoRN* getPadre() const { return padre; }
    bool esRojo() const { return rojo; }
    void setIzquierda(NodoRN* n) { izquierda = n; }
    void setDerecha(NodoRN* n) { derecha = n; }
    void setPadre(NodoRN* n) { padre = n; }
    void setRojo(bool r) { rojo = r; }
};
#endif
