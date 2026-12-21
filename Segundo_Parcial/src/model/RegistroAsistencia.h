#ifndef REGISTROASISTENCIA_H
#define REGISTROASISTENCIA_H
#include "Fecha.h"
#include "Hora.h"
#include <string>

// Snapshot historico: solo texto y numeros, ningun puntero a Docente ni Asignatura.
class RegistroAsistencia {
private:
    std::string cedula;
    std::string nombreDocente;
    int nrc;
    std::string nombreAsignatura;
    std::string franja;
    Fecha fecha;
    Hora horaEntrada;
    Hora horaSalida;
    bool completo;
public:
    RegistroAsistencia(const std::string& cedula, const std::string& nombreDocente, int nrc,
                       const std::string& nombreAsignatura, const std::string& franja,
                       const Fecha& fecha, const Hora& entrada);

    std::string getCedula() const { return cedula; }
    std::string getNombreDocente() const { return nombreDocente; }
    int getNrc() const { return nrc; }
    std::string getNombreAsignatura() const { return nombreAsignatura; }
    std::string getFranja() const { return franja; }
    Fecha getFecha() const { return fecha; }
    Hora getHoraEntrada() const { return horaEntrada; }
    Hora getHoraSalida() const { return horaSalida; }
    bool estaCompleto() const { return completo; }
    void setHoraSalida(const Hora& hora) { horaSalida = hora; completo = true; }
    bool es(const std::string& ced, int numero, const std::string& asignatura,
            const std::string& horario, const std::string& dia) const;

    // cedula|nombre|nrc|asignatura|fecha|franja|entrada|salida(-)|estado
    std::string aLinea() const;
};
#endif
