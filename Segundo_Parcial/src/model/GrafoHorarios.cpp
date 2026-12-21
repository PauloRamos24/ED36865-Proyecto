#include "GrafoHorarios.h"
#include "../util/LienzoASCII.h"

GrafoHorarios::GrafoHorarios() {
    for (int g = 1; g <= FranjaHoraria::CANTIDAD_GRUPOS; ++g)
        for (int n = 1; n <= FranjaHoraria::CANTIDAD; ++n)
            horarios.insertarFinal(new NodoGrafo(FranjaHoraria::predefinida(g, n).aTexto(), nullptr));
}

GrafoHorarios::~GrafoHorarios() {
    docentes.limpiarConObjetos();
    horarios.limpiarConObjetos();
}

NodoGrafo* GrafoHorarios::horario(int grupo, int numero) const {
    NodoDoble<NodoGrafo*>* n = horarios.getCabeza();
    for (int i = (grupo - 1) * FranjaHoraria::CANTIDAD + numero - 1; i > 0; --i) n = n->getSiguiente();
    return n->getDato();
}

NodoGrafo* GrafoHorarios::vertice(const Docente* d) const {
    for (NodoDoble<NodoGrafo*>* n = docentes.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->getDocente() == d) return n->getDato();
    return nullptr;
}

void GrafoHorarios::insertarRelacion(Docente* d, const FranjaHoraria& franja) {
    NodoGrafo* v = vertice(d);
    if (!v) {
        v = new NodoGrafo(d->nombreCompleto(), d);
        docentes.insertarFinal(v);
    }
    NodoGrafo* h = horario(franja.getGrupoDias(), franja.numero());
    v->conectar(h);
    h->conectar(v);
}

void GrafoHorarios::eliminarRelacion(Docente* d, const FranjaHoraria& franja) {
    NodoGrafo* v = vertice(d);
    if (!v) return;
    NodoGrafo* h = horario(franja.getGrupoDias(), franja.numero());
    v->desconectar(h);
    h->desconectar(v);
}

void GrafoHorarios::construir(const ListaDoble<Docente*>& lista) {
    for (NodoDoble<NodoGrafo*>* h = horarios.getCabeza(); h; h = h->getSiguiente())
        for (NodoDoble<NodoGrafo*>* v = docentes.getCabeza(); v; v = v->getSiguiente())
            h->getDato()->desconectar(v->getDato());
    docentes.limpiarConObjetos();
    for (NodoDoble<Docente*>* n = lista.getCabeza(); n; n = n->getSiguiente())
        for (NodoDoble<Asignatura*>* a = n->getDato()->getAsignaturas().getCabeza(); a; a = a->getSiguiente())
            insertarRelacion(n->getDato(), a->getDato()->getFranja());
}

void GrafoHorarios::reiniciarVisitados() {
    for (NodoDoble<NodoGrafo*>* n = horarios.getCabeza(); n; n = n->getSiguiente()) n->getDato()->setVisitado(false);
    for (NodoDoble<NodoGrafo*>* n = docentes.getCabeza(); n; n = n->getSiguiente()) n->getDato()->setVisitado(false);
}

void GrafoHorarios::mostrarConexiones(std::ostream& salida) const {
    bool hay = false;
    for (NodoDoble<NodoGrafo*>* h = horarios.getCabeza(); h; h = h->getSiguiente()) {
        const ListaDoble<NodoGrafo*>& ady = h->getDato()->getAdyacentes();
        if (ady.estaVacia()) continue;
        hay = true;
        salida << " " << h->getDato()->getEtiqueta() << "\n";
        for (NodoDoble<NodoGrafo*>* a = ady.getCabeza(); a; a = a->getSiguiente())
            salida << "    --- " << a->getDato()->getEtiqueta() << "\n";
    }
    if (!hay) salida << "No hay relaciones registradas.\n";
}

void GrafoHorarios::dfsDesde(NodoGrafo* nodo, int profundidad, std::ostream& salida) {
    nodo->setVisitado(true);
    salida << std::string(1 + profundidad * 3, ' ') << (nodo->esDocente() ? "Docente: " : "Horario: ")
           << nodo->getEtiqueta() << "\n";
    for (NodoDoble<NodoGrafo*>* a = nodo->getAdyacentes().getCabeza(); a; a = a->getSiguiente())
        if (!a->getDato()->fueVisitado()) dfsDesde(a->getDato(), profundidad + 1, salida);
}

