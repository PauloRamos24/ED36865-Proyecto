#include "HashDocentes.h"

ListaDoble<ListaDoble<Docente*>*>* HashDocentes::crear(int capacidad) {
    ListaDoble<ListaDoble<Docente*>*>* tabla = new ListaDoble<ListaDoble<Docente*>*>();
    for (int i = 0; i < capacidad; ++i) {
        tabla->insertarFinal(new ListaDoble<Docente*>());
    }
    return tabla;
}

void HashDocentes::destruir(ListaDoble<ListaDoble<Docente*>*>* tabla, int) {
    if (!tabla) return;
    NodoDoble<ListaDoble<Docente*>*>* actual = tabla->getCabeza();
    while (actual) {
        delete actual->getDato();
        actual = actual->getSiguiente();
    }
    delete tabla;
}

HashDocentes::HashDocentes()
    : buckets(crear(CAPACIDAD_INICIAL)), capacidad(CAPACIDAD_INICIAL), cantidad(0) {}

HashDocentes::~HashDocentes() { destruir(buckets, capacidad); }

int HashDocentes::funcionHash(const std::string& cedula) const {
    int h = 0;
    for (char c : cedula) h = (h * 31 + static_cast<unsigned char>(c)) % capacidad;
    return h;
}

ListaDoble<Docente*>* HashDocentes::cubetaDe(const std::string& cedula) const {
    int idx = funcionHash(cedula);
    NodoDoble<ListaDoble<Docente*>*>* actual = buckets->getCabeza();
    for (int i = 0; i < idx && actual; ++i) {
        actual = actual->getSiguiente();
    }
    return actual ? actual->getDato() : nullptr;
}

bool HashDocentes::esPrimo(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

// Duplica la capacidad (siguiente primo) y redistribuye las referencias.
void HashDocentes::rehash() {
    ListaDoble<ListaDoble<Docente*>*>* anterior = buckets;
    int capacidadAnterior = capacidad;
    capacidad = capacidad * 2 + 1;
    while (!esPrimo(capacidad)) ++capacidad;
    buckets = crear(capacidad);

    NodoDoble<ListaDoble<Docente*>*>* nodoCubeta = anterior->getCabeza();
    while (nodoCubeta) {
        ListaDoble<Docente*>* cubeta = nodoCubeta->getDato();
        NodoDoble<Docente*>* nodoDocente = cubeta->getCabeza();
        while (nodoDocente) {
            cubetaDe(nodoDocente->getDato()->getCedula())->insertarFinal(nodoDocente->getDato());
            nodoDocente = nodoDocente->getSiguiente();
        }
        nodoCubeta = nodoCubeta->getSiguiente();
    }
    destruir(anterior, capacidadAnterior);
}

bool HashDocentes::insertar(Docente* docente) {
    if (!docente || buscar(docente->getCedula())) return false;
    if ((cantidad + 1) * 4 > capacidad * 3) rehash();        // factor de carga 0.75
    ListaDoble<Docente*>* cubeta = cubetaDe(docente->getCedula());
    if (cubeta) {
        cubeta->insertarFinal(docente);
        ++cantidad;
        return true;
    }
    return false;
}

Docente* HashDocentes::buscar(const std::string& cedula) const {
    ListaDoble<Docente*>* cubeta = cubetaDe(cedula);
    if (!cubeta) return nullptr;
    return Docente::porCedula(*cubeta, cedula);
}

bool HashDocentes::eliminar(const std::string& cedula) {
    Docente* d = buscar(cedula);
    if (!d) return false;
    ListaDoble<Docente*>* cubeta = cubetaDe(cedula);
    if (cubeta) {
        cubeta->eliminar(d);
        --cantidad;
        return true;
    }
    return false;
}

std::string HashDocentes::describirPosicion(const std::string& cedula) const {
    std::string texto = "[Hash] posicion " + std::to_string(funcionHash(cedula)) + " de " +
                        std::to_string(capacidad) + ": ";
    ListaDoble<Docente*>* cubeta = cubetaDe(cedula);
    if (cubeta) {
        for (NodoDoble<Docente*>* n = cubeta->getCabeza(); n; n = n->getSiguiente())
            texto += n->getDato()->getCedula() + " <-> ";
    }
    return texto + "null";
}
