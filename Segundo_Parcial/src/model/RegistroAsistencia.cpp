#include "RegistroAsistencia.h"

RegistroAsistencia::RegistroAsistencia(const std::string& c, const std::string& nd, int n,
                                       const std::string& na, const std::string& f,
                                       const Fecha& fe, const Hora& entrada)
    : cedula(c), nombreDocente(nd), nrc(n), nombreAsignatura(na), franja(f), fecha(fe),
      horaEntrada(entrada), horaSalida(0, 0, 0), completo(false) {}

// Se compara tambien nombre y franja porque un NRC puede reutilizarse.
bool RegistroAsistencia::es(const std::string& ced, int numero, const std::string& asignatura,
                            const std::string& horario, const std::string& dia) const {
    return cedula == ced && nrc == numero && nombreAsignatura == asignatura &&
           franja == horario && fecha.aTexto() == dia;
}

std::string RegistroAsistencia::aLinea() const {
    return cedula + "|" + nombreDocente + "|" + std::to_string(nrc) + "|" + nombreAsignatura + "|" +
           fecha.aTexto() + "|" + franja + "|" + horaEntrada.aTexto() + "|" +
           (completo ? horaSalida.aTexto() : "-") + "|" + (completo ? "Completo" : "En curso");
}
