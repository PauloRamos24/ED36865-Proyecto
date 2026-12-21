#include "Persistencia.h"
#include "../util/Texto.h"
#include "../util/Validador.h"
#include <cstdio>
#include <fstream>
#include <sstream>

static bool existe(const std::string& archivo) { return static_cast<bool>(std::ifstream(archivo.c_str())); }

// Si el programa se corto entre los dos renombrados, se recupera el respaldo.
void Persistencia::recuperar(const std::string& archivo) {
    if (!existe(archivo) && existe(archivo + ".bak"))
        std::rename((archivo + ".bak").c_str(), archivo.c_str());
}

// Linea invalida: se avisa y se conserva una copia del original antes de que se reescriba.
void Persistencia::apartar(const std::string& archivo, ListaDoble<std::string>& avisos, int linea) {
    avisos.insertarFinal(archivo + ", linea " + std::to_string(linea) +
                         ": dato invalido o repetido (copia en " + archivo + ".err)");
    std::ifstream in(archivo.c_str(), std::ios::binary);
    std::ofstream out((archivo + ".err").c_str(), std::ios::binary);
    out << in.rdbuf();
}

bool Persistencia::guardarSeguro(const std::string& archivo, const std::string& contenido) {
    std::string tmp = archivo + ".tmp", bak = archivo + ".bak";
    std::ofstream out(tmp.c_str(), std::ios::trunc);
    if (!out) return false;
    out << contenido;
    out.flush();
    bool escrito = out.good();
    out.close();
    if (!escrito || out.fail()) return false;
    std::remove(bak.c_str());
    bool habia = existe(archivo);
    if (habia && std::rename(archivo.c_str(), bak.c_str()) != 0) return false;
    if (std::rename(tmp.c_str(), archivo.c_str()) != 0) {
        if (habia) std::rename(bak.c_str(), archivo.c_str());
        return false;
    }
    std::remove(bak.c_str());
    return true;
}

// Formato actual: cedula|nombre|apellido
// Formato con contrasenia (se lee y se ignora el 4.o campo): cedula|nombre|apellido|clave
// "migrar": formato anterior cedula|nombre|apellido|clave|nrc|asignatura|grupo|franja|...
void Persistencia::cargarDocentes(ListaDoble<Docente*>& lista, HashDocentes& hash, ArbolRojoNegro& arbol,
                                  bool migrar, bool& formatoAntiguo, ListaDoble<std::string>& avisos) {
    std::ifstream in("docentes.txt");
    std::string linea;
    for (int num = 1; std::getline(in, linea); ++num) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        int total = contarCampos(linea);
        std::string cedula = campo(linea, 0), nombre = campo(linea, 1), apellido = campo(linea, 2);
        bool formato = total == 3 || total == 4 || (migrar && total > 4 && (total - 4) % 4 == 0);
        if (!formato || !Validador::esCedula(cedula) || !Validador::esNombre(nombre) ||
            !Validador::esApellidoGuardado(apellido) || hash.buscar(cedula)) {
            apartar("docentes.txt", avisos, num);
            continue;
        }
        if (total > 3) formatoAntiguo = true;                // traia contrasenia
        Docente* d = new Docente(cedula, nombre, apellido);
        lista.insertarFinal(d);
        hash.insertar(d);
        for (int i = 4; i < total; i += 4) {
            std::string nrc = campo(linea, i), nom = campo(linea, i + 1);
            std::string g = campo(linea, i + 2), f = campo(linea, i + 3);
            Asignatura* a = nullptr;
            if (Validador::esNrc(nrc) && Validador::esNombreAsignatura(nom) &&
                Validador::esEnteroEnRango(g, 1, FranjaHoraria::CANTIDAD_GRUPOS) &&
                Validador::esEnteroEnRango(f, 1, FranjaHoraria::CANTIDAD))
                a = new Asignatura(std::stoi(nrc), nom,
                                   FranjaHoraria::predefinida(std::stoi(g), std::stoi(f)));
            if (!a || !arbol.insertar(a)) {
                delete a;
                apartar("docentes.txt", avisos, num);
            } else if (!d->agregarAsignatura(a)) {
                apartar("docentes.txt", avisos, num);       // queda sin asignar
            }
        }
    }
}

