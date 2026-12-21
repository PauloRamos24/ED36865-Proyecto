#include "minitest.h"
#include "../src/util/Texto.h"
#include "../src/util/Consola.h"

TEST(Texto, RecortarQuitaEspaciosYSaltos) {
    EXPECT_EQ(std::string("hola"), recortar("  hola  "));
    EXPECT_EQ(std::string("hola"), recortar("\t\r\nhola\r\n"));
    EXPECT_EQ(std::string("a b"), recortar(" a b "));
}
TEST(Texto, RecortarCasosLimite) {
    EXPECT_EQ(std::string(""), recortar(""));
    EXPECT_EQ(std::string(""), recortar("   \r\n\t"));
    EXPECT_EQ(std::string("x"), recortar("x"));
}

TEST(Texto, ContarCampos) {
    EXPECT_EQ(1, contarCampos(""));
    EXPECT_EQ(1, contarCampos("abc"));
    EXPECT_EQ(3, contarCampos("a|b|c"));
    EXPECT_EQ(3, contarCampos("a||c"));
    EXPECT_EQ(2, contarCampos("a|"));
    EXPECT_EQ(3, contarCampos("a,b,c", ','));
}

TEST(Texto, CampoPorIndice) {
    EXPECT_EQ(std::string("a"), campo("a|b|c", 0));
    EXPECT_EQ(std::string("b"), campo("a|b|c", 1));
    EXPECT_EQ(std::string("c"), campo("a|b|c", 2));
}
TEST(Texto, CampoVacioYFueraDeRango) {
    EXPECT_EQ(std::string(""), campo("a||c", 1));
    EXPECT_EQ(std::string(""), campo("a|b|c", 3));
    EXPECT_EQ(std::string(""), campo("a|b|c", -1));
    EXPECT_EQ(std::string(""), campo("", 0));
    EXPECT_EQ(std::string("b"), campo("a,b,c", 1, ','));
}

TEST(Texto, ReemplazarCampo) {
    EXPECT_EQ(std::string("a|X|c"), reemplazarCampo("a|b|c", 1, "X"));
    EXPECT_EQ(std::string("X|b|c"), reemplazarCampo("a|b|c", 0, "X"));
    EXPECT_EQ(std::string("a|b|X"), reemplazarCampo("a|b|c", 2, "X"));
    EXPECT_EQ(std::string("a||c"),  reemplazarCampo("a|b|c", 1, ""));
}
TEST(Texto, ReemplazarCampoFueraDeRangoNoCambiaNada) {
    EXPECT_EQ(std::string("a|b|c"), reemplazarCampo("a|b|c", 5, "X"));
}

TEST(Consola, ContieneCtrlZ) {
    EXPECT_TRUE(Consola::contieneCtrlZ(std::string("abc\x1a")));
    EXPECT_TRUE(Consola::contieneCtrlZ(std::string("\x1a")));
    EXPECT_TRUE(Consola::contieneCtrlZ(std::string("a\x1a" "b")));
    EXPECT_FALSE(Consola::contieneCtrlZ("abc"));
    EXPECT_FALSE(Consola::contieneCtrlZ(""));
}
TEST(Consola, HuboCtrlCEsFalsoPorDefectoYLimpiaLaMarca) {
    EXPECT_FALSE(Consola::huboCtrlC());
    EXPECT_FALSE(Consola::huboCtrlC());
}
