#ifndef LISTADOBLE_H
#define LISTADOBLE_H
#include "NodoDoble.h"

// Unica lista del proyecto. Es duena de sus nodos, NO de lo que apunta "dato".
// Solo el propietario de los objetos llama a limpiarConObjetos().
template <typename T>
class ListaDoble {
private:
    NodoDoble<T>* cabeza;
    NodoDoble<T>* cola;
    int cantidad;
public:
    ListaDoble() : cabeza(nullptr), cola(nullptr), cantidad(0) {}
    ~ListaDoble() { vaciar(); }
    ListaDoble(const ListaDoble&) = delete;
    ListaDoble& operator=(const ListaDoble&) = delete;

    NodoDoble<T>* getCabeza() const { return cabeza; }
    NodoDoble<T>* getCola() const { return cola; }
    int getCantidad() const { return cantidad; }
    bool estaVacia() const { return cantidad == 0; }

    // Inserta antes de "posicion"; con nullptr inserta al final.
    void insertarAntes(NodoDoble<T>* posicion, const T& dato) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(dato);
        NodoDoble<T>* previo = posicion ? posicion->getAnterior() : cola;
        nuevo->setAnterior(previo);
        nuevo->setSiguiente(posicion);
        if (previo) previo->setSiguiente(nuevo); else cabeza = nuevo;
        if (posicion) posicion->setAnterior(nuevo); else cola = nuevo;
        ++cantidad;
    }
    void insertarInicio(const T& dato) { insertarAntes(cabeza, dato); }
    void insertarFinal(const T& dato) { insertarAntes(nullptr, dato); }

    void eliminarNodo(NodoDoble<T>* n) {
        if (!n) return;
        if (n->getAnterior()) n->getAnterior()->setSiguiente(n->getSiguiente());
        else cabeza = n->getSiguiente();
        if (n->getSiguiente()) n->getSiguiente()->setAnterior(n->getAnterior());
        else cola = n->getAnterior();
        delete n;
        --cantidad;
    }
    NodoDoble<T>* buscarNodo(const T& dato) const {
        NodoDoble<T>* n = cabeza;
        while (n && !(n->getDato() == dato)) n = n->getSiguiente();
        return n;
    }
    bool contiene(const T& dato) const { return buscarNodo(dato) != nullptr; }
    bool eliminar(const T& dato) {
        NodoDoble<T>* n = buscarNodo(dato);
        eliminarNodo(n);
        return n != nullptr;
    }
    // Saca el primero (uso como cola FIFO). La lista no debe estar vacia.
    T extraerFrente() {
        T dato = cabeza->getDato();
        eliminarNodo(cabeza);
        return dato;
    }
    void vaciar() { while (cabeza) eliminarNodo(cabeza); }
    void limpiarConObjetos() {
        while (cabeza) delete extraerFrente();
    }
};
#endif
