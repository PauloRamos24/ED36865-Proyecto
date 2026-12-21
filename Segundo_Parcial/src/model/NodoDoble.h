#ifndef NODODOBLE_H
#define NODODOBLE_H

template <typename T>
class NodoDoble {
private:
    T dato;
    NodoDoble<T>* siguiente;
    NodoDoble<T>* anterior;
public:
    explicit NodoDoble(const T& dato) : dato(dato), siguiente(nullptr), anterior(nullptr) {}
    T getDato() const { return dato; }
    NodoDoble<T>* getSiguiente() const { return siguiente; }
    NodoDoble<T>* getAnterior() const { return anterior; }
    void setSiguiente(NodoDoble<T>* n) { siguiente = n; }
    void setAnterior(NodoDoble<T>* n) { anterior = n; }
};
#endif
