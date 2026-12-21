#include "Docente.h"
#include <iostream>

Docente::Docente(const std::string& cedula, const std::string& nombre, const std::string& apellido)
    : Persona(cedula, nombre, apellido) {}

const ListaDoble<Asignatura*>& Docente::getAsignaturas() const { return asignaturas; }
int Docente::getCantidadAsignaturas() const { return asignaturas.getCantidad(); }

Asignatura* Docente::obtenerAsignatura(int posicion) const {
    NodoDoble<Asignatura*>* n = asignaturas.getCabeza();
    for (int i = 0; i < posicion && n; ++i) n = n->getSiguiente();
    return (n && posicion >= 0) ? n->getDato() : nullptr;
}

Asignatura* Docente::buscarAsignatura(int nrc) const {
    for (NodoDoble<Asignatura*>* n = asignaturas.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->getNrc() == nrc) return n->getDato();
    return nullptr;
}

bool Docente::tieneNrc(int nrc) const { return buscarAsignatura(nrc) != nullptr; }
bool Docente::puedeAgregarAsignatura() const { return getCantidadAsignaturas() < MAX_ASIGNATURAS; }

Asignatura* Docente::asignaturaEnConflicto(const FranjaHoraria& franja, int nrcIgnorado) const {
    for (NodoDoble<Asignatura*>* n = asignaturas.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->getNrc() != nrcIgnorado && n->getDato()->getFranja().seSolapaCon(franja))
            return n->getDato();
    return nullptr;
}

bool Docente::franjaLibre(const FranjaHoraria& franja, int nrcIgnorado) const {
    return asignaturaEnConflicto(franja, nrcIgnorado) == nullptr;
}

bool Docente::agregarAsignatura(Asignatura* a) {
    if (!a || !puedeAgregarAsignatura() || tieneNrc(a->getNrc()) || !franjaLibre(a->getFranja()))
        return false;
    asignaturas.insertarFinal(a);
    return true;
}

bool Docente::desvincular(int nrc) {
    Asignatura* a = buscarAsignatura(nrc);
    return a && asignaturas.eliminar(a);
}

void Docente::mostrarAsignaturas() const {
    if (asignaturas.estaVacia()) std::cout << "   (sin asignaturas vinculadas)\n";
    int numero = 1;
    for (NodoDoble<Asignatura*>* n = asignaturas.getCabeza(); n; n = n->getSiguiente(), ++numero) {
        Asignatura* a = n->getDato();
        std::cout << "   " << numero << ". [" << a->getNrc() << "] " << a->getNombre()
                  << "  |  " << a->getFranja().aTexto() << "\n";
    }
}

void Docente::mostrar() const {
    std::cout << "Cedula:  " << getCedula() << "\nNombre:  " << nombreCompleto()
              << "\nAsignaturas (" << getCantidadAsignaturas() << "/" << MAX_ASIGNATURAS << "):\n";
    mostrarAsignaturas();
}

Docente* Docente::queDicta(const ListaDoble<Docente*>& docentes, int nrc) {
    for (NodoDoble<Docente*>* n = docentes.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->tieneNrc(nrc)) return n->getDato();
    return nullptr;
}

Docente* Docente::porCedula(const ListaDoble<Docente*>& docentes, const std::string& cedula) {
    for (NodoDoble<Docente*>* n = docentes.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->getCedula() == cedula) return n->getDato();
    return nullptr;
}
