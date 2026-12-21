#include "minitest.h"
#include "sandbox.h"
#include "../src/controller/Controlador.h"

namespace {
const std::string C1 = "1722249388", C2 = "1727392613";

void limpiarTodo() {
    const std::string base[] = {"docentes.txt", "asignaturas.txt", "relaciones.txt", "asistencias.txt",
                                "generador_nrc.txt", "registros.txt"};
    for (const std::string& f : base) {
        Sandbox::borrar(f); Sandbox::borrar(f + ".bak"); Sandbox::borrar(f + ".tmp"); Sandbox::borrar(f + ".err");
    }
    Sandbox::borrar("docentes.txt.v1");
}
FranjaHoraria F(int g, int n) { return FranjaHoraria::predefinida(g, n); }
void docentes(Controlador& c) {
    c.registrarDocente(C1, "Paulo", "Ramos Vilca");
    c.registrarDocente(C2, "Erick", "Sanavando Castillo");
}
int crear(Controlador& c, const std::string& nombre, int g, int n) {
    int nrc = 0;
    c.registrarAsignatura(nombre, F(g, n), nrc);
    return nrc;
}
}

TEST(Lista, InsertarEliminarAmbosSentidos) {
    ListaDoble<int> l;
    l.insertarFinal(2); l.insertarInicio(1); l.insertarFinal(3);
    EXPECT_EQ(1, l.getCabeza()->getDato());
    EXPECT_EQ(2, l.getCola()->getAnterior()->getDato());
    EXPECT_TRUE(l.eliminar(2));
    EXPECT_FALSE(l.eliminar(9));
    EXPECT_EQ(3, l.getCabeza()->getSiguiente()->getDato());
    EXPECT_EQ(1, l.extraerFrente());
    EXPECT_EQ(1, l.getCantidad());
}

TEST(Generador, SecuencialYReutilizaElMenor) {
    limpiarTodo();
    Controlador c;
    EXPECT_EQ(10001, crear(c, "A", 1, 1));
    EXPECT_EQ(10002, crear(c, "B", 1, 2));
    EXPECT_EQ(10003, crear(c, "C", 1, 3));
    c.eliminarAsignatura(10002); c.eliminarAsignatura(10001);
    EXPECT_EQ(10001, crear(c, "D", 1, 1));
    EXPECT_EQ(10002, crear(c, "E", 1, 1));
    EXPECT_EQ(10004, crear(c, "G", 1, 1));
}

TEST(Persistencia, RecuperaEstadoTrasReiniciar) {
    limpiarTodo();
    {
        Controlador c;
        docentes(c);
        crear(c, "A", 1, 1); crear(c, "B", 1, 2); crear(c, "C", 1, 3);
        c.asignar(C1, 10001);
        c.eliminarAsignatura(10002);
    }
    Controlador c;
    EXPECT_NOTNULL(c.buscarDocente(C2));
    EXPECT_NULL(c.buscarAsignatura(10002));
    EXPECT_TRUE(c.buscarDocente(C1)->tieneNrc(10001));
    EXPECT_EQ(10002, crear(c, "D", 2, 1));
    EXPECT_EQ(10004, crear(c, "E", 2, 2));
    EXPECT_FALSE(Sandbox::existe("asignaturas.txt.tmp"));
    EXPECT_FALSE(Sandbox::existe("asignaturas.txt.bak"));
}

TEST(Persistencia, RechazaLineasInvalidas) {
    limpiarTodo();
    Sandbox::escribir("docentes.txt", C1 + "|Paulo|Ramos Vilca\n" + C1 + "|Otro|Ramos Vilca\nroto\n");
    Sandbox::escribir("asignaturas.txt", "10001|A|1|1\n10001|B|1|2\n10002|C|9|1\n");
    Sandbox::escribir("relaciones.txt", C1 + "|10001\n" + C1 + "|99999\n" + C2 + "|10001\n");
    Controlador c;
    EXPECT_EQ(1, c.buscarDocente(C1)->getCantidadAsignaturas());
    EXPECT_EQ(std::string("A"), c.buscarAsignatura(10001)->getNombre());
    EXPECT_NULL(c.buscarAsignatura(10002));
    EXPECT_TRUE(Sandbox::existe("asignaturas.txt.err"));
}

