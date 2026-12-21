#include "minitest.h"
#include "../src/model/Fecha.h"

TEST(Fecha, ConstructorPorDefecto) {
    Fecha f;
    EXPECT_EQ(1, f.getDia());
    EXPECT_EQ(1, f.getMes());
    EXPECT_EQ(2000, f.getAno());
}
TEST(Fecha, GettersYSetters) {
    Fecha f(6, 11, 2026);
    EXPECT_EQ(6, f.getDia());
    EXPECT_EQ(11, f.getMes());
    EXPECT_EQ(2026, f.getAno());
    f.setDia(1); f.setMes(2); f.setAno(2030);
    EXPECT_EQ(1, f.getDia());
    EXPECT_EQ(2, f.getMes());
    EXPECT_EQ(2030, f.getAno());
}
TEST(Fecha, ATextoRellenaConCeros) {
    EXPECT_EQ(std::string("06/11/2026"), Fecha(6, 11, 2026).aTexto());
    EXPECT_EQ(std::string("01/01/2000"), Fecha().aTexto());
    EXPECT_EQ(std::string("05/03/0999"), Fecha(5, 3, 999).aTexto());
}
TEST(Fecha, DiaSemanaConocidos) {
    EXPECT_EQ(6, Fecha(1, 1, 2000).diaSemana());     // sabado
    EXPECT_EQ(5, Fecha(6, 11, 2026).diaSemana());    // viernes
    EXPECT_EQ(4, Fecha(29, 2, 2024).diaSemana());    // jueves
    EXPECT_EQ(1, Fecha(1, 3, 2027).diaSemana());     // lunes
    EXPECT_EQ(0, Fecha(8, 11, 2026).diaSemana());    // domingo
}
TEST(Fecha, DiaSemanaSieteDiasConsecutivos) {
    // 01/11/2026 es domingo: 0,1,2,3,4,5,6
    for (int i = 0; i < 7; ++i)
        EXPECT_EQ(i, Fecha(1 + i, 11, 2026).diaSemana());
}
TEST(Fecha, DiaSemanaTodosLosMesesDelPeriodoAcademico) {
    // Fechas del calendario ESPE SII-2026 (28/09/2026 es lunes; ver octubre y diciembre)
    EXPECT_EQ(1, Fecha(28, 9, 2026).diaSemana());    // lunes, inicio de clases
    EXPECT_EQ(1, Fecha(5, 10, 2026).diaSemana());    // lunes
    EXPECT_EQ(5, Fecha(9, 10, 2026).diaSemana());    // viernes (Independencia de Guayaquil)
    EXPECT_EQ(1, Fecha(2, 11, 2026).diaSemana());    // lunes (Dia de los difuntos)
    EXPECT_EQ(1, Fecha(7, 12, 2026).diaSemana());    // lunes (Fundacion de Quito)
    EXPECT_EQ(1, Fecha(14, 12, 2026).diaSemana());   // lunes
    EXPECT_EQ(5, Fecha(25, 12, 2026).diaSemana());   // viernes (Navidad)
    EXPECT_EQ(5, Fecha(1, 1, 2027).diaSemana());     // viernes (Ano Nuevo)
    EXPECT_EQ(5, Fecha(5, 2, 2027).diaSemana());     // viernes, ultimo dia de clases
}
TEST(Fecha, NombreDia) {
    EXPECT_EQ(std::string("domingo"), Fecha::nombreDia(0));
    EXPECT_EQ(std::string("lunes"), Fecha::nombreDia(1));
    EXPECT_EQ(std::string("martes"), Fecha::nombreDia(2));
    EXPECT_EQ(std::string("miercoles"), Fecha::nombreDia(3));
    EXPECT_EQ(std::string("jueves"), Fecha::nombreDia(4));
    EXPECT_EQ(std::string("viernes"), Fecha::nombreDia(5));
    EXPECT_EQ(std::string("sabado"), Fecha::nombreDia(6));
}
TEST(Fecha, DesdeTextoValido) {
    Fecha f;
    EXPECT_TRUE(Fecha::desdeTexto("29/02/2024", f));
    EXPECT_EQ(29, f.getDia());
    EXPECT_EQ(2, f.getMes());
    EXPECT_EQ(2024, f.getAno());
}
TEST(Fecha, DesdeTextoInvalidoNoModificaElResultado) {
    Fecha f(5, 5, 2005);
    EXPECT_FALSE(Fecha::desdeTexto("31/04/2026", f));
    EXPECT_FALSE(Fecha::desdeTexto("29/02/2023", f));
    EXPECT_FALSE(Fecha::desdeTexto("hola", f));
    EXPECT_FALSE(Fecha::desdeTexto("", f));
    EXPECT_EQ(5, f.getDia());
    EXPECT_EQ(5, f.getMes());
    EXPECT_EQ(2005, f.getAno());
}
TEST(Fecha, IdaYVueltaTextoFecha) {
    Fecha f;
    EXPECT_TRUE(Fecha::desdeTexto(Fecha(6, 11, 2026).aTexto(), f));
    EXPECT_EQ(std::string("06/11/2026"), f.aTexto());
}
TEST(Fecha, HoyDevuelveUnaFechaValida) {
    Fecha f = Fecha::hoy();
    EXPECT_TRUE(f.getDia() >= 1 && f.getDia() <= 31);
    EXPECT_TRUE(f.getMes() >= 1 && f.getMes() <= 12);
    EXPECT_TRUE(f.getAno() >= 2024);
}
