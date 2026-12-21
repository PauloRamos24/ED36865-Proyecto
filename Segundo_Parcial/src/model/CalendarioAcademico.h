#ifndef CALENDARIOACADEMICO_H
#define CALENDARIOACADEMICO_H
#include "Fecha.h"
#include "ListaDoble.h"
#include <string>

// Clase Feriado con atributos privados y getters públicos
class Feriado {
private:
    int dia;
    int mes;
    int ano;
    std::string nombre;
public:
    Feriado(int d, int m, int a, const std::string& n) : dia(d), mes(m), ano(a), nombre(n) {}
    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAno() const { return ano; }
    std::string getNombre() const { return nombre; }
};

// Periodo academico SII-2026 de la ESPE (sede Matriz, Sangolqui): clases del 28/09/2026 al 05/02/2027.
// Solo se aceptan fechas de ese rango y que no sean feriado ni vacaciones.
class CalendarioAcademico {
private:
    static ListaDoble<Feriado*> feriadosLista;
    static bool inicializado;
    static void inicializar();
public:
    static Fecha inicio();                              // primer dia de clases
    static Fecha fin();                                 // ultimo dia de clases
    static bool enPeriodo(const Fecha& fecha);
    static std::string feriado(const Fecha& fecha);     // nombre del feriado, o "" si no lo es
    // "" si la fecha es valida para registrar asistencia; si no, el motivo
    static std::string validar(const Fecha& fecha);
};
#endif