TEST(Persistencia, QuitaContraseniasDelFormatoConClave) {
    limpiarTodo();
    Sandbox::escribir("docentes.txt", C1 + "|Paulo|Ramos Vilca|paulo123\n" + C2 + "|Erick|Castillo|erick123\n");
    { Controlador c; }                                       // al iniciar reescribe sin contrasenias
    std::string guardado = Sandbox::leer("docentes.txt");
    EXPECT_TRUE(guardado.find("paulo123") == std::string::npos);
    EXPECT_TRUE(guardado.find("erick123") == std::string::npos);
    Controlador c;
    EXPECT_NOTNULL(c.buscarDocente(C1));
    EXPECT_NOTNULL(c.buscarDocente(C2));                     // el apellido simple de datos viejos se conserva
}

TEST(Persistencia, MigraFormatoAnterior) {
    limpiarTodo();
    Sandbox::escribir("docentes.txt", C1 + "|Paulo|Ramos|paulo123|4526|Edo|2|1\r\r\n");
    Sandbox::escribir("registros.txt", C1 + "|Paulo Ramos|4526|Edo|10/12/2026|Martes-Jueves 07:00 - 09:00|07:05:00|08:56:00|Completo\r\n");
    { Controlador c; }
    Controlador c;
    EXPECT_TRUE(c.buscarDocente(C1)->tieneNrc(4526));
    EXPECT_EQ(1, c.getHistorial().getCantidad());
    EXPECT_TRUE(Sandbox::existe("docentes.txt.v1"));
}

TEST(Asignacion, ValidacionesYConflictos) {
    limpiarTodo();
    Controlador c;
    docentes(c);
    int a = crear(c, "A", 1, 1), b = crear(c, "B", 1, 1), d = crear(c, "D", 2, 1);
    EXPECT_EQ(std::string(""), c.asignar(C1, a));
    EXPECT_NE(std::string(""), c.asignar(C1, a));          // duplicada
    EXPECT_NE(std::string(""), c.asignar(C2, a));          // de otro docente
    EXPECT_NE(std::string(""), c.asignar(C1, 55555));      // inexistente
    EXPECT_NE(std::string(""), c.asignar(C1, b));          // cruce
    EXPECT_EQ(std::string(""), c.asignar(C1, d));          // otro grupo
    EXPECT_NE(std::string(""), c.modificarAsignatura(d, "D", F(1, 1)));
    EXPECT_EQ(std::string(""), c.desasignar(C1, a));
    EXPECT_NOTNULL(c.buscarAsignatura(a));
    EXPECT_NE(std::string(""), c.eliminarDocente(C1));     // todavia tiene la asignatura d
    EXPECT_NOTNULL(c.buscarDocente(C1));
    EXPECT_EQ(std::string(""), c.desasignar(C1, d));
    EXPECT_EQ(std::string(""), c.eliminarDocente(C1));
    EXPECT_NULL(c.buscarDocente(C1));
    EXPECT_NOTNULL(c.buscarAsignatura(d));
    EXPECT_EQ(std::string(""), c.asignar(C2, d));
}

TEST(Docentes, NoSeEliminaConAsignaturas) {
    limpiarTodo();
    Controlador c;
    docentes(c);
    int a = crear(c, "Fisica", 1, 1);
    EXPECT_EQ(std::string(""), c.asignar(C1, a));
    std::string motivo = c.eliminarDocente(C1);
    EXPECT_CONTIENE(motivo, "No se puede eliminar");
    EXPECT_CONTIENE(motivo, "1 asignatura(s)");
    EXPECT_NOTNULL(c.buscarDocente(C1));
    EXPECT_TRUE(c.buscarDocente(C1)->tieneNrc(a));
    EXPECT_EQ(std::string(""), c.eliminarDocente(C2));      // sin asignaturas: si se puede
    c.eliminarAsignatura(a);                                // al borrar la asignatura queda libre
    EXPECT_EQ(std::string(""), c.eliminarDocente(C1));
}

