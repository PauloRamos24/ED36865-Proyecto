#include "minitest.h"
#include "../src/model/Docente.h"

static Docente* nuevoDocente() { return new Docente("1722249388", "Paulo", "Ramos", "paulo24"); }

TEST(Docente, DatosIniciales) {
    Docente* d = nuevoDocente();
    EXPECT_EQ(std::string("1722249388"), d->getCedula());
    EXPECT_EQ(std::string("Paulo Ramos"), d->nombreCompleto());
    EXPECT_EQ(std::string("paulo24"), d->getContrasenia());
    EXPECT_EQ(0, d->getCantidadAsignaturas());
    EXPECT_NULL(d->getPrimeraAsignatura());
    EXPECT_TRUE(d->puedeAgregarAsignatura());
    delete d;
}
TEST(Docente, VerificarContrasenia) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->verificarContrasenia("paulo24"));
    EXPECT_FALSE(d->verificarContrasenia("PAULO24"));    // distingue mayusculas
    EXPECT_FALSE(d->verificarContrasenia(""));
    EXPECT_FALSE(d->verificarContrasenia("paulo24 "));
    d->setContrasenia("nueva123");
    EXPECT_TRUE(d->verificarContrasenia("nueva123"));
    EXPECT_FALSE(d->verificarContrasenia("paulo24"));
    delete d;
}
TEST(Docente, AgregarUnaAsignatura) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1)));
    EXPECT_EQ(1, d->getCantidadAsignaturas());
    ASSERT_NOTNULL(d->getPrimeraAsignatura());
    EXPECT_EQ(std::string("2121"), d->getPrimeraAsignatura()->getNrc());
    EXPECT_NULL(d->getPrimeraAsignatura()->getSiguiente());
    EXPECT_NULL(d->getPrimeraAsignatura()->getAnterior());
    delete d;
}
TEST(Docente, AsignaturasQuedanEnlazadasEnOrden) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1)));
    EXPECT_TRUE(d->agregarAsignatura("2222", "B", FranjaHoraria::predefinida(1, 2)));
    EXPECT_TRUE(d->agregarAsignatura("3333", "C", FranjaHoraria::predefinida(1, 3)));
    Asignatura* a = d->obtenerAsignatura(0);
    Asignatura* b = d->obtenerAsignatura(1);
    Asignatura* c = d->obtenerAsignatura(2);
    ASSERT_NOTNULL(a); ASSERT_NOTNULL(b); ASSERT_NOTNULL(c);
    EXPECT_TRUE(a->getSiguiente() == b);
    EXPECT_TRUE(b->getSiguiente() == c);
    EXPECT_NULL(c->getSiguiente());
    EXPECT_TRUE(c->getAnterior() == b);
    EXPECT_TRUE(b->getAnterior() == a);
    EXPECT_NULL(a->getAnterior());
    delete d;
}
TEST(Docente, MaximoTresAsignaturas) {
    Docente* d = nuevoDocente();
    EXPECT_EQ(3, Docente::MAX_ASIGNATURAS);
    EXPECT_TRUE(d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1)));
    EXPECT_TRUE(d->agregarAsignatura("2222", "B", FranjaHoraria::predefinida(1, 2)));
    EXPECT_TRUE(d->puedeAgregarAsignatura());
    EXPECT_TRUE(d->agregarAsignatura("3333", "C", FranjaHoraria::predefinida(1, 3)));
    EXPECT_FALSE(d->puedeAgregarAsignatura());
    EXPECT_FALSE(d->agregarAsignatura("4444", "D", FranjaHoraria::predefinida(1, 4)));
    EXPECT_EQ(3, d->getCantidadAsignaturas());
    EXPECT_NULL(d->obtenerAsignatura(3));
    delete d;
}
TEST(Docente, NrcRepetidoSeRechaza) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1)));
    EXPECT_FALSE(d->agregarAsignatura("1111", "B", FranjaHoraria::predefinida(1, 2)));
    EXPECT_EQ(1, d->getCantidadAsignaturas());
    delete d;
}
TEST(Docente, FranjaCruzadaSeRechaza) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1)));
    EXPECT_FALSE(d->agregarAsignatura("2222", "B", FranjaHoraria::predefinida(1, 1)));
    EXPECT_EQ(1, d->getCantidadAsignaturas());
    delete d;
}
TEST(Docente, MismaFranjaEnOtroGrupoDeDiasSeAcepta) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1)));
    EXPECT_TRUE(d->agregarAsignatura("2222", "B", FranjaHoraria::predefinida(2, 1)));
    EXPECT_EQ(2, d->getCantidadAsignaturas());
    delete d;
}
TEST(Docente, TieneNrc) {
    Docente* d = nuevoDocente();
    d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1));
    EXPECT_TRUE(d->tieneNrc("1111"));
    EXPECT_FALSE(d->tieneNrc("9999"));
    EXPECT_FALSE(d->tieneNrc(""));
    delete d;
}
TEST(Docente, FranjaLibre) {
    Docente* d = nuevoDocente();
    EXPECT_TRUE(d->franjaLibre(FranjaHoraria::predefinida(1, 1)));      // sin asignaturas
    d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1));
    EXPECT_FALSE(d->franjaLibre(FranjaHoraria::predefinida(1, 1)));
    EXPECT_TRUE(d->franjaLibre(FranjaHoraria::predefinida(1, 2)));
    EXPECT_TRUE(d->franjaLibre(FranjaHoraria::predefinida(2, 1)));
    delete d;
}
TEST(Docente, ObtenerAsignaturaFueraDeRango) {
    Docente* d = nuevoDocente();
    d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1));
    EXPECT_NOTNULL(d->obtenerAsignatura(0));
    EXPECT_NULL(d->obtenerAsignatura(1));
    EXPECT_NULL(d->obtenerAsignatura(10));
    delete d;
}
TEST(Docente, MostrarImprimeDatosYAsignaturas) {
    Docente* d = nuevoDocente();
    d->agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
    std::string salida;
    { minitest::CapturaSalida cap; d->mostrar(); salida = cap.texto(); }
    EXPECT_CONTIENE(salida, "1722249388");
    EXPECT_CONTIENE(salida, "Paulo Ramos");
    EXPECT_CONTIENE(salida, "Asignaturas (1/3)");
    EXPECT_CONTIENE(salida, "1. [2121] EDO");
    EXPECT_CONTIENE(salida, "Lunes-Miercoles-Viernes 07:00 - 09:00");
    delete d;
}
TEST(Docente, MostrarAsignaturasNumeraDesdeUno) {
    Docente* d = nuevoDocente();
    d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1));
    d->agregarAsignatura("2222", "B", FranjaHoraria::predefinida(1, 2));
    std::string salida;
    { minitest::CapturaSalida cap; d->mostrarAsignaturas(); salida = cap.texto(); }
    EXPECT_CONTIENE(salida, "1. [1111] A");
    EXPECT_CONTIENE(salida, "2. [2222] B");
    delete d;
}
