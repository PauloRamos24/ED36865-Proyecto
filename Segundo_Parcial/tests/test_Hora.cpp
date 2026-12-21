#include "minitest.h"
#include "../src/model/Hora.h"

TEST(Hora, ConstructorPorDefecto) {
    Hora h;
    EXPECT_EQ(0, h.getHora());
    EXPECT_EQ(0, h.getMinuto());
    EXPECT_EQ(0, h.getSegundo());
}
TEST(Hora, GettersYSetters) {
    Hora h(7, 5, 30);
    EXPECT_EQ(7, h.getHora());
    EXPECT_EQ(5, h.getMinuto());
    EXPECT_EQ(30, h.getSegundo());
    h.setHora(10); h.setMinuto(20); h.setSegundo(40);
    EXPECT_EQ(10, h.getHora());
    EXPECT_EQ(20, h.getMinuto());
    EXPECT_EQ(40, h.getSegundo());
}
TEST(Hora, TotalSegundos) {
    EXPECT_EQ(0, Hora(0, 0, 0).totalSegundos());
    EXPECT_EQ(1, Hora(0, 0, 1).totalSegundos());
    EXPECT_EQ(3600, Hora(1, 0, 0).totalSegundos());
    EXPECT_EQ(25230, Hora(7, 0, 30).totalSegundos());
    EXPECT_EQ(86399, Hora(23, 59, 59).totalSegundos());
}
TEST(Hora, SumarSegundos) {
    Hora r = Hora(7, 0, 0).sumarSegundos(3661);
    EXPECT_EQ(8, r.getHora());
    EXPECT_EQ(1, r.getMinuto());
    EXPECT_EQ(1, r.getSegundo());
}
TEST(Hora, SumarSegundosNegativos) {
    Hora r = Hora(8, 0, 0).sumarSegundos(-1);
    EXPECT_EQ(7, r.getHora());
    EXPECT_EQ(59, r.getMinuto());
    EXPECT_EQ(59, r.getSegundo());
}
TEST(Hora, SumarCeroNoCambia) {
    EXPECT_EQ(std::string("07:10:05"), Hora(7, 10, 5).sumarSegundos(0).aTexto());
}
TEST(Hora, SumarSegundosNoModificaElOriginal) {
    Hora h(7, 0, 0);
    h.sumarSegundos(60);
    EXPECT_EQ(25200, h.totalSegundos());
}
TEST(Hora, ATextoRellenaConCeros) {
    EXPECT_EQ(std::string("07:05:03"), Hora(7, 5, 3).aTexto());
    EXPECT_EQ(std::string("00:00:00"), Hora().aTexto());
    EXPECT_EQ(std::string("23:59:59"), Hora(23, 59, 59).aTexto());
}
TEST(Hora, ATextoCorto) {
    EXPECT_EQ(std::string("07:05"), Hora(7, 5, 3).aTextoCorto());
    EXPECT_EQ(std::string("19:00"), Hora(19, 0, 0).aTextoCorto());
}
TEST(Hora, DesdeTextoHHMM) {
    Hora h;
    EXPECT_TRUE(Hora::desdeTexto("07:05", h));
    EXPECT_EQ(7, h.getHora());
    EXPECT_EQ(5, h.getMinuto());
    EXPECT_EQ(0, h.getSegundo());
}
TEST(Hora, DesdeTextoHHMMSS) {
    Hora h;
    EXPECT_TRUE(Hora::desdeTexto("13:45:59", h));
    EXPECT_EQ(13, h.getHora());
    EXPECT_EQ(45, h.getMinuto());
    EXPECT_EQ(59, h.getSegundo());
}
TEST(Hora, DesdeTextoInvalidoNoModificaElResultado) {
    Hora h(1, 2, 3);
    EXPECT_FALSE(Hora::desdeTexto("25:00", h));
    EXPECT_FALSE(Hora::desdeTexto("", h));
    EXPECT_FALSE(Hora::desdeTexto("abc", h));
    EXPECT_EQ(1, h.getHora());
    EXPECT_EQ(2, h.getMinuto());
    EXPECT_EQ(3, h.getSegundo());
}
TEST(Hora, AhoraDevuelveUnaHoraValida) {
    Hora h = Hora::ahora();
    EXPECT_TRUE(h.getHora() >= 0 && h.getHora() <= 23);
    EXPECT_TRUE(h.getMinuto() >= 0 && h.getMinuto() <= 59);
    EXPECT_TRUE(h.getSegundo() >= 0 && h.getSegundo() <= 60);   // 60 por segundo intercalar
}
