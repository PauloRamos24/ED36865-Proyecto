#include "minitest.h"
#include "../src/util/Validador.h"

// ---------- esEnteroEnRango ----------
TEST(Validador, EnteroEnRangoValido) {
    EXPECT_TRUE(Validador::esEnteroEnRango("1", 1, 6));
    EXPECT_TRUE(Validador::esEnteroEnRango("6", 1, 6));
    EXPECT_TRUE(Validador::esEnteroEnRango("3", 1, 6));
}
TEST(Validador, EnteroFueraDeRango) {
    EXPECT_FALSE(Validador::esEnteroEnRango("0", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango("7", 1, 6));
}
TEST(Validador, EnteroFormatoInvalido) {
    EXPECT_FALSE(Validador::esEnteroEnRango("", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango("-1", -5, 5));
    EXPECT_FALSE(Validador::esEnteroEnRango("1.5", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango("a", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango(" 3", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango("3 ", 1, 6));
    EXPECT_FALSE(Validador::esEnteroEnRango("1234567890", 1, 2000000000));  // mas de 9 digitos
}

// ---------- esSiNo ----------
TEST(Validador, SiNo) {
    EXPECT_TRUE(Validador::esSiNo("s"));
    EXPECT_TRUE(Validador::esSiNo("S"));
    EXPECT_TRUE(Validador::esSiNo("n"));
    EXPECT_TRUE(Validador::esSiNo("N"));
    EXPECT_FALSE(Validador::esSiNo(""));
    EXPECT_FALSE(Validador::esSiNo("si"));
    EXPECT_FALSE(Validador::esSiNo("x"));
    EXPECT_FALSE(Validador::esSiNo(" s"));
}

// ---------- esCedula ----------
TEST(Validador, CedulaValida) {
    EXPECT_TRUE(Validador::esCedula("1722249388"));
    EXPECT_TRUE(Validador::esCedula("1718598467"));
    EXPECT_TRUE(Validador::esCedula("3012345678"));   // provincia 30 (ecuatorianos en el exterior)
}
TEST(Validador, CedulaDigitoVerificadorIncorrecto) {
    EXPECT_FALSE(Validador::esCedula("1722249389"));
    EXPECT_FALSE(Validador::esCedula("1722249380"));
}
TEST(Validador, CedulaProvinciaInvalida) {
    EXPECT_FALSE(Validador::esCedula("0012345674"));  // provincia 00
    EXPECT_FALSE(Validador::esCedula("2512345675"));  // provincia 25
}
TEST(Validador, CedulaTercerDigitoMayorOIgualA6) {
    EXPECT_FALSE(Validador::esCedula("1762249389"));  // tercer digito = 6 (digito verificador bueno)
}
TEST(Validador, CedulaFormatoInvalido) {
    EXPECT_FALSE(Validador::esCedula(""));
    EXPECT_FALSE(Validador::esCedula("172224938"));    // 9 digitos
    EXPECT_FALSE(Validador::esCedula("17222493888"));  // 11 digitos
    EXPECT_FALSE(Validador::esCedula("17222493a8"));
    EXPECT_FALSE(Validador::esCedula(" 1722249388"));
    EXPECT_FALSE(Validador::esCedula("1722249388 "));
}

// ---------- esNombre / esApellido ----------
TEST(Validador, NombreValido) {
    EXPECT_TRUE(Validador::esNombre("Paulo"));
    EXPECT_TRUE(Validador::esNombre("Paulo Alejandro"));
    EXPECT_TRUE(Validador::esNombre("Jose"));
    EXPECT_TRUE(Validador::esNombre("Mar\xC3\xAD" "a"));                 // Maria con tilde (UTF-8)
    EXPECT_TRUE(Validador::esNombre("Mu\xC3\xB1oz"));                 // enie
    EXPECT_TRUE(Validador::esNombre("Ping\xC3\xBCino"));              // u con dieresis
}
TEST(Validador, NombreInvalido) {
    EXPECT_FALSE(Validador::esNombre(""));
    EXPECT_FALSE(Validador::esNombre("A"));                           // minimo 2 letras
    EXPECT_FALSE(Validador::esNombre("Ana  Maria"));                  // doble espacio
    EXPECT_FALSE(Validador::esNombre(" Ana"));
    EXPECT_FALSE(Validador::esNombre("Ana "));
    EXPECT_FALSE(Validador::esNombre("Ana Maria Lopez"));             // 3 palabras
    EXPECT_FALSE(Validador::esNombre("Ana2"));
    EXPECT_FALSE(Validador::esNombre("Ana-Maria"));
    EXPECT_FALSE(Validador::esNombre("Ana|"));
}
TEST(Validador, NombreLimiteDeLongitud) {
    EXPECT_TRUE(Validador::esNombre(std::string(20, 'a')));
    EXPECT_FALSE(Validador::esNombre(std::string(21, 'a')));
    EXPECT_TRUE(Validador::esNombre(std::string(20, 'a') + " " + std::string(20, 'b')));
}
TEST(Validador, ApellidoIgualQueNombre) {
    EXPECT_TRUE(Validador::esApellido("Ramos Vilca"));
    EXPECT_TRUE(Validador::esApellido("Mu\xC3\xB1oz Pe\xC3\xB1" "a"));
    EXPECT_TRUE(Validador::esApellido(std::string(20, 'a') + " " + std::string(20, 'b')));
    EXPECT_FALSE(Validador::esApellido("Ramos"));                     // un solo apellido: no se acepta
    EXPECT_FALSE(Validador::esApellido("Caceres"));
    EXPECT_FALSE(Validador::esApellido("Ramos Vilca Perez"));         // 3 palabras
    EXPECT_FALSE(Validador::esApellido("Ramos  Vilca"));              // doble espacio
    EXPECT_FALSE(Validador::esApellido(" Ramos Vilca"));
    EXPECT_FALSE(Validador::esApellido("Ramos Vilca "));
    EXPECT_FALSE(Validador::esApellido("Ramos Vilc4"));
    EXPECT_FALSE(Validador::esApellido("Ramos A"));                   // minimo 2 letras
    EXPECT_FALSE(Validador::esApellido(""));
    // para leer datos viejos se admite 1 o 2 apellidos
    EXPECT_TRUE(Validador::esApellidoGuardado("Ramos"));
    EXPECT_TRUE(Validador::esApellidoGuardado("Ramos Vilca"));
    EXPECT_FALSE(Validador::esApellidoGuardado("Ramos Vilca Perez"));
}

// ---------- esNrc ----------
TEST(Validador, Nrc) {
    EXPECT_TRUE(Validador::esNrc("1234"));
    EXPECT_TRUE(Validador::esNrc("123456"));
    EXPECT_FALSE(Validador::esNrc("123"));
    EXPECT_FALSE(Validador::esNrc("1234567"));
    EXPECT_FALSE(Validador::esNrc("12a4"));
    EXPECT_FALSE(Validador::esNrc(""));
    EXPECT_FALSE(Validador::esNrc(" 1234"));
}

// ---------- esNombreAsignatura ----------
TEST(Validador, NombreAsignaturaValido) {
    EXPECT_TRUE(Validador::esNombreAsignatura("EDO"));
    EXPECT_TRUE(Validador::esNombreAsignatura("Estructura de Datos"));
    EXPECT_TRUE(Validador::esNombreAsignatura("Calculo 2"));
    EXPECT_TRUE(Validador::esNombreAsignatura("C\xC3\xA1lculo"));
}
TEST(Validador, NombreAsignaturaInvalido) {
    EXPECT_FALSE(Validador::esNombreAsignatura(""));
    EXPECT_FALSE(Validador::esNombreAsignatura("1234"));              // sin letras
    EXPECT_FALSE(Validador::esNombreAsignatura("Fisica  1"));         // doble espacio
    EXPECT_FALSE(Validador::esNombreAsignatura(" Fisica"));
    EXPECT_FALSE(Validador::esNombreAsignatura("Fisica "));
    EXPECT_FALSE(Validador::esNombreAsignatura("Fisica|1"));
    EXPECT_FALSE(Validador::esNombreAsignatura("Fisica-1"));
}
TEST(Validador, NombreAsignaturaLimiteDeLongitud) {
    EXPECT_TRUE(Validador::esNombreAsignatura(std::string(50, 'a')));
    EXPECT_FALSE(Validador::esNombreAsignatura(std::string(51, 'a')));
}

// ---------- esHora ----------
TEST(Validador, HoraValida) {
    EXPECT_TRUE(Validador::esHora("00:00"));
    EXPECT_TRUE(Validador::esHora("07:05"));
    EXPECT_TRUE(Validador::esHora("23:59"));
    EXPECT_TRUE(Validador::esHora("07:05:30"));
    EXPECT_TRUE(Validador::esHora("23:59:59"));
}
TEST(Validador, HoraInvalida) {
    EXPECT_FALSE(Validador::esHora(""));
    EXPECT_FALSE(Validador::esHora("24:00"));
    EXPECT_FALSE(Validador::esHora("12:60"));
    EXPECT_FALSE(Validador::esHora("12:30:60"));
    EXPECT_FALSE(Validador::esHora("7:05"));                          // falta el cero
    EXPECT_FALSE(Validador::esHora("07:5"));
    EXPECT_FALSE(Validador::esHora("07-05"));
    EXPECT_FALSE(Validador::esHora("07:05:"));
    EXPECT_FALSE(Validador::esHora(" 07:05"));
    EXPECT_FALSE(Validador::esHora("07:05 "));
}

// ---------- esFecha ----------
TEST(Validador, FechaValida) {
    EXPECT_TRUE(Validador::esFecha("01/01/2000"));
    EXPECT_TRUE(Validador::esFecha("06/11/2026"));
    EXPECT_TRUE(Validador::esFecha("31/12/2100"));
    EXPECT_TRUE(Validador::esFecha("01/01/1900"));
}
TEST(Validador, FechaAnoBisiesto) {
    EXPECT_TRUE(Validador::esFecha("29/02/2024"));    // divisible entre 4
    EXPECT_TRUE(Validador::esFecha("29/02/2000"));    // divisible entre 400
    EXPECT_FALSE(Validador::esFecha("29/02/2023"));
    EXPECT_FALSE(Validador::esFecha("29/02/1900"));   // divisible entre 100 pero no entre 400
    EXPECT_FALSE(Validador::esFecha("29/02/2100"));
}
TEST(Validador, FechaDiasPorMes) {
    EXPECT_TRUE(Validador::esFecha("30/04/2026"));
    EXPECT_FALSE(Validador::esFecha("31/04/2026"));
    EXPECT_TRUE(Validador::esFecha("31/01/2026"));
    EXPECT_FALSE(Validador::esFecha("32/01/2026"));
    EXPECT_FALSE(Validador::esFecha("00/01/2026"));
    EXPECT_FALSE(Validador::esFecha("01/00/2026"));
    EXPECT_FALSE(Validador::esFecha("01/13/2026"));
}
TEST(Validador, FechaRangoDeAnos) {
    EXPECT_FALSE(Validador::esFecha("31/12/1899"));
    EXPECT_FALSE(Validador::esFecha("01/01/2101"));
}
TEST(Validador, FechaFormatoInvalido) {
    EXPECT_FALSE(Validador::esFecha(""));
    EXPECT_FALSE(Validador::esFecha("1/1/2026"));
    EXPECT_FALSE(Validador::esFecha("01-01-2026"));
    EXPECT_FALSE(Validador::esFecha("01/01/26"));
    EXPECT_FALSE(Validador::esFecha("2026/01/01"));
    EXPECT_FALSE(Validador::esFecha("aa/bb/cccc"));
    EXPECT_FALSE(Validador::esFecha(" 01/01/2026"));
}