bool GrafoHorarios::dfs(int grupo, int numero, std::ostream& salida) {
    NodoGrafo* inicio = horario(grupo, numero);
    if (inicio->getAdyacentes().estaVacia()) return false;
    reiniciarVisitados();
    dfsDesde(inicio, 0, salida);
    return true;
}

bool GrafoHorarios::bfs(int grupo, int numero, std::ostream& salida) {
    NodoGrafo* inicio = horario(grupo, numero);
    if (inicio->getAdyacentes().estaVacia()) return false;
    reiniciarVisitados();
    ListaDoble<NodoGrafo*> cola;             // FIFO
    cola.insertarFinal(inicio);
    inicio->setVisitado(true);
    for (int nivel = 0; !cola.estaVacia(); ++nivel) {
        salida << " Nivel " << nivel << ":\n";
        for (int pendientes = cola.getCantidad(); pendientes > 0; --pendientes) {
            NodoGrafo* actual = cola.extraerFrente();
            salida << "    " << (actual->esDocente() ? "Docente: " : "Horario: ") << actual->getEtiqueta() << "\n";
            for (NodoDoble<NodoGrafo*>* a = actual->getAdyacentes().getCabeza(); a; a = a->getSiguiente())
                if (!a->getDato()->fueVisitado()) {
                    a->getDato()->setVisitado(true);
                    cola.insertarFinal(a->getDato());
                }
        }
    }
    return true;
}

// ------------------------------ dibujo ASCII ------------------------------

int GrafoHorarios::indiceDe(const ListaDoble<NodoGrafo*>& lista, NodoGrafo* buscado) const {
    int indice = 0;
    for (NodoDoble<NodoGrafo*>* n = lista.getCabeza(); n; n = n->getSiguiente(), ++indice)
        if (n->getDato() == buscado) return indice;
    return -1;
}

// Bipartito: docentes en la columna izquierda y franjas en la derecha.
void GrafoHorarios::dibujar(LienzoASCII& lienzo) const {
    ListaDoble<NodoGrafo*> docs;
    ListaDoble<NodoGrafo*> hors;
    for (NodoDoble<NodoGrafo*>* n = docentes.getCabeza(); n; n = n->getSiguiente())
        if (!n->getDato()->getAdyacentes().estaVacia()) docs.insertarFinal(n->getDato());
    for (NodoDoble<NodoGrafo*>* n = horarios.getCabeza(); n; n = n->getSiguiente())
        if (!n->getDato()->getAdyacentes().estaVacia()) hors.insertarFinal(n->getDato());
    if (docs.estaVacia() || hors.estaVacia()) return;

    const int margen = 2;
    const int separacionY = 2;
    int anchoDocs = 0;
    for (NodoDoble<NodoGrafo*>* n = docs.getCabeza(); n; n = n->getSiguiente()) {
        int largo = 3 + static_cast<int>(n->getDato()->getEtiqueta().size());
        if (largo > anchoDocs) anchoDocs = largo;
    }
    int xDoc = margen;
    int xHor = margen + anchoDocs + 6;

    // Primero las lineas (Bresenham) y despues las etiquetas, para que no se tapen.
    int fila = 0;
    for (NodoDoble<NodoGrafo*>* d = docs.getCabeza(); d; d = d->getSiguiente(), ++fila) {
        int yDoc = fila * separacionY;
        int inicio = xDoc + 3 + static_cast<int>(d->getDato()->getEtiqueta().size());
        for (NodoDoble<NodoGrafo*>* a = d->getDato()->getAdyacentes().getCabeza(); a; a = a->getSiguiente()) {
            int columna = indiceDe(hors, a->getDato());
            if (columna < 0) continue;
            int yHor = columna * separacionY;
            lienzo.dibujarLinea(inicio, yDoc, xHor - 1, yHor, '-');
        }
    }

    fila = 0;
    for (NodoDoble<NodoGrafo*>* d = docs.getCabeza(); d; d = d->getSiguiente(), ++fila)
        lienzo.escribirTexto(xDoc, fila * separacionY, "D: " + d->getDato()->getEtiqueta());

    fila = 0;
    for (NodoDoble<NodoGrafo*>* h = hors.getCabeza(); h; h = h->getSiguiente(), ++fila)
        lienzo.escribirTexto(xHor, fila * separacionY, "H: " + h->getDato()->getEtiqueta());
}
