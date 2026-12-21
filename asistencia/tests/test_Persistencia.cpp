#include "minitest.h"
#include "sandbox.h"
#include "../src/controller/Persistencia.h"
#include "../src/util/Texto.h"

// Cada prueba parte de una carpeta sin archivos (Sandbox::limpiar).
struct Limpio {
    Limpio()  { Sandbox::limpiar(); }
    ~Limpio() { Sandbox::limpiar(); }
};

static const char* LINEA_PAULO  = "1722249388|Paulo Alejandro|Ramos Vilca|paulo24|2121|EDO|1|1|2525|EDO|1|2";
static const char* LINEA_PABLO  = "1718598467|Pablo Adrian|Guzman Rodriguez|guzman123|6263|Estructura de Datos|1|3|5251|Fisica|2|3|8784|Metodos Numericos|2|2";

// ---------- cargarDocentes ----------
TEST(Persistencia, CargarSinArchivoNoFalla) {
    Limpio l; Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);
    EXPECT_NULL(lista.buscar("1722249388"));
}
TEST(Persistencia, CargarDocentesValidos) {
    Limpio l;
    Sandbox::escribir("docentes.txt", std::string(LINEA_PAULO) + "\r\n" + LINEA_PABLO + "\r\n");
    Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);

    Docente* paulo = lista.buscar("1722249388");
    ASSERT_NOTNULL(paulo);
    EXPECT_EQ(std::string("Paulo Alejandro Ramos Vilca"), paulo->nombreCompleto());
    EXPECT_TRUE(paulo->verificarContrasenia("paulo24"));
    EXPECT_EQ(2, paulo->getCantidadAsignaturas());
    EXPECT_EQ(std::string("2121"), paulo->obtenerAsignatura(0)->getNrc());
    EXPECT_EQ(1, paulo->obtenerAsignatura(0)->getFranja().numero());
    EXPECT_EQ(2, paulo->obtenerAsignatura(1)->getFranja().numero());

    Docente* pablo = lista.buscar("1718598467");
    ASSERT_NOTNULL(pablo);
    EXPECT_EQ(3, pablo->getCantidadAsignaturas());
    EXPECT_EQ(2, pablo->obtenerAsignatura(2)->getFranja().getGrupoDias());
}
TEST(Persistencia, CargarIgnoraLineasVaciasYEspacios) {
    Limpio l;
    Sandbox::escribir("docentes.txt", std::string("\n   \n  ") + LINEA_PAULO + "  \n\n");
    Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);
    EXPECT_NOTNULL(lista.buscar("1722249388"));
}
TEST(Persistencia, CargarIgnoraLineasCorruptas) {
    Limpio l;
    std::string corruptas =
        "1722249388|Paulo|Ramos|paulo24\n"                                   // sin asignaturas
        "1722249388|Paulo|Ramos|paulo24|2121|EDO|1\n"                        // asignatura incompleta
        "1722249389|Paulo|Ramos|paulo24|2121|EDO|1|1\n"                      // cedula invalida
        "1722249388|P|Ramos|paulo24|2121|EDO|1|1\n"                          // nombre invalido
        "1722249388|Paulo|Ramos|abc|2121|EDO|1|1\n"                          // contrasenia corta
        "1722249388|Paulo|Ramos|paulo24|12|EDO|1|1\n"                        // NRC invalido
        "1722249388|Paulo|Ramos|paulo24|2121|EDO|3|1\n"                      // grupo inexistente
        "1722249388|Paulo|Ramos|paulo24|2121|EDO|1|7\n"                      // franja inexistente
        "1722249388|Paulo|Ramos|paulo24|1111|A|1|1|2222|B|1|1\n"             // franjas cruzadas
        "1722249388|Paulo|Ramos|paulo24|1111|A|1|1|1111|B|1|2\n"             // NRC repetido
        "1722249388|Paulo|Ramos|paulo24|1111|A|1|1|2222|B|1|2|3333|C|1|3|4444|D|1|4\n";  // 4 asignaturas
    Sandbox::escribir("docentes.txt", corruptas);
    Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);
    EXPECT_NULL(lista.buscar("1722249388"));
}
TEST(Persistencia, CargarIgnoraCedulaRepetida) {
    Limpio l;
    Sandbox::escribir("docentes.txt",
        "1722249388|Paulo|Ramos|paulo24|2121|EDO|1|1\n"
        "1722249388|Otro|Nombre|otra123|3333|Fisica|2|2\n");
    Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);
    Docente* d = lista.buscar("1722249388");
    ASSERT_NOTNULL(d);
    EXPECT_EQ(std::string("Paulo Ramos"), d->nombreCompleto());     // se queda con el primero
}
TEST(Persistencia, CargarConservaLasValidasAunqueHayaCorruptas) {
    Limpio l;
    Sandbox::escribir("docentes.txt", std::string("basura\n") + LINEA_PAULO + "\n" + "otra|basura\n");
    Persistencia p; ListaDoble lista;
    p.cargarDocentes(lista);
    EXPECT_NOTNULL(lista.buscar("1722249388"));
}

