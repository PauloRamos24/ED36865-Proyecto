#include "Pantalla.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

Pantalla::Pantalla() {}

int Pantalla::columnas() {
#ifdef _WIN32
    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (salida != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(salida, &info)) {
        int ancho = info.srWindow.Right - info.srWindow.Left + 1;
        if (ancho > 0) return ancho;
    }
#endif
    return 120;                                   // valor de respaldo
}

int Pantalla::anchoDisponible() {
    int ancho = columnas();
    if (ancho < 40) return 40;                    // evita dibujos inutiles en ventanas minimas
    if (ancho > 200) return 200;
    return ancho;
}
