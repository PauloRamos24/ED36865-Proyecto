#include "Controlador.h"
#include "../util/LienzoASCII.h"
#include "../util/Validador.h"
#include <iostream>

Controlador::Controlador() {
    ListaDoble<std::string> avisos;
    persistencia.cargar(docentes, hashDocentes, arbol, generador, historial, avisos);
    grafo.construir(docentes);
    for (NodoDoble<std::string>* n = avisos.getCabeza(); n; n = n->getSiguiente()) vista.mensaje("[AVISO] " + n->getDato());
}

Controlador::~Controlador() {
    docentes.limpiarConObjetos();
    historial.limpiarConObjetos();
}

// ------------------------------ reglas de negocio ------------------------------

std::string Controlador::guardar() {
    grafo.construir(docentes);
    return persistencia.guardarCatalogo(docentes, arbol, generador)
               ? "" : "El cambio se hizo en memoria, pero no se pudo guardar en disco.";
}

std::string Controlador::registrarDocente(const std::string& cedula, const std::string& nombre,
                                          const std::string& apellido) {
    if (!Validador::esCedula(cedula) || !Validador::esNombre(nombre) || !Validador::esApellido(apellido))
        return "Datos del docente invalidos.";
    if (hashDocentes.buscar(cedula)) return "Ya existe un docente con esa cedula.";
    Docente* d = new Docente(cedula, nombre, apellido);
    docentes.insertarFinal(d);
    hashDocentes.insertar(d);
    return guardar();
}

std::string Controlador::motivoNoEliminable(const Docente* d) const {
    if (d->getCantidadAsignaturas() == 0) return "";
    return "No se puede eliminar al docente: tiene " + std::to_string(d->getCantidadAsignaturas()) +
           " asignatura(s) asignada(s). Desasignelas primero en el menu de asignacion.";
}

std::string Controlador::eliminarDocente(const std::string& cedula) {
    Docente* d = hashDocentes.buscar(cedula);
    if (!d) return "No se encontro un docente con esa cedula.";
    std::string motivo = motivoNoEliminable(d);
    if (!motivo.empty()) return motivo;
    hashDocentes.eliminar(cedula);
    docentes.eliminar(d);
    grafo.construir(docentes);           // sale del grafo antes de liberar la memoria
    delete d;
    return guardar();
}

std::string Controlador::registrarAsignatura(const std::string& nombre, const FranjaHoraria& franja, int& nrc) {
    if (!Validador::esNombreAsignatura(nombre)) return "Nombre de asignatura invalido.";
    nrc = generador.generar(arbol);
    arbol.insertar(new Asignatura(nrc, nombre, franja));
    return guardar();
}

std::string Controlador::modificarAsignatura(int nrc, const std::string& nombre, const FranjaHoraria& franja) {
    Asignatura* a = arbol.buscar(nrc);
    if (!a) return "No existe una asignatura con ese NRC.";
    if (!Validador::esNombreAsignatura(nombre)) return "Nombre de asignatura invalido.";
    Docente* d = Docente::queDicta(docentes, nrc);
    if (d && !d->franjaLibre(franja, nrc)) return "El nuevo horario se cruza con otra asignatura del docente.";
    a->setNombre(nombre);
    a->setFranja(franja);
    return guardar();
}

std::string Controlador::eliminarAsignatura(int nrc) {
    if (!arbol.buscar(nrc)) return "No existe una asignatura con ese NRC.";
    Docente* d = Docente::queDicta(docentes, nrc);
    if (d) d->desvincular(nrc);          // antes de liberar el objeto
    arbol.eliminar(nrc);
    generador.liberar(nrc, arbol);
    return guardar();
}

std::string Controlador::motivoNoAsignable(const Docente* d, const Asignatura* a) const {
    if (d->tieneNrc(a->getNrc())) return "El docente ya tiene esa asignatura.";
    Docente* otro = Docente::queDicta(docentes, a->getNrc());
    if (otro) return "Esa asignatura ya esta asignada a " + otro->nombreCompleto() + ".";
    if (!d->puedeAgregarAsignatura()) return "El docente ya tiene el maximo de 3 asignaturas.";
    Asignatura* choque = d->asignaturaEnConflicto(a->getFranja());
    if (choque)
        return "Conflicto de horario con la asignatura [" + std::to_string(choque->getNrc()) + "] " +
               choque->getNombre() + " del docente.";
    return "";
}

