#ifndef ASIGNATURA_H
#define ASIGNATURA_H
#include "FranjaHoraria.h"
#include <string>

// Asignatura independiente: no conoce a ningun docente.
class Asignatura {
private:
    int nrc;
    std::string nombre;
    FranjaHoraria franja;
public:
    Asignatura(int nrc, const std::string& nombre, const FranjaHoraria& franja)
        : nrc(nrc), nombre(nombre), franja(franja) {}
    int getNrc() const { return nrc; }
    std::string getNombre() const { return nombre; }
    FranjaHoraria getFranja() const { return franja; }
    void setNrc(int n) { nrc = n; }
    void setNombre(const std::string& n) { nombre = n; }
    void setFranja(const FranjaHoraria& f) { franja = f; }
};
#endif
