#include "Vista.h"
#include "../model/FranjaHoraria.h"
#include "../util/Consola.h"
#include "../util/Validador.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>

void Vista::mostrarMenu() {
    std::cout << "\n=========== SISTEMA DE ASISTENCIA ===========\n"
              << " 1. Gestion de docentes\n"
              << " 2. Gestion de asignaturas\n"
              << " 3. Asignacion de asignaturas\n"
              << " 4. Registro de asistencia (entrada / salida)\n"
              << " 5. Consultas y busquedas\n"
              << " 6. Relaciones y grafos\n"
              << " 7. Salir\n"
              << "=============================================\n";
}

void Vista::titulo(const std::string& texto) { std::cout << "\n--- " << texto << " ---\n"; }
void Vista::mensaje(const std::string& texto) { std::cout << texto << "\n"; }
void Vista::exito(const std::string& texto) { std::cout << "[OK] " << texto << "\n"; }
void Vista::error(const std::string& texto) { std::cout << "[ERROR] " << texto << "\n"; }

std::string Vista::pedirLibre(const std::string& mensaje) {
    int fallos = 0;
    while (true) {
        std::cout << mensaje << std::flush;
        std::string linea;
        if (std::getline(std::cin, linea)) {
            Consola::huboCtrlC();                              // limpia la marca de Ctrl+C
            if (!linea.empty() && linea.back() == '\r') linea.pop_back();
            if (Consola::contieneCtrlZ(linea)) {               // Ctrl+Z escrito dentro de la linea
                std::cout << "[AVISO] Ctrl+Z esta deshabilitado. Use la opcion 7 del menu para salir.\n";
                continue;
            }
            return linea;
        }

        // getline fallo: Ctrl+Z + Enter (fin de entrada) o Ctrl+C. Se limpia el error y se pregunta de nuevo.
        std::cin.clear();
        std::clearerr(stdin);
        if (Consola::huboCtrlC()) continue;                    // el manejador ya mostro el aviso

        // Si la entrada se acabo de verdad (archivo), se sale para no repetir para siempre.
        if (++fallos >= 3) {
            std::cout << "\nEntrada finalizada.\n";
            std::exit(0);
        }
        std::cout << "\n[AVISO] Ctrl+Z esta deshabilitado. Use la opcion 7 del menu para salir.\n";
    }
}

std::string Vista::pedir(const std::string& mensaje, Validacion valida,
                         const std::string& mensajeError) {
    while (true) {
        std::string texto = pedirLibre(mensaje);
        if (valida(texto)) return texto;
        error(mensajeError);
    }
}

int Vista::pedirEntero(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        std::string texto = pedirLibre(mensaje);
        if (Validador::esEnteroEnRango(texto, minimo, maximo)) return std::stoi(texto);
        error("Ingrese un numero entre " + std::to_string(minimo) + " y " +
              std::to_string(maximo) + " (sin espacios ni otros caracteres).");
    }
}

bool Vista::confirmar(const std::string& mensaje) {
    std::string r = pedir(mensaje + " (s/n): ", Validador::esSiNo,
                          "Respuesta invalida: escriba solo una letra, s (si) o n (no), sin espacios.");
    return r == "s" || r == "S";
}

void Vista::mostrarDias() {
    std::cout << "Dias de clase:\n";
    for (int g = 1; g <= FranjaHoraria::CANTIDAD_GRUPOS; ++g)
        std::cout << "   " << g << ". " << FranjaHoraria::nombreGrupo(g) << "\n";
}

void Vista::mostrarFranjas() {
    std::cout << "Franjas horarias (2 horas):\n";
    for (int n = 1; n <= FranjaHoraria::CANTIDAD; ++n)
        std::cout << "   " << n << ". " << FranjaHoraria::rangoDeFranja(n) << "\n";
}

void Vista::mostrarDias(const ListaDoble<FranjaHoraria*>& franjas) {
    std::cout << "Dias de clase:\n";
    ListaDoble<int> mostrados;
    int numero = 1;
    for (NodoDoble<FranjaHoraria*>* n = franjas.getCabeza(); n; n = n->getSiguiente()) {
        int grupo = n->getDato()->getGrupoDias();
        if (mostrados.contiene(grupo)) continue;
        mostrados.insertarFinal(grupo);
        std::cout << "   " << numero << ". " << n->getDato()->nombreDias() << "\n";
        ++numero;
    }
}

void Vista::mostrarFranjas(const ListaDoble<FranjaHoraria*>& franjas) {
    std::cout << "Franjas horarias (2 horas):\n";
    int numero = 1;
    for (NodoDoble<FranjaHoraria*>* n = franjas.getCabeza(); n; n = n->getSiguiente(), ++numero)
        std::cout << "   " << numero << ". " << n->getDato()->rango() << "\n";
}

void Vista::mostrarFechaHoraActual(const Fecha& fecha, const Hora& hora) {
    std::cout << "Fecha y hora actuales del sistema: " << fecha.aTexto()
              << " (" << Fecha::nombreDia(fecha.diaSemana()) << ") " << hora.aTexto() << "\n";
}

void Vista::mostrarLienzo(const LienzoASCII& lienzo) {
    lienzo.imprimirCentrado();
}