std::string Controlador::asignar(const std::string& cedula, int nrc) {
    Docente* d = hashDocentes.buscar(cedula);
    if (!d) return "No se encontro un docente con esa cedula.";
    Asignatura* a = arbol.buscar(nrc);
    if (!a) return "No existe una asignatura con ese NRC.";
    std::string motivo = motivoNoAsignable(d, a);
    if (!motivo.empty()) return motivo;
    d->agregarAsignatura(a);
    return guardar();
}

std::string Controlador::desasignar(const std::string& cedula, int nrc) {
    Docente* d = hashDocentes.buscar(cedula);
    if (!d) return "No se encontro un docente con esa cedula.";
    if (!d->desvincular(nrc)) return "Esa asignatura no esta vinculada a este docente.";
    return guardar();
}

std::string Controlador::registrarEntrada(const std::string& cedula, int nrc, const Fecha& fecha, const Hora& hora) {
    Docente* d = hashDocentes.buscar(cedula);
    Asignatura* a = d ? d->buscarAsignatura(nrc) : nullptr;
    if (!a) return "El docente no tiene vinculada esa asignatura.";
    std::string fechaInvalida = CalendarioAcademico::validar(fecha);
    if (!fechaInvalida.empty()) return fechaInvalida;
    FranjaHoraria franja = a->getFranja();
    if (!franja.incluyeDia(fecha.diaSemana()))
        return "Esta asignatura se dicta " + franja.nombreDias() + ", y la fecha es " +
               Fecha::nombreDia(fecha.diaSemana()) + ".";
    if (!franja.entradaPermitida(hora)) {
        Hora limite = franja.getHoraInicio().sumarSegundos(FranjaHoraria::TOLERANCIA_MINUTOS * 60);
        return "La entrada solo se puede registrar entre " + franja.getHoraInicio().aTextoCorto() +
               " y " + limite.aTextoCorto() + " (hora actual del sistema: " + hora.aTextoCorto() + ").";
    }
    for (NodoDoble<RegistroAsistencia*>* n = historial.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->es(cedula, nrc, a->getNombre(), franja.aTexto(), fecha.aTexto()))
            return "Ya registro la entrada de esta asignatura en esa fecha.";
    historial.insertarFinal(new RegistroAsistencia(cedula, d->nombreCompleto(), nrc, a->getNombre(),
                                                   franja.aTexto(), fecha, hora));
    if (persistencia.guardarHistorial(historial)) return "";
    delete historial.getCola()->getDato();
    historial.eliminarNodo(historial.getCola());
    return "No se pudo guardar el registro.";
}

std::string Controlador::registrarSalida(const std::string& cedula, int nrc, const Fecha& fecha, const Hora& hora) {
    Docente* d = hashDocentes.buscar(cedula);
    Asignatura* a = d ? d->buscarAsignatura(nrc) : nullptr;
    if (!a) return "El docente no tiene vinculada esa asignatura.";
    std::string fechaInvalida = CalendarioAcademico::validar(fecha);
    if (!fechaInvalida.empty()) return fechaInvalida;
    FranjaHoraria franja = a->getFranja();
    RegistroAsistencia* r = nullptr;
    for (NodoDoble<RegistroAsistencia*>* n = historial.getCabeza(); n && !r; n = n->getSiguiente())
        if (n->getDato()->es(cedula, nrc, a->getNombre(), franja.aTexto(), fecha.aTexto())) r = n->getDato();
    if (!r) return "Primero debe registrar la entrada de esta asignatura en esa fecha.";
    if (r->estaCompleto()) return "La salida ya fue registrada en esa fecha.";
    if (hora.totalSegundos() < r->getHoraEntrada().totalSegundos())
        return "La salida no puede ser antes de la entrada (" + r->getHoraEntrada().aTexto() +
               "); hora actual del sistema: " + hora.aTexto() + ".";
    if (!franja.salidaPermitida(hora))
        return "La salida solo se puede registrar entre " + franja.getHoraInicio().aTextoCorto() +
               " y " + franja.getHoraFin().sumarSegundos(-60).aTextoCorto() +
               " (hora actual del sistema: " + hora.aTextoCorto() + ").";
    r->setHoraSalida(hora);
    return persistencia.guardarHistorial(historial) ? "" : "No se pudo guardar la salida.";
}

