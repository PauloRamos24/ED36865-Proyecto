#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "../model/ArbolRojoNegro.h"
#include "../model/GeneradorNRC.h"
#include "../model/HashDocentes.h"
#include "../model/RegistroAsistencia.h"
#include <string>

// docentes.txt              cedula|nombre|apellido   (las versiones anteriores traian un 4.o campo con contrasenia: se ignora)
// catalogo_asignaturas.txt  catalogo fijo de 5 asignaturas (solo lectura: nunca se sobrescribe)
// asignaturas.txt           nrc|nombre|grupoDias|franja   (solo asignaturas/NRC creados por el usuario)
// franjas.txt               dias|horaInicio|horaFin
// relaciones.txt            cedula|nrc
// asistencias.txt           cedula|nombre|nrc|asignatura|fecha|franja|entrada|salida|estado
// generador_nrc.txt         siguiente NRC (linea 1) y un NRC libre por linea
class Persistencia {
private:
    static void recuperar(const std::string& archivo);
    static void apartar(const std::string& archivo, ListaDoble<std::string>& avisos, int linea);
    static bool guardarSeguro(const std::string& archivo, const std::string& contenido);
    static void cargarDocentes(ListaDoble<Docente*>& lista, HashDocentes& hash, ArbolRojoNegro& arbol,
                               bool migrar, bool& formatoAntiguo, ListaDoble<std::string>& avisos);
public:
    static void cargarAsignaturasCatalogo(ListaDoble<std::string>& lista);
    static void cargarFranjas(ListaDoble<FranjaHoraria*>& lista);
    // Carga todo en el orden requerido. Los problemas se devuelven en "avisos".
    void cargar(ListaDoble<Docente*>& docentes, HashDocentes& hash, ArbolRojoNegro& arbol,
                GeneradorNRC& generador, ListaDoble<RegistroAsistencia*>& historial,
                ListaDoble<std::string>& avisos);
    bool guardarCatalogo(const ListaDoble<Docente*>& docentes, const ArbolRojoNegro& arbol,
                         const GeneradorNRC& generador);
    bool guardarHistorial(const ListaDoble<RegistroAsistencia*>& historial);
};
#endif
