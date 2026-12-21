#ifndef LIENZOASCII_H
#define LIENZOASCII_H
#include "../model/ListaDoble.h"
#include <string>

// Lienzo bidimensional de caracteres construido SOLO con listas dobles y punteros.
// Cada fila es un std::string* propio; el lienzo es dueno de esas filas.
class LienzoASCII {
private:
    ListaDoble<std::string*> filas;
    int ancho;
    int alto;
    int usadoAncho;
    int usadoAlto;

    std::string* fila(int y) const;
    void ampliarAncho(int nuevoAncho);
    void asegurar(int x, int y);
public:
    LienzoASCII(int anchoInicial = 0, int altoInicial = 0);
    ~LienzoASCII();
    LienzoASCII(const LienzoASCII&) = delete;
    LienzoASCII& operator=(const LienzoASCII&) = delete;

    int getAncho() const { return ancho; }
    int getAlto() const { return alto; }
    int getUsadoAncho() const { return usadoAncho; }
    int getUsadoAlto() const { return usadoAlto; }

    void ponerCaracter(int x, int y, char c);
    void escribirTexto(int x, int y, const std::string& texto);
    void dibujarLinea(int x0, int y0, int x1, int y1, char c);   // Bresenham
    void imprimirCentrado() const;
};
#endif
