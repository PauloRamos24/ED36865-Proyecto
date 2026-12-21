#include "minitest.h"
#include "../src/model/ListaDoble.h"

static Docente* doc(const std::string& cedula, const std::string& nombre = "Ana") {
    return new Docente(cedula, nombre, "Lopez", "clave123");
}

TEST(ListaDoble, VaciaNoEncuentraNada) {
    ListaDoble l;
    EXPECT_NULL(l.buscar("1"));
    EXPECT_FALSE(l.eliminar("1"));
}
TEST(ListaDoble, InsertarYBuscar) {
    ListaDoble l;
    Docente* a = doc("1"); Docente* b = doc("2"); Docente* c = doc("3");
    l.insertar(a); l.insertar(b); l.insertar(c);
    EXPECT_TRUE(l.buscar("1") == a);
    EXPECT_TRUE(l.buscar("2") == b);
    EXPECT_TRUE(l.buscar("3") == c);
    EXPECT_NULL(l.buscar("4"));
}
TEST(ListaDoble, EliminarElPrimero) {
    ListaDoble l;
    l.insertar(doc("1")); l.insertar(doc("2")); l.insertar(doc("3"));
    EXPECT_TRUE(l.eliminar("1"));
    EXPECT_NULL(l.buscar("1"));
    EXPECT_NOTNULL(l.buscar("2"));
    EXPECT_NOTNULL(l.buscar("3"));
}
TEST(ListaDoble, EliminarElDelMedio) {
    ListaDoble l;
    l.insertar(doc("1")); l.insertar(doc("2")); l.insertar(doc("3"));
    EXPECT_TRUE(l.eliminar("2"));
    EXPECT_NULL(l.buscar("2"));
    EXPECT_NOTNULL(l.buscar("1"));
    EXPECT_NOTNULL(l.buscar("3"));
}
TEST(ListaDoble, EliminarElUltimoYSeguirInsertando) {
    ListaDoble l;
    l.insertar(doc("1")); l.insertar(doc("2"));
    EXPECT_TRUE(l.eliminar("2"));
    EXPECT_NULL(l.buscar("2"));
    l.insertar(doc("3"));                         // la cola debe haberse actualizado bien
    EXPECT_NOTNULL(l.buscar("3"));
    EXPECT_NOTNULL(l.buscar("1"));
}
TEST(ListaDoble, EliminarElUnicoDejaLaListaVaciaYUtilizable) {
    ListaDoble l;
    l.insertar(doc("1"));
    EXPECT_TRUE(l.eliminar("1"));
    EXPECT_NULL(l.buscar("1"));
    l.insertar(doc("2"));
    EXPECT_NOTNULL(l.buscar("2"));
}
TEST(ListaDoble, EliminarInexistenteDevuelveFalso) {
    ListaDoble l;
    l.insertar(doc("1"));
    EXPECT_FALSE(l.eliminar("99"));
    EXPECT_NOTNULL(l.buscar("1"));
}
TEST(ListaDoble, EliminarDosVecesLaMismaCedula) {
    ListaDoble l;
    l.insertar(doc("1"));
    EXPECT_TRUE(l.eliminar("1"));
    EXPECT_FALSE(l.eliminar("1"));
}
TEST(ListaDoble, MostrarVacia) {
    ListaDoble l;
    std::string salida;
    { minitest::CapturaSalida cap; l.mostrar(); salida = cap.texto(); }
    EXPECT_CONTIENE(salida, "No hay docentes registrados.");
}
TEST(ListaDoble, MostrarEnOrdenDeInsercion) {
    ListaDoble l;
    l.insertar(doc("1111111111", "Ana")); l.insertar(doc("2222222222", "Beto"));
    std::string salida;
    { minitest::CapturaSalida cap; l.mostrar(); salida = cap.texto(); }
    std::size_t p1 = salida.find("1111111111"), p2 = salida.find("2222222222");
    EXPECT_TRUE(p1 != std::string::npos && p2 != std::string::npos);
    EXPECT_TRUE(p1 < p2);
}
TEST(ListaDoble, ElDocenteBuscadoConservaSusAsignaturas) {
    ListaDoble l;
    Docente* d = doc("1");
    d->agregarAsignatura("1111", "A", FranjaHoraria::predefinida(1, 1));
    l.insertar(d);
    Docente* r = l.buscar("1");
    ASSERT_NOTNULL(r);
    EXPECT_EQ(1, r->getCantidadAsignaturas());
}
