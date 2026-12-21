#ifndef GRAFOHORARIOS_H
#define GRAFOHORARIOS_H
#include "NodoGrafo.h"
#include <ostream>

class LienzoASCII;

// Grafo bipartito docentes <-> 12 horarios.
class GrafoHorarios {
private:
    ListaDoble<NodoGrafo*> horarios;         // dueno de los vertices
    ListaDoble<NodoGrafo*> docentes;         // dueno de los vertices

    NodoGrafo* horario(int grupo, int numero) const;
    NodoGrafo* vertice(const Docente* d) const;
    int indiceDe(const ListaDoble<NodoGrafo*>& lista, NodoGrafo* buscado) const;
    void reiniciarVisitados();
    void dfsDesde(NodoGrafo* nodo, int profundidad, std::ostream& salida);
public:
    GrafoHorarios();
    ~GrafoHorarios();
    GrafoHorarios(const GrafoHorarios&) = delete;
    GrafoHorarios& operator=(const GrafoHorarios&) = delete;

    void construir(const ListaDoble<Docente*>& lista);
    void insertarRelacion(Docente* d, const FranjaHoraria& franja);
    void eliminarRelacion(Docente* d, const FranjaHoraria& franja);
    void mostrarConexiones(std::ostream& salida) const;
    bool dfs(int grupo, int numero, std::ostream& salida);
    bool bfs(int grupo, int numero, std::ostream& salida);
    void dibujar(LienzoASCII& lienzo) const;      // grafico bipartito en ASCII
};
#endif
