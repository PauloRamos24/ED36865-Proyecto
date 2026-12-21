#include "LienzoASCII.h"
#include "Pantalla.h"
#include <iostream>

LienzoASCII::LienzoASCII(int anchoInicial, int altoInicial)
    : ancho(0), alto(0), usadoAncho(0), usadoAlto(0) {
    if (anchoInicial > 0 && altoInicial > 0) asegurar(anchoInicial - 1, altoInicial - 1);
}

LienzoASCII::~LienzoASCII() {
    while (!filas.estaVacia()) {
        std::string* f = filas.extraerFrente();
        delete f;
    }
}

std::string* LienzoASCII::fila(int y) const {
    if (y < 0 || y >= alto) return nullptr;
    NodoDoble<std::string*>* n = filas.getCabeza();
    for (int i = 0; i < y && n; ++i) n = n->getSiguiente();
    return n ? n->getDato() : nullptr;
}

void LienzoASCII::ampliarAncho(int nuevoAncho) {
    if (nuevoAncho <= ancho) return;
    for (NodoDoble<std::string*>* n = filas.getCabeza(); n; n = n->getSiguiente()) {
        std::string* f = n->getDato();
        if (static_cast<int>(f->size()) < nuevoAncho) f->append(nuevoAncho - f->size(), ' ');
    }
    ancho = nuevoAncho;
}

void LienzoASCII::asegurar(int x, int y) {
    if (x < 0 || y < 0) return;
    if (x >= ancho) ampliarAncho(x + 1);
    while (alto <= y) {
        filas.insertarFinal(new std::string(ancho, ' '));
        ++alto;
    }
}

void LienzoASCII::ponerCaracter(int x, int y, char c) {
    if (x < 0 || y < 0) return;
    asegurar(x, y);
    std::string* f = fila(y);
    if (!f) return;
    if (static_cast<int>(f->size()) <= x) f->append(x - f->size() + 1, ' ');
    f->replace(x, 1, 1, c);
    if (x + 1 > usadoAncho) usadoAncho = x + 1;
    if (y + 1 > usadoAlto) usadoAlto = y + 1;
}

void LienzoASCII::escribirTexto(int x, int y, const std::string& texto) {
    int columna = x;
    for (std::string::const_iterator it = texto.begin(); it != texto.end(); ++it, ++columna)
        ponerCaracter(columna, y, *it);
}

// Algoritmo de Bresenham para cualquier pendiente (sin arreglos ni indices []).
void LienzoASCII::dibujarLinea(int x0, int y0, int x1, int y1, char c) {
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;         // negativo, como en Bresenham clasico
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;
    while (true) {
        ponerCaracter(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int doble = 2 * error;
        if (doble >= dy) {
            error += dy;
            x0 += sx;
        }
        if (doble <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

void LienzoASCII::imprimirCentrado() const {
    if (usadoAlto <= 0) return;

    int anchoVisible = 0;
    for (int y = 0; y < usadoAlto; ++y) {
        std::string* f = fila(y);
        if (!f) continue;
        std::string::size_type ultimo = f->find_last_not_of(' ');
        if (ultimo != std::string::npos && static_cast<int>(ultimo) + 1 > anchoVisible)
            anchoVisible = static_cast<int>(ultimo) + 1;
    }
    if (anchoVisible <= 0) return;

    int margen = (Pantalla::columnas() - anchoVisible) / 2;
    if (margen < 0) margen = 0;
    std::string espacios(margen, ' ');

    for (int y = 0; y < usadoAlto; ++y) {
        std::cout << espacios;
        std::string* f = fila(y);
        if (f) {
            std::string::size_type ultimo = f->find_last_not_of(' ');
            int limite = ultimo == std::string::npos ? 0 : static_cast<int>(ultimo) + 1;
            int columna = 0;
            for (std::string::const_iterator it = f->begin(); it != f->end() && columna < limite; ++it, ++columna)
                std::cout << *it;
        }
        std::cout << '\n';
    }
}
