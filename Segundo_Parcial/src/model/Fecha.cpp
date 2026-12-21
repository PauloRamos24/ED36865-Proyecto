#include "Fecha.h"
#include "../util/Validador.h"
#include <ctime>
#include <iomanip>
#include <sstream>

Fecha::Fecha(int d, int m, int a) : dia(d), mes(m), ano(a) {}

int Fecha::getDia() const { return dia; }
int Fecha::getMes() const { return mes; }
int Fecha::getAno() const { return ano; }
void Fecha::setDia(int d) { dia = d; }
void Fecha::setMes(int m) { mes = m; }
void Fecha::setAno(int a) { ano = a; }

std::string Fecha::aTexto() const {
    std::ostringstream os;
    os << std::setfill('0') << std::setw(2) << dia << '/' << std::setw(2) << mes << '/'
       << std::setw(4) << ano;
    return os.str();
}

// Algoritmo de Sakamoto
int Fecha::diaSemana() const {
    int t = 0;
    switch ((mes - 1 + 12) % 12) {
        case 0: t = 0; break;
        case 1: t = 3; break;
        case 2: t = 2; break;
        case 3: t = 5; break;
        case 4: t = 0; break;
        case 5: t = 3; break;
        case 6: t = 5; break;
        case 7: t = 1; break;
        case 8: t = 4; break;
        case 9: t = 6; break;
        case 10: t = 2; break;
        case 11: t = 4; break;
    }
    int y = ano;
    if (mes < 3) y -= 1;
    return (y + y / 4 - y / 100 + y / 400 + t + dia) % 7;
}

// El formato se valida con regex (Validador::esFecha); aqui solo se separan los numeros.
bool Fecha::desdeTexto(const std::string& texto, Fecha& resultado) {
    if (!Validador::esFecha(texto)) return false;
    resultado = Fecha(std::stoi(texto.substr(0, 2)), std::stoi(texto.substr(3, 2)),
                      std::stoi(texto.substr(6, 4)));
    return true;
}

Fecha Fecha::hoy() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    return Fecha(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

std::string Fecha::nombreDia(int d) {
    switch (d % 7) {
        case 0: return "domingo";
        case 1: return "lunes";
        case 2: return "martes";
        case 3: return "miercoles";
        case 4: return "jueves";
        case 5: return "viernes";
        default: return "sabado";
    }
}
