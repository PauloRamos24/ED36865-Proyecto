#include "minitest.h"
#include "../src/model/Persona.h"
#include "../src/model/Asignatura.h"
#include "../src/model/Nodo.h"

// ---------- Persona ----------
TEST(Persona, GettersDelConstructor) {
    Persona p("1722249388", "Paulo", "Ramos");
    EXPECT_EQ(std::string("1722249388"), p.getCedula());
    EXPECT_EQ(std::string("Paulo"), p.getNombre());
    EXPECT_EQ(std::string("Ramos"), p.getApellido());
}
TEST(Persona, Setters) {
    Persona p("1", "a", "b");
    p.setCedula("2"); p.setNombre("Ana"); p.setApellido("Lopez");
    EXPECT_EQ(std::string("2"), p.getCedula());
    EXPECT_EQ(std::string("Ana"), p.getNombre());
    EXPECT_EQ(std::string("Lopez"), p.getApellido());
}
TEST(Persona, NombreCompleto) {
    Persona p("1", "Paulo Alejandro", "Ramos Vilca");
    EXPECT_EQ(std::string("Paulo Alejandro Ramos Vilca"), p.nombreCompleto());
    p.setNombre("Ana");
    EXPECT_EQ(std::string("Ana Ramos Vilca"), p.nombreCompleto());
}

// ---------- Asignatura ----------
TEST(Asignatura, DatosDelConstructor) {
    Asignatura a("2121", "EDO", FranjaHoraria::predefinida(1, 2));
    EXPECT_EQ(std::string("2121"), a.getNrc());
    EXPECT_EQ(std::string("EDO"), a.getNombre());
    EXPECT_EQ(2, a.getFranja().numero());
    EXPECT_EQ(1, a.getFranja().getGrupoDias());
}
TEST(Asignatura, EnlacesIniciales) {
    Asignatura a("2121", "EDO", FranjaHoraria());
    EXPECT_NULL(a.getSiguiente());
    EXPECT_NULL(a.getAnterior());
}
TEST(Asignatura, Setters) {
    Asignatura a("2121", "EDO", FranjaHoraria());
    a.setNrc("9999"); a.setNombre("Fisica"); a.setFranja(FranjaHoraria::predefinida(2, 4));
    EXPECT_EQ(std::string("9999"), a.getNrc());
    EXPECT_EQ(std::string("Fisica"), a.getNombre());
    EXPECT_EQ(4, a.getFranja().numero());
    EXPECT_EQ(2, a.getFranja().getGrupoDias());
}
TEST(Asignatura, Enlaces) {
    Asignatura a("1111", "A", FranjaHoraria());
    Asignatura b("2222", "B", FranjaHoraria());
    a.setSiguiente(&b);
    b.setAnterior(&a);
    EXPECT_TRUE(a.getSiguiente() == &b);
    EXPECT_TRUE(b.getAnterior() == &a);
}

// ---------- Nodo ----------
TEST(Nodo, GuardaElDocenteYEnlacesVacios) {
    Docente* d = new Docente("1722249388", "Paulo", "Ramos", "clave1");
    Nodo n(d);                                   // el nodo borra al docente
    EXPECT_TRUE(n.getDocente() == d);
    EXPECT_NULL(n.getSiguiente());
    EXPECT_NULL(n.getAnterior());
}
TEST(Nodo, Enlaces) {
    Nodo* a = new Nodo(new Docente("1", "Ana", "Lopez", "clave1"));
    Nodo* b = new Nodo(new Docente("2", "Beto", "Paz", "clave2"));
    a->setSiguiente(b);
    b->setAnterior(a);
    EXPECT_TRUE(a->getSiguiente() == b);
    EXPECT_TRUE(b->getAnterior() == a);
    delete a;
    delete b;
}
