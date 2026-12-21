#include "minitest.h"
#include "../src/model/FranjaHoraria.h"

TEST(FranjaHoraria, ConstructorPorDefecto) {
    FranjaHoraria f;
    EXPECT_EQ(1, f.getGrupoDias());
    EXPECT_EQ(std::string("07:00 - 09:00"), f.rango());
}
TEST(FranjaHoraria, GettersYSetters) {
    FranjaHoraria f;
    f.setGrupoDias(2);
    f.setHoraInicio(Hora(9, 0, 0));
    f.setHoraFin(Hora(11, 0, 0));
    EXPECT_EQ(2, f.getGrupoDias());
    EXPECT_EQ(9, f.getHoraInicio().getHora());
    EXPECT_EQ(11, f.getHoraFin().getHora());
}
TEST(FranjaHoraria, PredefinidasLasSieteFranjas) {
    const char* esperadas[] = {"07:00 - 09:00", "09:00 - 11:00", "11:00 - 13:00",
                               "13:00 - 15:00", "15:00 - 17:00", "17:00 - 19:00",
                               "19:00 - 21:00"};
    for (int n = 1; n <= FranjaHoraria::CANTIDAD; ++n) {
        FranjaHoraria f = FranjaHoraria::predefinida(1, n);
        EXPECT_EQ(std::string(esperadas[n - 1]), f.rango());
        EXPECT_EQ(n, f.numero());
        EXPECT_EQ(std::string(esperadas[n - 1]), FranjaHoraria::rangoDeFranja(n));
    }
}
TEST(FranjaHoraria, PredefinidaConservaElGrupo) {
    EXPECT_EQ(1, FranjaHoraria::predefinida(1, 3).getGrupoDias());
    EXPECT_EQ(2, FranjaHoraria::predefinida(2, 3).getGrupoDias());
}
TEST(FranjaHoraria, NombresDeGrupo) {
    EXPECT_EQ(std::string("Lunes-Miercoles-Viernes"), FranjaHoraria::nombreGrupo(1));
    EXPECT_EQ(std::string("Martes-Jueves"), FranjaHoraria::nombreGrupo(2));
    EXPECT_EQ(std::string("Martes-Jueves"), FranjaHoraria::predefinida(2, 1).nombreDias());
}
TEST(FranjaHoraria, ATexto) {
    EXPECT_EQ(std::string("Lunes-Miercoles-Viernes 07:00 - 09:00"),
              FranjaHoraria::predefinida(1, 1).aTexto());
    EXPECT_EQ(std::string("Martes-Jueves 17:00 - 19:00"),
              FranjaHoraria::predefinida(2, 6).aTexto());
}
TEST(FranjaHoraria, IncluyeDiaGrupo1) {
    FranjaHoraria f = FranjaHoraria::predefinida(1, 1);
    EXPECT_TRUE(f.incluyeDia(1));    // lunes
    EXPECT_TRUE(f.incluyeDia(3));    // miercoles
    EXPECT_TRUE(f.incluyeDia(5));    // viernes
    EXPECT_FALSE(f.incluyeDia(0));
    EXPECT_FALSE(f.incluyeDia(2));
    EXPECT_FALSE(f.incluyeDia(4));
    EXPECT_FALSE(f.incluyeDia(6));
}
TEST(FranjaHoraria, IncluyeDiaGrupo2) {
    FranjaHoraria f = FranjaHoraria::predefinida(2, 1);
    EXPECT_TRUE(f.incluyeDia(2));    // martes
    EXPECT_TRUE(f.incluyeDia(4));    // jueves
    EXPECT_FALSE(f.incluyeDia(0));
    EXPECT_FALSE(f.incluyeDia(1));
    EXPECT_FALSE(f.incluyeDia(3));
    EXPECT_FALSE(f.incluyeDia(5));
    EXPECT_FALSE(f.incluyeDia(6));
}
TEST(FranjaHoraria, SolapeMismaFranjaMismoGrupo) {
    FranjaHoraria a = FranjaHoraria::predefinida(1, 2);
    FranjaHoraria b = FranjaHoraria::predefinida(1, 2);
    EXPECT_TRUE(a.seSolapaCon(b));
}
TEST(FranjaHoraria, NoSolapeFranjasContiguas) {
    FranjaHoraria a = FranjaHoraria::predefinida(1, 1);   // 07-09
    FranjaHoraria b = FranjaHoraria::predefinida(1, 2);   // 09-11
    EXPECT_FALSE(a.seSolapaCon(b));
    EXPECT_FALSE(b.seSolapaCon(a));
}
TEST(FranjaHoraria, NoSolapeGruposDistintos) {
    FranjaHoraria a = FranjaHoraria::predefinida(1, 1);
    FranjaHoraria b = FranjaHoraria::predefinida(2, 1);
    EXPECT_FALSE(a.seSolapaCon(b));
}
TEST(FranjaHoraria, SolapeParcialEsSimetrico) {
    FranjaHoraria a(1, Hora(7, 0, 0), Hora(9, 0, 0));
    FranjaHoraria b(1, Hora(8, 0, 0), Hora(10, 0, 0));
    EXPECT_TRUE(a.seSolapaCon(b));
    EXPECT_TRUE(b.seSolapaCon(a));
}
TEST(FranjaHoraria, EntradaPermitidaEnLaTolerancia) {
    FranjaHoraria f = FranjaHoraria::predefinida(1, 1);   // 07:00 - 09:00
    EXPECT_TRUE(f.entradaPermitida(Hora(7, 0, 0)));
    EXPECT_TRUE(f.entradaPermitida(Hora(7, 5, 30)));
    EXPECT_TRUE(f.entradaPermitida(Hora(7, 10, 0)));
    EXPECT_TRUE(f.entradaPermitida(Hora(7, 10, 59)));     // el minuto 10 completo vale
}
TEST(FranjaHoraria, EntradaNoPermitidaFueraDeTolerancia) {
    FranjaHoraria f = FranjaHoraria::predefinida(1, 1);
    EXPECT_FALSE(f.entradaPermitida(Hora(6, 59, 59)));    // antes de empezar
    EXPECT_FALSE(f.entradaPermitida(Hora(7, 11, 0)));     // pasada la tolerancia
    EXPECT_FALSE(f.entradaPermitida(Hora(8, 0, 0)));
}
TEST(FranjaHoraria, EntradaEnOtraFranjaUsaSuPropioInicio) {
    FranjaHoraria f = FranjaHoraria::predefinida(2, 3);   // 11:00 - 13:00
    EXPECT_TRUE(f.entradaPermitida(Hora(11, 10, 0)));
    EXPECT_FALSE(f.entradaPermitida(Hora(7, 5, 0)));
    EXPECT_FALSE(f.entradaPermitida(Hora(11, 11, 0)));
}
TEST(FranjaHoraria, SalidaPermitida) {
    FranjaHoraria f = FranjaHoraria::predefinida(1, 1);   // 07:00 - 09:00
    EXPECT_TRUE(f.salidaPermitida(Hora(7, 0, 0)));
    EXPECT_TRUE(f.salidaPermitida(Hora(8, 0, 0)));
    EXPECT_TRUE(f.salidaPermitida(Hora(8, 59, 59)));
}
TEST(FranjaHoraria, SalidaNoPermitida) {
    FranjaHoraria f = FranjaHoraria::predefinida(1, 1);
    EXPECT_FALSE(f.salidaPermitida(Hora(6, 59, 59)));
    EXPECT_FALSE(f.salidaPermitida(Hora(9, 0, 0)));
    EXPECT_FALSE(f.salidaPermitida(Hora(12, 0, 0)));
}
TEST(FranjaHoraria, Constantes) {
    EXPECT_EQ(7, FranjaHoraria::HORA_INICIAL);
    EXPECT_EQ(2, FranjaHoraria::DURACION_HORAS);
    EXPECT_EQ(7, FranjaHoraria::CANTIDAD);
    EXPECT_EQ(2, FranjaHoraria::CANTIDAD_GRUPOS);
    EXPECT_EQ(10, FranjaHoraria::TOLERANCIA_MINUTOS);
}