// ------------------------------ entrada por teclado ------------------------------

std::string Controlador::pedirCedula() {
    return vista.pedir("Cedula (10 digitos): ", Validador::esCedula,
                       "Cedula invalida: deben ser exactamente 10 digitos, sin espacios ni otros caracteres, "
                       "y ser una cedula ecuatoriana valida (provincia 01 a 24 o 30, digito verificador correcto).");
}

int Controlador::pedirNrc() {
    return std::stoi(vista.pedir("NRC (4 a 6 digitos): ", Validador::esNrc,
                                 "NRC invalido: solo numeros de 4 a 6 digitos, sin espacios ni otros caracteres."));
}

std::string Controlador::pedirNombreAsignatura() {
    ListaDoble<std::string> asignaturas;
    Persistencia::cargarAsignaturasCatalogo(asignaturas);
    if (asignaturas.estaVacia()) {
        return vista.pedir("Nombre de la asignatura (ej. Calculo 2): ", Validador::esNombreAsignatura,
                           "Nombre de asignatura invalido: solo letras y numeros (con al menos una letra), separados por un "
                           "solo espacio y sin espacios al inicio ni al final (maximo 50 caracteres).");
    }
    vista.mensaje("\nCatalogo de asignaturas predeterminadas:");
    int idx = 1;
    for (NodoDoble<std::string>* n = asignaturas.getCabeza(); n; n = n->getSiguiente(), ++idx) {
        vista.mensaje("   " + std::to_string(idx) + ". " + n->getDato());
    }
    int op = vista.pedirEntero("Elija una asignatura (1-5): ", 1, 5);
    int actual = 1;
    for (NodoDoble<std::string>* n = asignaturas.getCabeza(); n; n = n->getSiguiente(), ++actual) {
        if (actual == op) {
            std::string elegido = n->getDato();
            asignaturas.vaciar();
            return elegido;
        }
    }
    asignaturas.vaciar();
    return "Asignatura General";
}

FranjaHoraria Controlador::pedirFranja() {
    ListaDoble<FranjaHoraria*> franjas;
    Persistencia::cargarFranjas(franjas);
    ListaDoble<int> grupos;
    for (NodoDoble<FranjaHoraria*>* n = franjas.getCabeza(); n; n = n->getSiguiente()) {
        int grupo = n->getDato()->getGrupoDias();
        if (!grupos.contiene(grupo)) grupos.insertarFinal(grupo);
    }
    if (grupos.estaVacia()) {
        franjas.limpiarConObjetos();
        vista.error("No hay franjas horarias definidas.");
        return FranjaHoraria();
    }

    vista.mostrarDias(franjas);
    int opDias = vista.pedirEntero("Elija los dias: ", 1, grupos.getCantidad());
    int grupoElegido = 0;
    int numero = 1;
    for (NodoDoble<int>* n = grupos.getCabeza(); n; n = n->getSiguiente(), ++numero)
        if (numero == opDias) { grupoElegido = n->getDato(); break; }

    ListaDoble<FranjaHoraria*> delGrupo;
    for (NodoDoble<FranjaHoraria*>* n = franjas.getCabeza(); n; n = n->getSiguiente())
        if (n->getDato()->getGrupoDias() == grupoElegido) delGrupo.insertarFinal(n->getDato());

    vista.mostrarFranjas(delGrupo);
    int opFranja = vista.pedirEntero("Elija la franja: ", 1, delGrupo.getCantidad());
    FranjaHoraria resultado;
    numero = 1;
    for (NodoDoble<FranjaHoraria*>* n = delGrupo.getCabeza(); n; n = n->getSiguiente(), ++numero)
        if (numero == opFranja) { resultado = *(n->getDato()); break; }
    delGrupo.vaciar();
    franjas.limpiarConObjetos();
    return resultado;
}

static std::string lineaCatalogo(const Asignatura* a) {
    return "   [" + std::to_string(a->getNrc()) + "] " + a->getNombre() + "  |  " + a->getFranja().aTexto();
}