TEST(Docentes, RegistroExigeDosApellidos) {
    limpiarTodo();
    Controlador c;
    EXPECT_NE(std::string(""), c.registrarDocente(C1, "Paulo", "Caceres"));          // un apellido
    EXPECT_NULL(c.buscarDocente(C1));
    EXPECT_EQ(std::string(""), c.registrarDocente(C1, "Paulo", "Caceres Mora"));
    EXPECT_EQ(std::string(""), c.registrarDocente(C2, "Erick David", "Sanavando Castillo"));
    EXPECT_NOTNULL(c.buscarDocente(C2));
}

TEST(Asignacion, MotivosParaElListadoCompleto) {
    limpiarTodo();
    Controlador c;
    docentes(c);
    int a = crear(c, "A", 1, 1), b = crear(c, "B", 1, 1), d = crear(c, "D", 2, 1);
    c.asignar(C1, a);
    Docente* uno = c.buscarDocente(C1);
    Docente* dos = c.buscarDocente(C2);
    EXPECT_CONTIENE(c.motivoNoAsignable(uno, c.buscarAsignatura(a)), "ya tiene");
    EXPECT_CONTIENE(c.motivoNoAsignable(dos, c.buscarAsignatura(a)), "Paulo Ramos Vilca");   // asignada a otro
    EXPECT_CONTIENE(c.motivoNoAsignable(uno, c.buscarAsignatura(b)), "Conflicto de horario");
    EXPECT_EQ(std::string(""), c.motivoNoAsignable(uno, c.buscarAsignatura(d)));
    EXPECT_EQ(std::string(""), c.motivoNoAsignable(dos, c.buscarAsignatura(b)));
}

TEST(Asistencia, EntradaSalidaYSnapshot) {
    limpiarTodo();
    {
        Controlador c;
        docentes(c);
        int a = crear(c, "Fisica", 1, 1);
        c.asignar(C1, a);
        Fecha lunes(14, 12, 2026);
        EXPECT_NE(std::string(""), c.registrarSalida(C1, a, lunes, Hora(8, 0, 0)));
        EXPECT_NE(std::string(""), c.registrarEntrada(C1, a, lunes, Hora(7, 11, 0)));
        EXPECT_NE(std::string(""), c.registrarEntrada(C1, a, Fecha(15, 12, 2026), Hora(7, 0, 0)));
        EXPECT_EQ(std::string(""), c.registrarEntrada(C1, a, lunes, Hora(7, 10, 0)));
        EXPECT_NE(std::string(""), c.registrarEntrada(C1, a, lunes, Hora(7, 10, 0)));
        EXPECT_NE(std::string(""), c.registrarSalida(C1, a, lunes, Hora(9, 0, 0)));
        EXPECT_EQ(std::string(""), c.registrarSalida(C1, a, lunes, Hora(8, 59, 0)));
        c.eliminarAsignatura(a);
        c.eliminarDocente(C1);
    }
    Controlador c;
    ASSERT_NOTNULL(c.getHistorial().getCabeza());
    EXPECT_EQ(std::string("Fisica"), c.getHistorial().getCabeza()->getDato()->getNombreAsignatura());
    EXPECT_EQ(std::string("Paulo Ramos Vilca"), c.getHistorial().getCabeza()->getDato()->getNombreDocente());
}

TEST(Asistencia, SoloFechasDelPeriodoYSinFeriados) {
    limpiarTodo();
    Controlador c;
    docentes(c);
    int a = crear(c, "Fisica", 1, 1);                        // lunes, miercoles y viernes 07:00
    c.asignar(C1, a);
    // 02/11/2026 es lunes pero es feriado (Dia de los difuntos)
    EXPECT_CONTIENE(c.registrarEntrada(C1, a, Fecha(2, 11, 2026), Hora(7, 0, 0)), "feriado");
    // 09/10/2026 es viernes y es feriado (Independencia de Guayaquil)
    EXPECT_CONTIENE(c.registrarEntrada(C1, a, Fecha(9, 10, 2026), Hora(7, 0, 0)), "Independencia de Guayaquil");
    // 07/12/2026 es lunes y es feriado en la Matriz (Fundacion de Quito)
    EXPECT_CONTIENE(c.registrarEntrada(C1, a, Fecha(7, 12, 2026), Hora(7, 0, 0)), "feriado");
    // lunes antes del inicio de clases y lunes despues del ultimo dia
    EXPECT_CONTIENE(c.registrarEntrada(C1, a, Fecha(21, 9, 2026), Hora(7, 0, 0)), "fuera del periodo");
    EXPECT_CONTIENE(c.registrarEntrada(C1, a, Fecha(8, 2, 2027), Hora(7, 0, 0)), "fuera del periodo");
    EXPECT_CONTIENE(c.registrarSalida(C1, a, Fecha(2, 11, 2026), Hora(8, 0, 0)), "feriado");
    EXPECT_EQ(0, c.getHistorial().getCantidad());
    // lunes normal dentro del periodo
    EXPECT_EQ(std::string(""), c.registrarEntrada(C1, a, Fecha(5, 10, 2026), Hora(7, 0, 0)));
    EXPECT_EQ(1, c.getHistorial().getCantidad());
}

