#include "CalendarioAcademico.h"
#include "../util/Texto.h"
#include <fstream>
#include <sstream>

ListaDoble<Feriado*> CalendarioAcademico::feriadosLista;
bool CalendarioAcademico::inicializado = false;

namespace {
int orden(const Fecha& f) { return f.getAno() * 10000 + f.getMes() * 100 + f.getDia(); }
} // namespace

void CalendarioAcademico::inicializar() {
    if (inicializado) return;
    inicializado = true;
    
    // Lista explícita de feriados y vacaciones oficiales del periodo académico SII-2026 de la ESPE (sede Matriz)
    feriadosLista.insertarFinal(new Feriado(9, 10, 2026, "Independencia de Guayaquil"));
    feriadosLista.insertarFinal(new Feriado(2, 11, 2026, "Dia de los difuntos"));
    feriadosLista.insertarFinal(new Feriado(3, 11, 2026, "Independencia de Cuenca"));
    feriadosLista.insertarFinal(new Feriado(7, 12, 2026, "Fundacion de Quito"));
    feriadosLista.insertarFinal(new Feriado(24, 12, 2026, "Vacaciones de Navidad y Ano Nuevo"));
    feriadosLista.insertarFinal(new Feriado(25, 12, 2026, "Navidad"));
    feriadosLista.insertarFinal(new Feriado(28, 12, 2026, "Vacaciones de Navidad y Ano Nuevo"));
    feriadosLista.insertarFinal(new Feriado(29, 12, 2026, "Vacaciones de Navidad y Ano Nuevo"));
    feriadosLista.insertarFinal(new Feriado(30, 12, 2026, "Vacaciones de Navidad y Ano Nuevo"));
    feriadosLista.insertarFinal(new Feriado(31, 12, 2026, "Vacaciones de Navidad y Ano Nuevo"));
    feriadosLista.insertarFinal(new Feriado(1, 1, 2027, "Ano Nuevo"));

    // Opcional: También intentamos cargar desde el archivo en disco si existe para cumplir con lectura externa
    std::ifstream in("feriados.txt");
    if (!in.is_open()) in.open("../feriados.txt");
    if (!in.is_open()) in.open("../src/feriados.txt");
    if (!in.is_open()) in.open("src/feriados.txt");

    if (in.is_open()) {
        std::string linea;
        while (std::getline(in, linea)) {
            linea = recortar(linea);
            if (linea.empty()) continue;
            std::size_t pos = linea.find('|');
            if (pos == std::string::npos) continue;
            std::string fechaStr = recortar(linea.substr(0, pos));
            std::string nombre = recortar(linea.substr(pos + 1));
            Fecha f;
            if (Fecha::desdeTexto(fechaStr, f)) {
                // Verificar si ya existe para no duplicar si se cargó por defecto
                bool existe = false;
                for (NodoDoble<Feriado*>* n = feriadosLista.getCabeza(); n; n = n->getSiguiente()) {
                    if (n->getDato()->getDia() == f.getDia() && n->getDato()->getMes() == f.getMes() && n->getDato()->getAno() == f.getAno()) {
                        existe = true;
                        break;
                    }
                }
                if (!existe) {
                    feriadosLista.insertarFinal(new Feriado(f.getDia(), f.getMes(), f.getAno(), nombre));
                }
            }
        }
    }
}

Fecha CalendarioAcademico::inicio() { return Fecha(28, 9, 2026); }
Fecha CalendarioAcademico::fin() { return Fecha(5, 2, 2027); }

bool CalendarioAcademico::enPeriodo(const Fecha& f) {
    return orden(f) >= orden(inicio()) && orden(f) <= orden(fin());
}

std::string CalendarioAcademico::feriado(const Fecha& f) {
    inicializar();
    for (NodoDoble<Feriado*>* n = feriadosLista.getCabeza(); n; n = n->getSiguiente()) {
        Feriado* fer = n->getDato();
        if (fer->getDia() == f.getDia() && fer->getMes() == f.getMes() && fer->getAno() == f.getAno()) {
            return fer->getNombre();
        }
    }
    return "";
}

std::string CalendarioAcademico::validar(const Fecha& f) {
    if (!enPeriodo(f))
        return "Fecha fuera del periodo academico: solo se aceptan fechas del " + inicio().aTexto() +
               " al " + fin().aTexto() + ".";
    int dia = f.diaSemana();
    if (dia == 0 || dia == 6)
        return "La fecha " + f.aTexto() + " es " + Fecha::nombreDia(dia) +
               " (fin de semana): no hay clases ni se puede registrar asistencia.";
    std::string nombre = feriado(f);
    if (!nombre.empty())
        return "La fecha " + f.aTexto() + " es feriado (" + nombre + "): no hay clases ni se puede registrar asistencia.";
    return "";
}