// Muestra TODAS las asignaturas creadas, separadas entre las que se pueden asignar al docente y las
// que no (con el motivo). Devuelve cuantas se pueden asignar.
int Controlador::mostrarCatalogoParaAsignar(Docente* d) {
    ListaDoble<Asignatura*> todas;
    arbol.inorden(todas);
    if (todas.estaVacia()) { vista.mensaje("No hay asignaturas creadas."); return 0; }
    int disponibles = 0;
    for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente())
        if (motivoNoAsignable(d, n->getDato()).empty()) ++disponibles;
    vista.mensaje("Asignaturas creadas: " + std::to_string(todas.getCantidad()) + " (" + std::to_string(disponibles) +
                  " se pueden asignar, " + std::to_string(todas.getCantidad() - disponibles) + " no).");
    vista.mensaje(" SE PUEDEN ASIGNAR:");
    if (disponibles == 0) vista.mensaje("   (ninguna)");
    for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente())
        if (motivoNoAsignable(d, n->getDato()).empty()) vista.mensaje(lineaCatalogo(n->getDato()));
    vista.mensaje(" NO SE PUEDEN ASIGNAR:");
    if (disponibles == todas.getCantidad()) vista.mensaje("   (ninguna)");
    for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente()) {
        std::string motivo = motivoNoAsignable(d, n->getDato());
        if (motivo.empty()) continue;
        vista.mensaje(lineaCatalogo(n->getDato()));
        vista.mensaje("      -> " + motivo);
    }
    return disponibles;
}

Docente* Controlador::pedirDocente() {
    Docente* d = hashDocentes.buscar(pedirCedula());
    if (!d) vista.error("No se encontro un docente con esa cedula.");
    return d;
}

Asignatura* Controlador::pedirAsignaturaExistente() {
    Asignatura* a = arbol.buscar(pedirNrc());
    if (!a) vista.error("No existe una asignatura con ese NRC.");
    return a;
}

void Controlador::informar(const std::string& error, const std::string& exito) {
    if (error.empty()) vista.exito(exito);
    else vista.error(error);
}

void Controlador::mostrarAsignatura(Asignatura* a) {
    Docente* d = Docente::queDicta(docentes, a->getNrc());
    vista.mensaje("   [" + std::to_string(a->getNrc()) + "] " + a->getNombre() + "  |  " +
                  a->getFranja().aTexto() + "  |  " + (d ? d->nombreCompleto() : "Sin asignar"));
}

// ------------------------------ menus ------------------------------