// ---------- agregarDocente ----------
TEST(Persistencia, AgregarDocenteEscribeSuLinea) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo Alejandro", "Ramos Vilca", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    d.agregarAsignatura("2525", "EDO", FranjaHoraria::predefinida(1, 2));
    EXPECT_TRUE(p.agregarDocente(d));
    EXPECT_EQ(std::string(LINEA_PAULO) + "\n", Sandbox::leer("docentes.txt"));
}
TEST(Persistencia, AgregarDocenteAnadeAlFinal) {
    Limpio l; Persistencia p;
    Docente a("1722249388", "Paulo", "Ramos", "paulo24");
    a.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    Docente b("1718598467", "Pablo", "Guzman", "guzman123");
    b.agregarAsignatura("6263", "Fisica", FranjaHoraria::predefinida(2, 3));
    p.agregarDocente(a); p.agregarDocente(b);
    EXPECT_EQ(std::string("1722249388|Paulo|Ramos|paulo24|2121|EDO|1|1\n"
                          "1718598467|Pablo|Guzman|guzman123|6263|Fisica|2|3\n"),
              Sandbox::leer("docentes.txt"));
}
TEST(Persistencia, IdaYVueltaGuardarYCargar) {
    Limpio l; Persistencia p;
    Docente d("1718598467", "Pablo Adrian", "Guzman Rodriguez", "guzman123");
    d.agregarAsignatura("6263", "Estructura de Datos", FranjaHoraria::predefinida(1, 3));
    d.agregarAsignatura("5251", "Fisica", FranjaHoraria::predefinida(2, 3));
    p.agregarDocente(d);

    ListaDoble lista;
    p.cargarDocentes(lista);
    Docente* r = lista.buscar("1718598467");
    ASSERT_NOTNULL(r);
    EXPECT_EQ(std::string("Pablo Adrian Guzman Rodriguez"), r->nombreCompleto());
    EXPECT_EQ(2, r->getCantidadAsignaturas());
    EXPECT_EQ(std::string("Estructura de Datos"), r->obtenerAsignatura(0)->getNombre());
    EXPECT_EQ(std::string("Martes-Jueves 11:00 - 13:00"), r->obtenerAsignatura(1)->getFranja().aTexto());
}

// ---------- eliminarDocente ----------
TEST(Persistencia, EliminarDocenteQuitaSoloSuLinea) {
    Limpio l;
    Sandbox::escribir("docentes.txt", std::string(LINEA_PAULO) + "\n" + LINEA_PABLO + "\n");
    Persistencia p;
    EXPECT_TRUE(p.eliminarDocente("1722249388"));
    EXPECT_EQ(std::string(LINEA_PABLO) + "\n", Sandbox::leer("docentes.txt"));
    EXPECT_FALSE(Sandbox::existe("docentes.txt.tmp"));
}
TEST(Persistencia, EliminarDocenteInexistenteDejaElArchivoIgual) {
    Limpio l;
    Sandbox::escribir("docentes.txt", std::string(LINEA_PAULO) + "\n");
    Persistencia p;
    p.eliminarDocente("9999999999");
    EXPECT_EQ(std::string(LINEA_PAULO) + "\n", Sandbox::leer("docentes.txt"));
}
TEST(Persistencia, EliminarSinArchivoDevuelveFalso) {
    Limpio l; Persistencia p;
    EXPECT_FALSE(p.eliminarDocente("1722249388"));
}

// ---------- registros ----------
static RegistroAsistencia* nuevoRegistro(Docente& d, const Hora& entrada) {
    return new RegistroAsistencia(&d, d.getPrimeraAsignatura(), Fecha(6, 11, 2026), entrada);
}

