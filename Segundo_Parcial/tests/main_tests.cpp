#include "minitest.h"
#include "sandbox.h"

int main(int argc, char** argv) {
    // Persistencia usa "docentes.txt" y "registros.txt" en la carpeta actual:
    // se trabaja en una carpeta aparte para no tocar los datos reales.
    Sandbox::entrar();
    return minitest::ejecutar(argc, argv);
}