void Controlador::menuDocentes() {
    vista.mensaje("\n-- GESTION DE DOCENTES --\n1. Registrar docente\n2. Consultar docente por cedula\n"
                  "3. Eliminar docente\n4. Listar docentes\n5. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 5);
    if (op == 1) {
        std::string cedula = pedirCedula();
        if (hashDocentes.buscar(cedula)) { vista.error("Ya existe un docente con esa cedula."); return; }
        std::string nombre = vista.pedir("Nombre (1 o 2 nombres, ej. Juan Carlos): ", Validador::esNombre,
                                         "Nombre invalido: 1 o 2 palabras con solo letras (2 a 20 cada una), separadas "
                                         "por un solo espacio y sin espacios al inicio ni al final.");
        std::string apellido = vista.pedir("Apellido (2 apellidos, ej. Perez Delgado): ", Validador::esApellido,
                                           "Apellido invalido: deben ser 2 apellidos con solo letras (2 a 20 cada uno), "
                                           "separados por un solo espacio y sin espacios al inicio ni al final.");
        informar(registrarDocente(cedula, nombre, apellido), "Docente registrado.");
    } else if (op == 2) {
        Docente* d = pedirDocente();
        if (d) { d->mostrar(); vista.mensaje(hashDocentes.describirPosicion(d->getCedula())); }
    } else if (op == 3) {
        Docente* d = pedirDocente();
        if (!d) return;
        d->mostrar();
        std::string motivo = motivoNoEliminable(d);
        if (!motivo.empty()) { vista.error(motivo); return; }
        if (vista.confirmar("Eliminar este docente? (el historial de asistencia se conserva)"))
            informar(eliminarDocente(d->getCedula()), "Docente eliminado.");
    } else if (op == 4) {
        if (docentes.estaVacia()) vista.mensaje("No hay docentes registrados.");
        for (NodoDoble<Docente*>* n = docentes.getCabeza(); n; n = n->getSiguiente()) n->getDato()->mostrar();
    }
}

void Controlador::menuAsignaturas() {
    vista.mensaje("\n-- GESTION DE ASIGNATURAS --\n1. Registrar asignatura\n2. Consultar asignatura por NRC\n"
                  "3. Modificar asignatura\n4. Eliminar asignatura\n5. Listar asignaturas (In-Order RN)\n6. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 6);
    if (op == 1) {
        std::string nombre = pedirNombreAsignatura();
        FranjaHoraria franja = pedirFranja();
        int nrc = 0;
        std::string error = registrarAsignatura(nombre, franja, nrc);
        informar(error, "Asignatura registrada con NRC " + std::to_string(nrc) + ".");
    } else if (op == 2) {
        Asignatura* a = pedirAsignaturaExistente();
        if (a) mostrarAsignatura(a);
    } else if (op == 3) {
        Asignatura* a = pedirAsignaturaExistente();
        if (!a) return;
        mostrarAsignatura(a);
        std::string nombre = pedirNombreAsignatura();
        informar(modificarAsignatura(a->getNrc(), nombre, pedirFranja()), "Asignatura modificada.");
    } else if (op == 4) {
        Asignatura* a = pedirAsignaturaExistente();
        if (!a) return;
        mostrarAsignatura(a);
        if (vista.confirmar("Eliminar esta asignatura?"))
            informar(eliminarAsignatura(a->getNrc()), "Asignatura eliminada.");
    } else if (op == 5) {
        ListaDoble<Asignatura*> todas;
        arbol.inorden(todas);
        if (todas.estaVacia()) vista.mensaje("No hay asignaturas registradas.");
        for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente()) mostrarAsignatura(n->getDato());
    }
}

void Controlador::menuAsignacion() {
    vista.mensaje("\n-- ASIGNACION DE ASIGNATURAS --\n1. Asignar asignatura a docente\n2. Desasignar asignatura\n"
                  "3. Consultar asignaturas de un docente\n4. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 4);
    if (op == 4) return;
    Docente* d = pedirDocente();
    if (!d) return;
    vista.mensaje("Asignaturas actuales del docente:");
    d->mostrarAsignaturas();
    if (op == 1) {
        if (mostrarCatalogoParaAsignar(d) == 0) { vista.mensaje("No hay asignaturas que se puedan asignar a este docente."); return; }
        informar(asignar(d->getCedula(), pedirNrc()), "Asignatura asignada.");
    } else if (op == 2 && d->getCantidadAsignaturas() > 0)
        informar(desasignar(d->getCedula(), pedirNrc()), "Asignatura desasignada.");
}

// La fecha y la hora se toman automaticamente del sistema, sin pedirlas por teclado.
void Controlador::menuAsistencia() {
    vista.mensaje("\n-- REGISTRO DE ASISTENCIA --\n1. Entrada\n2. Salida\n3. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 3);
    if (op == 3) return;
    Docente* d = pedirDocente();
    if (!d) return;
    std::string cedula = d->getCedula();
    if (d->getCantidadAsignaturas() == 0) { vista.error("Usted no tiene asignaturas vinculadas."); return; }
    d->mostrarAsignaturas();
    int numero = vista.pedirEntero("Elija la asignatura: ", 1, d->getCantidadAsignaturas());
    int nrc = d->obtenerAsignatura(numero - 1)->getNrc();
    Fecha fecha = Fecha::hoy();                    // fecha del sistema, sin preguntarla
    Hora hora = Hora::ahora();                     // hora del sistema, sin preguntarla
    vista.mostrarFechaHoraActual(fecha, hora);     // se informan fecha y hora usadas
    std::string fechaInvalida = CalendarioAcademico::validar(fecha);
    if (!fechaInvalida.empty()) {
        vista.error("No se puede registrar asistencia con la fecha de hoy: " + fechaInvalida);
        return;
    }
    if (op == 1) informar(registrarEntrada(cedula, nrc, fecha, hora), "Entrada registrada.");
    else informar(registrarSalida(cedula, nrc, fecha, hora), "Salida registrada.");
}

void Controlador::menuConsultas() {
    vista.mensaje("\n-- CONSULTAS Y BUSQUEDAS --\n1. Buscar asignaturas por horario (Busqueda Binaria)\n"
                  "2. Listar asignaturas sin asignar\n3. Listar docentes sin carga horaria\n"
                  "4. Consultar historial de asistencia\n5. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 5);
    int cuantos = 0;
    if (op == 1) {
        vista.mostrarFranjas();
        int numero = vista.pedirEntero("Elija la franja: ", 1, FranjaHoraria::CANTIDAD);
        vista.mostrarDias();
        int grupo = vista.pedirEntero("Dias (0 = todos): ", 0, FranjaHoraria::CANTIDAD_GRUPOS);
        ListaDoble<Asignatura*> encontradas;
        int hora = FranjaHoraria::predefinida(1, numero).getHoraInicio().getHora();
        cuantos = BusquedaBinaria::buscar(arbol, hora, grupo, encontradas);
        for (NodoDoble<Asignatura*>* n = encontradas.getCabeza(); n; n = n->getSiguiente()) mostrarAsignatura(n->getDato());
    } else if (op == 2) {
        ListaDoble<Asignatura*> todas;
        arbol.inorden(todas);
        for (NodoDoble<Asignatura*>* n = todas.getCabeza(); n; n = n->getSiguiente())
            if (!Docente::queDicta(docentes, n->getDato()->getNrc())) { mostrarAsignatura(n->getDato()); ++cuantos; }
    } else if (op == 3) {
        for (NodoDoble<Docente*>* n = docentes.getCabeza(); n; n = n->getSiguiente())
            if (n->getDato()->getCantidadAsignaturas() == 0) {
                vista.mensaje("   " + n->getDato()->getCedula() + "  " + n->getDato()->nombreCompleto());
                ++cuantos;
            }
    } else if (op == 4) {
        for (NodoDoble<RegistroAsistencia*>* n = historial.getCabeza(); n; n = n->getSiguiente(), ++cuantos)
            vista.mensaje(n->getDato()->aLinea());
    } else {
        return;
    }
    vista.mensaje("Resultados: " + std::to_string(cuantos));
}

void Controlador::menuGrafo() {
    vista.mensaje("\n-- RELACIONES Y GRAFOS --\n1. Mostrar relaciones (Bipartito)\n2. Recorrido DFS\n"
                  "3. Recorrido BFS\n4. Dibujar arbol rojo-negro (ASCII)\n"
                  "5. Dibujar grafo de horarios (ASCII)\n6. Volver");
    int op = vista.pedirEntero("Opcion: ", 1, 6);
    if (op == 1) {
        grafo.mostrarConexiones(std::cout);
        return;
    }
    if (op == 4) {
        dibujarArbolASCII();
        return;
    }
    if (op == 5) {
        dibujarGrafoASCII();
        return;
    }
    if (op != 2 && op != 3) return;
    vista.mensaje("Horario inicial del recorrido:");
    FranjaHoraria f = pedirFranja();
    bool hay = op == 2 ? grafo.dfs(f.getGrupoDias(), f.numero(), std::cout)
                       : grafo.bfs(f.getGrupoDias(), f.numero(), std::cout);
    if (!hay) vista.mensaje("Ningun docente tiene clases en ese horario.");
}

void Controlador::dibujarArbolASCII() {
    if (arbol.getCantidad() == 0) {
        vista.mensaje("No hay asignaturas para dibujar en el arbol.");
        return;
    }
    vista.titulo("ARBOL ROJO-NEGRO (NRC y color: R = rojo, N = negro)");
    LienzoASCII lienzo;
    arbol.dibujar(lienzo);
    vista.mostrarLienzo(lienzo);
}

void Controlador::dibujarGrafoASCII() {
    vista.titulo("GRAFO DE HORARIOS (docentes y franjas)");
    LienzoASCII lienzo;
    grafo.dibujar(lienzo);
    vista.mostrarLienzo(lienzo);
    vista.mensaje("Lista de adyacencia:");
    grafo.mostrarConexiones(std::cout);
}

void Controlador::ejecutar() {
    int opcion = 0;
    do {
        vista.mostrarMenu();
        opcion = vista.pedirEntero("Opcion: ", 1, 7);
        switch (opcion) {
            case 1: menuDocentes(); break;
            case 2: menuAsignaturas(); break;
            case 3: menuAsignacion(); break;
            case 4: menuAsistencia(); break;
            case 5: menuConsultas(); break;
            case 6: menuGrafo(); break;
            default: break;
        }
    } while (opcion != 7);
    vista.mensaje("Hasta luego.");
}
