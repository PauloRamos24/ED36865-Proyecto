#ifndef NODOGRAFO_H
#define NODOGRAFO_H
#include "Docente.h"
#include "ListaDoble.h"
#include <string>

// Vertice del grafo bipartito: docente (docente != nullptr) u horario.
class NodoGrafo {
private:
    Docente* docente;                        // referencia
    std::string etiqueta;
    ListaDoble<NodoGrafo*> adyacentes;       // referencias
    bool visitado;
public:
    NodoGrafo(const std::string& etiqueta, Docente* docente)
        : docente(docente), etiqueta(etiqueta), visitado(false) {}
    NodoGrafo(const NodoGrafo&) = delete;
    NodoGrafo& operator=(const NodoGrafo&) = delete;

    bool esDocente() const { return docente != nullptr; }
    Docente* getDocente() const { return docente; }
    const std::string& getEtiqueta() const { return etiqueta; }
    const ListaDoble<NodoGrafo*>& getAdyacentes() const { return adyacentes; }
    bool fueVisitado() const { return visitado; }
    void setVisitado(bool v) { visitado = v; }
    void conectar(NodoGrafo* destino) { if (!adyacentes.contiene(destino)) adyacentes.insertarFinal(destino); }
    void desconectar(NodoGrafo* destino) { adyacentes.eliminar(destino); }
};
#endif
