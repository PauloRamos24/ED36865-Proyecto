#ifndef HASHDOCENTES_H
#define HASHDOCENTES_H
#include "Docente.h"
#include "ListaDoble.h"
#include <string>

// Cedula -> Docente*. Bloque dinamico de cubetas usando ListaDoble; colisiones con ListaDoble.
// Solo guarda referencias: nunca borra docentes.
class HashDocentes {
public:
    static const int CAPACIDAD_INICIAL = 11;
private:
    ListaDoble<ListaDoble<Docente*>*>* buckets;
    int capacidad;
    int cantidad;

    static ListaDoble<ListaDoble<Docente*>*>* crear(int capacidad);
    static void destruir(ListaDoble<ListaDoble<Docente*>*>* tabla, int capacidad);
    static bool esPrimo(int n);
    void rehash();
    ListaDoble<Docente*>* cubetaDe(const std::string& cedula) const;
public:
    HashDocentes();
    ~HashDocentes();
    HashDocentes(const HashDocentes&) = delete;
    HashDocentes& operator=(const HashDocentes&) = delete;

    int funcionHash(const std::string& cedula) const;
    bool insertar(Docente* docente);
    Docente* buscar(const std::string& cedula) const;
    bool eliminar(const std::string& cedula);
    int getCapacidad() const { return capacidad; }
    int getCantidad() const { return cantidad; }
    std::string describirPosicion(const std::string& cedula) const;
};
#endif
