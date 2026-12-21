#include "minitest.h"
#include "../src/model/RegistroAsistencia.h"

// Escenario: Paulo dicta EDO (NRC 2121) los Lunes-Miercoles-Viernes de 07:00 a 09:00
struct Escenario {
    Docente* docente;
    Asignatura* asignatura;
    Escenario() : docente(new Docente("1722249388", "Paulo Alejandro", "Ramos Vilca", "paulo24")) {
        docente->agregarAsignatura("2121", "EDO", FranjaHoraria::predefinida(1, 1));
        asignatura = docente->getPrimeraAsignatura();
    }
    ~Escenario() { delete docente; }
};

TEST(RegistroAsistencia, EstadoInicialEnCurso) {
    Escenario e;
    RegistroAsistencia r(e.docente, e.asignatura, Fecha(6, 11, 2026), Hora(7, 10, 0));
    EXPECT_EQ(std::string("En curso"), r.getEstado());
    EXPECT_EQ(std::string("En curso"), std::string(RegistroAsistencia::EN_CURSO));
    EXPECT_EQ(std::string("Completo"), std::string(RegistroAsistencia::COMPLETO));
    EXPECT_TRUE(r.getDocente() == e.docente);
    EXPECT_TRUE(r.getAsignatura() == e.asignatura);
    EXPECT_EQ(std::string("06/11/2026"), r.getFecha().aTexto());
    EXPECT_EQ(std::string("07:10:00"), r.getHoraEntrada().aTexto());
    EXPECT_EQ(std::string("07:00 - 09:00"), r.getFranja().rango());
}
TEST(RegistroAsistencia, RegistrarSalidaCompletaElRegistro) {
    Escenario e;
    RegistroAsistencia r(e.docente, e.asignatura, Fecha(6, 11, 2026), Hora(7, 10, 0));
    r.setHoraSalida(Hora(8, 56, 0));
    EXPECT_EQ(std::string("Completo"), r.getEstado());
    EXPECT_EQ(std::string("08:56:00"), r.getHoraSalida().aTexto());
}
TEST(RegistroAsistencia, Setters) {
    Escenario e;
    RegistroAsistencia r(e.docente, e.asignatura, Fecha(6, 11, 2026), Hora(7, 10, 0));
    r.setFecha(Fecha(9, 11, 2026));
    r.setHoraEntrada(Hora(7, 3, 0));
    r.setEstado("Otro");
    EXPECT_EQ(std::string("09/11/2026"), r.getFecha().aTexto());
    EXPECT_EQ(std::string("07:03:00"), r.getHoraEntrada().aTexto());
    EXPECT_EQ(std::string("Otro"), r.getEstado());
}
TEST(RegistroAsistencia, LineaEnCurso) {
    Escenario e;
    RegistroAsistencia r(e.docente, e.asignatura, Fecha(6, 11, 2026), Hora(7, 10, 0));
    EXPECT_EQ(std::string("1722249388|Paulo Alejandro Ramos Vilca|2121|EDO|06/11/2026|"
                          "Lunes-Miercoles-Viernes 07:00 - 09:00|07:10:00|-|En curso"),
              r.aLinea());
}
TEST(RegistroAsistencia, LineaCompleta) {
    Escenario e;
    RegistroAsistencia r(e.docente, e.asignatura, Fecha(6, 11, 2026), Hora(7, 10, 0));
    r.setHoraSalida(Hora(8, 56, 0));
    EXPECT_EQ(std::string("1722249388|Paulo Alejandro Ramos Vilca|2121|EDO|06/11/2026|"
                          "Lunes-Miercoles-Viernes 07:00 - 09:00|07:10:00|08:56:00|Completo"),
              r.aLinea());
}