TEST(ArbolRN, InvariantesConMuchasInsercionesYBorrados) {
    ArbolRojoNegro t;
    for (int i = 0; i < 500; ++i) EXPECT_TRUE(t.insertar(new Asignatura(10001 + (i * 37) % 500, "A", F(1, 1))));
    EXPECT_TRUE(t.esValido());
    Asignatura repetida(10001, "B", F(1, 1));
    EXPECT_FALSE(t.insertar(&repetida));
    for (int i = 0; i < 500; i += 2) {
        EXPECT_TRUE(t.eliminar(10001 + (i * 91) % 500));
        EXPECT_TRUE(t.esValido());
    }
    EXPECT_EQ(250, t.getCantidad());
}

TEST(Hash, RehashConservaTodos) {
    ListaDoble<Docente*> lista;
    HashDocentes h;
    for (int i = 0; i < 60; ++i) {
        Docente* d = new Docente(std::to_string(1000 + i), "N", "A");
        lista.insertarFinal(d);
        EXPECT_TRUE(h.insertar(d));
        EXPECT_FALSE(h.insertar(d));
    }
    EXPECT_TRUE(h.getCapacidad() > HashDocentes::CAPACIDAD_INICIAL);
    for (int i = 0; i < 60; ++i) EXPECT_NOTNULL(h.buscar(std::to_string(1000 + i)));
    EXPECT_TRUE(h.eliminar("1007"));
    EXPECT_NULL(h.buscar("1007"));
    lista.limpiarConObjetos();
}

TEST(BusquedaBinaria, HoraYGrupo) {
    ArbolRojoNegro t;
    ListaDoble<Asignatura*> r;
    EXPECT_EQ(0, BusquedaBinaria::buscar(t, 7, 0, r));
    int nrc = 10001;
    for (int g = 1; g <= 2; ++g)
        for (int n = 1; n <= 6; ++n)
            for (int k = 0; k < 2; ++k) t.insertar(new Asignatura(nrc++, "A", F(g, n)));
    EXPECT_EQ(4, BusquedaBinaria::buscar(t, 7, 0, r));
    EXPECT_EQ(2, BusquedaBinaria::buscar(t, 17, 2, r));
    EXPECT_EQ(0, BusquedaBinaria::buscar(t, 8, 0, r));
}

TEST(Grafo, RecorridosCruzanAmbosConjuntos) {
    Docente a("1", "Ana", "Uno"), b("2", "Beto", "Dos");
    Asignatura x(1, "X", F(1, 1)), y(2, "Y", F(1, 2)), z(3, "Z", F(1, 2));
    a.agregarAsignatura(&x); a.agregarAsignatura(&y); b.agregarAsignatura(&z);
    ListaDoble<Docente*> l;
    l.insertarFinal(&a); l.insertarFinal(&b);
    GrafoHorarios g;
    g.construir(l);
    std::ostringstream dfs, bfs, vacio;
    EXPECT_TRUE(g.dfs(1, 1, dfs));
    EXPECT_TRUE(g.bfs(1, 1, bfs));
    EXPECT_CONTIENE(dfs.str(), "Beto Dos");
    EXPECT_CONTIENE(bfs.str(), "Nivel 3");
    EXPECT_CONTIENE(bfs.str(), "Beto Dos");
    g.eliminarRelacion(&b, z.getFranja());
    std::ostringstream despues;
    g.dfs(1, 1, despues);
    EXPECT_TRUE(despues.str().find("Beto") == std::string::npos);
    EXPECT_FALSE(g.dfs(2, 6, vacio));
}
