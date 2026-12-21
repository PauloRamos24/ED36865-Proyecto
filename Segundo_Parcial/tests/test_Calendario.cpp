#include "minitest.h"
#include "../src/model/CalendarioAcademico.h"

TEST(Calendario, LimitesDelPeriodo) {
    EXPECT_TRUE(CalendarioAcademico::enPeriodo(Fecha(28, 9, 2026)));    // primer dia de clases
    EXPECT_TRUE(CalendarioAcademico::enPeriodo(Fecha(5, 2, 2027)));     // ultimo dia de clases
    EXPECT_FALSE(CalendarioAcademico::enPeriodo(Fecha(27, 9, 2026)));
    EXPECT_FALSE(CalendarioAcademico::enPeriodo(Fecha(6, 2, 2027)));
    EXPECT_FALSE(CalendarioAcademico::enPeriodo(Fecha(14, 12, 2025)));
    EXPECT_FALSE(CalendarioAcademico::enPeriodo(Fecha(1, 3, 2027)));
}

TEST(Calendario, FechaNormalEsValida) {
    EXPECT_EQ(std::string(""), CalendarioAcademico::validar(Fecha(28, 9, 2026)));
    EXPECT_EQ(std::string(""), CalendarioAcademico::validar(Fecha(14, 12, 2026)));
    EXPECT_EQ(std::string(""), CalendarioAcademico::validar(Fecha(5, 2, 2027)));
}

TEST(Calendario, FueraDelPeriodoSeRechaza) {
    EXPECT_CONTIENE(CalendarioAcademico::validar(Fecha(1, 9, 2026)), "fuera del periodo academico");
    EXPECT_CONTIENE(CalendarioAcademico::validar(Fecha(8, 2, 2027)), "28/09/2026 al 05/02/2027");
}

TEST(Calendario, FeriadosSeRechazan) {
    EXPECT_EQ(std::string("Independencia de Guayaquil"), CalendarioAcademico::feriado(Fecha(9, 10, 2026)));
    EXPECT_EQ(std::string("Dia de los difuntos"), CalendarioAcademico::feriado(Fecha(2, 11, 2026)));
    EXPECT_EQ(std::string("Independencia de Cuenca"), CalendarioAcademico::feriado(Fecha(3, 11, 2026)));
    EXPECT_EQ(std::string("Fundacion de Quito"), CalendarioAcademico::feriado(Fecha(7, 12, 2026)));
    EXPECT_EQ(std::string("Navidad"), CalendarioAcademico::feriado(Fecha(25, 12, 2026)));
    EXPECT_EQ(std::string("Ano Nuevo"), CalendarioAcademico::feriado(Fecha(1, 1, 2027)));
    EXPECT_EQ(std::string(""), CalendarioAcademico::feriado(Fecha(10, 10, 2026)));
    EXPECT_CONTIENE(CalendarioAcademico::validar(Fecha(9, 10, 2026)), "es feriado");
    EXPECT_CONTIENE(CalendarioAcademico::validar(Fecha(2, 11, 2026)), "Dia de los difuntos");
}

TEST(Calendario, VacacionesDeNavidad) {
    const int dias[] = {24, 28, 29, 30, 31};
    for (int d : dias) EXPECT_NE(std::string(""), CalendarioAcademico::validar(Fecha(d, 12, 2026)));
    EXPECT_EQ(std::string(""), CalendarioAcademico::validar(Fecha(23, 12, 2026)));
    EXPECT_EQ(std::string(""), CalendarioAcademico::validar(Fecha(4, 1, 2027)));   // regreso a clases
}
