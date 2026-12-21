#ifndef MINITEST_H
#define MINITEST_H
// Mini framework de pruebas unitarias (sin dependencias, C++11).
// Uso:  TEST(Suite, nombre) { EXPECT_EQ(esperado, actual); }
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace minitest {

struct Caso { const char* suite; const char* nombre; void (*fn)(); };

inline std::vector<Caso>& casos() { static std::vector<Caso> v; return v; }
inline int& fallosDelCaso() { static int f = 0; return f; }

struct Registro {
    Registro(const char* s, const char* n, void (*f)()) { Caso c = {s, n, f}; casos().push_back(c); }
};

template <class T> std::string str(const T& v) {
    std::ostringstream os; os << std::boolalpha << v; return os.str();
}

inline void fallar(const char* archivo, int linea, const std::string& msg) {
    ++fallosDelCaso();
    std::cout << "    FALLO " << archivo << ":" << linea << "  " << msg << "\n";
}

// Captura lo que se imprime con std::cout mientras el objeto existe.
class CapturaSalida {
    std::streambuf* original;
    std::ostringstream buffer;
public:
    CapturaSalida() : original(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CapturaSalida() { std::cout.rdbuf(original); }
    std::string texto() const { return buffer.str(); }
};

inline int ejecutar(int argc, char** argv) {
    std::string filtro = (argc > 1) ? argv[1] : "";
    int total = 0, fallidos = 0;
    for (std::size_t i = 0; i < casos().size(); ++i) {
        const Caso& c = casos()[i];
        std::string nombre = std::string(c.suite) + "." + c.nombre;
        if (!filtro.empty() && nombre.find(filtro) == std::string::npos) continue;
        ++total;
        fallosDelCaso() = 0;
        try { c.fn(); }
        catch (const std::exception& e) { fallar("(excepcion)", 0, e.what()); }
        catch (...) { fallar("(excepcion)", 0, "excepcion desconocida"); }
        if (fallosDelCaso() == 0) std::cout << "[ OK ] " << nombre << "\n";
        else { ++fallidos; std::cout << "[FAIL] " << nombre << "\n"; }
    }
    std::cout << "\n" << (total - fallidos) << "/" << total << " pruebas correctas";
    if (fallidos) std::cout << ", " << fallidos << " fallidas";
    std::cout << "\n";
    return fallidos == 0 ? 0 : 1;
}

}  // namespace minitest

#define TEST(suite, nombre)                                                        \
    static void test_##suite##_##nombre();                                         \
    static minitest::Registro registro_##suite##_##nombre(#suite, #nombre,         \
                                                          test_##suite##_##nombre); \
    static void test_##suite##_##nombre()

#define EXPECT_TRUE(c)  do { if (!(c)) minitest::fallar(__FILE__, __LINE__, "se esperaba verdadero: " #c); } while (0)
#define EXPECT_FALSE(c) do { if (c)    minitest::fallar(__FILE__, __LINE__, "se esperaba falso: " #c); } while (0)

#define EXPECT_EQ(esperado, actual)                                                \
    do {                                                                           \
        if (!((esperado) == (actual)))                                             \
            minitest::fallar(__FILE__, __LINE__,                                   \
                std::string(#actual " -> esperado [") + minitest::str(esperado) +  \
                "] pero fue [" + minitest::str(actual) + "]");                     \
    } while (0)

#define EXPECT_NE(a, b)                                                            \
    do { if ((a) == (b)) minitest::fallar(__FILE__, __LINE__,                      \
            std::string(#a " y " #b " no deberian ser iguales: [") + minitest::str(a) + "]"); } while (0)

#define EXPECT_NULL(p)    EXPECT_TRUE((p) == nullptr)
#define EXPECT_NOTNULL(p) EXPECT_TRUE((p) != nullptr)
#define EXPECT_CONTIENE(texto, parte)                                              \
    do { std::string t_ = (texto); if (t_.find(parte) == std::string::npos)        \
            minitest::fallar(__FILE__, __LINE__,                                   \
                std::string("no se encontro \"") + (parte) + "\" en:\n" + t_); } while (0)

// Si falla, termina la prueba actual (solo dentro de funciones void).
#define ASSERT_NOTNULL(p)                                                          \
    do { if ((p) == nullptr) { minitest::fallar(__FILE__, __LINE__, #p " es nullptr"); return; } } while (0)

#endif