TEST(Persistencia, AgregarYBuscarRegistro) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo", "Ramos", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    RegistroAsistencia* r = nuevoRegistro(d, Hora(7, 10, 0));
    EXPECT_TRUE(p.agregarRegistro(*r));

    std::string linea;
    EXPECT_TRUE(p.buscarRegistro("1722249388", "2121", "06/11/2026", linea));
    EXPECT_EQ(r->aLinea(), linea);
    delete r;
}
TEST(Persistencia, BuscarRegistroInexistente) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo", "Ramos", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    RegistroAsistencia* r = nuevoRegistro(d, Hora(7, 10, 0));
    p.agregarRegistro(*r);
    delete r;

    std::string linea = "intacta";
    EXPECT_FALSE(p.buscarRegistro("1722249388", "2121", "07/11/2026", linea));   // otra fecha
    EXPECT_FALSE(p.buscarRegistro("1722249388", "9999", "06/11/2026", linea));   // otro NRC
    EXPECT_FALSE(p.buscarRegistro("1718598467", "2121", "06/11/2026", linea));   // otra cedula
    EXPECT_EQ(std::string("intacta"), linea);
}
TEST(Persistencia, BuscarRegistroSinArchivo) {
    Limpio l; Persistencia p;
    std::string linea;
    EXPECT_FALSE(p.buscarRegistro("1722249388", "2121", "06/11/2026", linea));
}
TEST(Persistencia, RegistrarSalidaCompletaLaLinea) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo", "Ramos", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    RegistroAsistencia* r = nuevoRegistro(d, Hora(7, 10, 0));
    p.agregarRegistro(*r);
    delete r;

    EXPECT_TRUE(p.registrarSalida("1722249388", "2121", "06/11/2026", "08:56:00"));
    std::string linea;
    EXPECT_TRUE(p.buscarRegistro("1722249388", "2121", "06/11/2026", linea));
    EXPECT_EQ(std::string("08:56:00"), campo(linea, 7));
    EXPECT_EQ(std::string("Completo"), campo(linea, 8));
    EXPECT_EQ(std::string("07:10:00"), campo(linea, 6));          // la entrada no cambia
    EXPECT_FALSE(Sandbox::existe("registros.txt.tmp"));
}
TEST(Persistencia, RegistrarSalidaDosVecesFallaLaSegunda) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo", "Ramos", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    RegistroAsistencia* r = nuevoRegistro(d, Hora(7, 10, 0));
    p.agregarRegistro(*r);
    delete r;
    EXPECT_TRUE(p.registrarSalida("1722249388", "2121", "06/11/2026", "08:56:00"));
    EXPECT_FALSE(p.registrarSalida("1722249388", "2121", "06/11/2026", "08:58:00"));
    std::string linea;
    p.buscarRegistro("1722249388", "2121", "06/11/2026", linea);
    EXPECT_EQ(std::string("08:56:00"), campo(linea, 7));          // se conserva la primera salida
}
TEST(Persistencia, RegistrarSalidaSinEntradaFalla) {
    Limpio l; Persistencia p;
    Sandbox::escribir("registros.txt", "");
    EXPECT_FALSE(p.registrarSalida("1722249388", "2121", "06/11/2026", "08:56:00"));
    EXPECT_FALSE(Sandbox::existe("registros.txt.tmp"));
}
TEST(Persistencia, RegistrarSalidaSinArchivoFalla) {
    Limpio l; Persistencia p;
    EXPECT_FALSE(p.registrarSalida("1722249388", "2121", "06/11/2026", "08:56:00"));
}
TEST(Persistencia, RegistrarSalidaSoloAfectaAlRegistroIndicado) {
    Limpio l; Persistencia p;
    Docente d("1722249388", "Paulo", "Ramos", "paulo24");
    d.agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    d.agregarAsignatura("2525", "EDO", FranjaHoraria::predefinida(1, 2));
    RegistroAsistencia r1(&d, d.obtenerAsignatura(0), Fecha(6, 11, 2026), Hora(7, 5, 0));
    RegistroAsistencia r2(&d, d.obtenerAsignatura(1), Fecha(6, 11, 2026), Hora(9, 5, 0));
    p.agregarRegistro(r1); p.agregarRegistro(r2);

    EXPECT_TRUE(p.registrarSalida("1722249388", "2525", "06/11/2026", "10:50:00"));
    std::string l1, l2;
    p.buscarRegistro("1722249388", "2121", "06/11/2026", l1);
    p.buscarRegistro("1722249388", "2525", "06/11/2026", l2);
    EXPECT_EQ(std::string("-"), campo(l1, 7));
    EXPECT_EQ(std::string("En curso"), campo(l1, 8));
    EXPECT_EQ(std::string("10:50:00"), campo(l2, 7));
}