void Persistencia::cargar(ListaDoble<Docente*>& docentes, HashDocentes& hash, ArbolRojoNegro& arbol,
                          GeneradorNRC& generador, ListaDoble<RegistroAsistencia*>& historial,
                          ListaDoble<std::string>& avisos) {
    recuperar("docentes.txt");
    recuperar("asignaturas.txt");
    recuperar("relaciones.txt");
    recuperar("asistencias.txt");
    recuperar("generador_nrc.txt");
    bool migrar = !existe("asignaturas.txt") && !existe("relaciones.txt");
    std::string linea;

    // 1. docentes
    bool formatoAntiguo = false;
    cargarDocentes(docentes, hash, arbol, migrar, formatoAntiguo, avisos);

    // 2. asignaturas
    std::ifstream asig("asignaturas.txt");
    for (int num = 1; std::getline(asig, linea); ++num) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        std::string nrc = campo(linea, 0), nom = campo(linea, 1), g = campo(linea, 2), f = campo(linea, 3);
        if (contarCampos(linea) != 4 || !Validador::esNrc(nrc) || !Validador::esNombreAsignatura(nom) ||
            !Validador::esEnteroEnRango(g, 1, FranjaHoraria::CANTIDAD_GRUPOS) ||
            !Validador::esEnteroEnRango(f, 1, FranjaHoraria::CANTIDAD)) {
            apartar("asignaturas.txt", avisos, num);
            continue;
        }
        Asignatura* a = new Asignatura(std::stoi(nrc), nom,
                                       FranjaHoraria::predefinida(std::stoi(g), std::stoi(f)));
        if (!arbol.insertar(a)) {
            delete a;
            apartar("asignaturas.txt", avisos, num);
        }
    }

    // 3. relaciones
    std::ifstream rel("relaciones.txt");
    for (int num = 1; std::getline(rel, linea); ++num) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        std::string cedula = campo(linea, 0), nrc = campo(linea, 1);
        Docente* d = hash.buscar(cedula);
        Asignatura* a = Validador::esNrc(nrc) ? arbol.buscar(std::stoi(nrc)) : nullptr;
        if (contarCampos(linea) != 2 || !d || !a || Docente::queDicta(docentes, a->getNrc()) ||
            !d->agregarAsignatura(a))
            apartar("relaciones.txt", avisos, num);
    }

    // 5. generador
    std::ifstream gen("generador_nrc.txt");
    for (int num = 1; std::getline(gen, linea); ++num) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        if (!Validador::esNrc(linea)) apartar("generador_nrc.txt", avisos, num);
        else if (num == 1) generador.restaurarSiguiente(std::stoi(linea));
        else generador.liberar(std::stoi(linea), arbol);
    }

    // 6. historial (si aun no existe, se importa registros.txt de la version anterior)
    std::string origen = existe("asistencias.txt") ? "asistencias.txt" : "registros.txt";
    std::ifstream hist(origen.c_str());
    for (int num = 1; std::getline(hist, linea); ++num) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        Fecha fecha;
        Hora entrada, salida;
        std::string nrc = campo(linea, 2), s = campo(linea, 7);
        if (contarCampos(linea) != 9 || !Validador::esCedula(campo(linea, 0)) || !Validador::esNrc(nrc) ||
            !Fecha::desdeTexto(campo(linea, 4), fecha) || !Hora::desdeTexto(campo(linea, 6), entrada) ||
            (s != "-" && !Hora::desdeTexto(s, salida))) {
            apartar(origen, avisos, num);
            continue;
        }
        RegistroAsistencia* r = new RegistroAsistencia(campo(linea, 0), campo(linea, 1), std::stoi(nrc),
                                                       campo(linea, 3), campo(linea, 5), fecha, entrada);
        if (s != "-") r->setHoraSalida(salida);
        historial.insertarFinal(r);
    }
    hist.close();

    if (migrar && arbol.getCantidad() > 0) {      // primera vez con el formato nuevo
        std::ifstream original("docentes.txt", std::ios::binary);
        std::ofstream copia("docentes.txt.v1", std::ios::binary);
        copia << original.rdbuf();
        original.close();
        if (!copia || !guardarCatalogo(docentes, arbol, generador) || !guardarHistorial(historial))
            avisos.insertarFinal("No se pudo completar la migracion de datos.");
        else
            avisos.insertarFinal("Datos anteriores migrados (original en docentes.txt.v1).");
    } else if (formatoAntiguo) {                  // docentes.txt todavia guarda contrasenias
        if (guardarCatalogo(docentes, arbol, generador))
            avisos.insertarFinal("Se eliminaron las contrasenias guardadas en docentes.txt.");
        else
            avisos.insertarFinal("No se pudieron eliminar las contrasenias guardadas en docentes.txt.");
    }
}

