#ifndef DOCENTE_H
#define DOCENTE_H
#include "Persona.h"
#include "Asignatura.h"
#include "ListaDoble.h"
#include <string>

// Docente con REFERENCIAS a sus asignaturas (el dueno de ellas es el arbol rojo-negro).
class Docente : public Persona {
public:
    static const int MAX_ASIGNATURAS = 3;
private:
    ListaDoble<Asignatura*> asignaturas;
public:
    Docente(const std::string& cedula, const std::string& nombre, const std::string& apellido);
    Docente(const Docente&) = delete;
    Docente& operator=(const Docente&) = delete;

    const ListaDoble<Asignatura*>& getAsignaturas() const;
    int getCantidadAsignaturas() const;
    Asignatura* obtenerAsignatura(int posicion) const;      // desde 0
    Asignatura* buscarAsignatura(int nrc) const;
    bool tieneNrc(int nrc) const;
    bool puedeAgregarAsignatura() const;
    bool franjaLibre(const FranjaHoraria& franja, int nrcIgnorado = 0) const;
    // Asignatura del docente que se cruza con la franja (ignorando nrcIgnorado), o nullptr
    Asignatura* asignaturaEnConflicto(const FranjaHoraria& franja, int nrcIgnorado = 0) const;
    // false si ya tiene 3, el NRC esta repetido o hay cruce de horario
    bool agregarAsignatura(Asignatura* asignatura);
    bool desvincular(int nrc);

    void mostrar() const;
    void mostrarAsignaturas() const;

    // Docente que dicta ese NRC, o nullptr (utilidad sin estado).
    static Docente* queDicta(const ListaDoble<Docente*>& docentes, int nrc);
    static Docente* porCedula(const ListaDoble<Docente*>& docentes, const std::string& cedula);
};
#endif
