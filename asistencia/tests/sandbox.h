#ifndef SANDBOX_H
#define SANDBOX_H
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

// Carpeta de trabajo aislada para las pruebas que leen/escriben archivos.
namespace Sandbox {

inline void entrar() {
#ifdef _WIN32
    _mkdir("sandbox"); _chdir("sandbox");
#else
    mkdir("sandbox", 0755); chdir("sandbox");
#endif
}

inline void escribir(const std::string& archivo, const std::string& contenido) {
    std::ofstream out(archivo.c_str(), std::ios::binary | std::ios::trunc);
    out << contenido;
}

inline std::string leer(const std::string& archivo) {
    std::ifstream in(archivo.c_str(), std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

inline bool existe(const std::string& archivo) { return static_cast<bool>(std::ifstream(archivo.c_str())); }
inline void borrar(const std::string& archivo) { std::remove(archivo.c_str()); }

inline void limpiar() {
    borrar("docentes.txt"); borrar("registros.txt");
    borrar("docentes.txt.tmp"); borrar("registros.txt.tmp");
}

}  // namespace Sandbox
#endif