// Primero asignaturas y generador; las relaciones al final.
bool Persistencia::guardarCatalogo(const ListaDoble<Docente*>& docentes, const ArbolRojoNegro& arbol,
                                   const GeneradorNRC& generador) {
    std::ostringstream asig, gen, doc, rel;
    ListaDoble<Asignatura*> todas;
    arbol.inorden(todas);
    for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente()) {
        Asignatura* a = n->getDato();
        asig << a->getNrc() << '|' << a->getNombre() << '|' << a->getFranja().getGrupoDias() << '|'
             << a->getFranja().numero() << '\n';
    }
    gen << generador.getSiguiente() << '\n';
    for (NodoDoble<int>* n = generador.getLibres().getCabeza(); n; n = n->getSiguiente())
        gen << n->getDato() << '\n';
    for (NodoDoble<Docente*>* n = docentes.getCabeza(); n; n = n->getSiguiente()) {
        Docente* d = n->getDato();
        doc << d->getCedula() << '|' << d->getNombre() << '|' << d->getApellido() << '\n';
        for (NodoDoble<Asignatura*>* a = d->getAsignaturas().getCabeza(); a; a = a->getSiguiente())
            rel << d->getCedula() << '|' << a->getDato()->getNrc() << '\n';
    }
    return guardarSeguro("asignaturas.txt", asig.str()) && guardarSeguro("generador_nrc.txt", gen.str()) &&
           guardarSeguro("docentes.txt", doc.str()) && guardarSeguro("relaciones.txt", rel.str());
}

void Persistencia::cargarAsignaturasCatalogo(ListaDoble<std::string>& lista) {
    const std::string enSrc = "src/catalogo_asignaturas.txt";
    const std::string local = "catalogo_asignaturas.txt";
    if (!existe(enSrc) && !existe(local)) {
        const char* catalogo = "Estructura De Datos\nEstadistica\nMetodos Numericos\n"
                               "Cultura Ambiental\nModelos Discretos Para Ingenieria So\n";
        std::ofstream out(enSrc.c_str());
        if (out) out << catalogo;
        else {
            std::ofstream alterno(local.c_str());
            if (alterno) alterno << catalogo;
        }
    }
    std::ifstream in(enSrc.c_str());
    if (!in.is_open()) in.open(local.c_str());
    std::string linea;
    while (std::getline(in, linea)) {
        linea = recortar(linea);
        if (!linea.empty()) lista.insertarFinal(linea);
    }
}

void Persistencia::cargarFranjas(ListaDoble<FranjaHoraria*>& lista) {
    if (!existe("src/franjas.txt") && !existe("franjas.txt")) {
        const char* porDefecto = "Lunes-Miercoles-Viernes|07:00|09:00\n"
                                 "Lunes-Miercoles-Viernes|09:00|11:00\n"
                                 "Lunes-Miercoles-Viernes|11:00|13:00\n"
                                 "Lunes-Miercoles-Viernes|13:00|15:00\n"
                                 "Lunes-Miercoles-Viernes|15:00|17:00\n"
                                 "Lunes-Miercoles-Viernes|17:00|19:00\n"
                                 "Lunes-Miercoles-Viernes|19:00|21:00\n"
                                 "Martes-Jueves|07:00|09:00\n"
                                 "Martes-Jueves|09:00|11:00\n"
                                 "Martes-Jueves|11:00|13:00\n"
                                 "Martes-Jueves|13:00|15:00\n"
                                 "Martes-Jueves|15:00|17:00\n"
                                 "Martes-Jueves|17:00|19:00\n"
                                 "Martes-Jueves|19:00|21:00\n";
        std::ofstream out("src/franjas.txt");
        if (out) out << porDefecto;
        else {
            std::ofstream alterno("franjas.txt");
            if (alterno) alterno << porDefecto;
        }
    }
    std::ifstream in("src/franjas.txt");
    if (!in.is_open()) in.open("franjas.txt");
    std::string linea;
    while (std::getline(in, linea)) {
        linea = recortar(linea);
        if (linea.empty()) continue;
        std::string dias = campo(linea, 0);
        std::string iniStr = campo(linea, 1);
        std::string finStr = campo(linea, 2);
        Hora inicio, fin;
        if (Hora::desdeTexto(iniStr, inicio) && Hora::desdeTexto(finStr, fin)) {
            int grupo = (dias == "Martes-Jueves") ? 2 : 1;
            lista.insertarFinal(new FranjaHoraria(grupo, inicio, fin));
        }
    }
}

bool Persistencia::guardarHistorial(const ListaDoble<RegistroAsistencia*>& historial) {
    std::ostringstream os;
    for (NodoDoble<RegistroAsistencia*>* n = historial.getCabeza(); n; n = n->getSiguiente())
        os << n->getDato()->aLinea() << '\n';
    return guardarSeguro("asistencias.txt", os.str());
}
