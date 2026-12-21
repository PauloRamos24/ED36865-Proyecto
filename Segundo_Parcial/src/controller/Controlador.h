#ifndef CONTROLADOR_H
#define CONTROLADOR_H
#include "../model/ArbolRojoNegro.h"
#include "../model/CalendarioAcademico.h"
#include "../model/BusquedaBinaria.h"
#include "../model/GeneradorNRC.h"
#include "../model/GrafoHorarios.h"
#include "../model/HashDocentes.h"
#include "../view/Vista.h"
#include "Persistencia.h"
#include <string>

class Controlador {
private:
    ListaDoble<Docente*> docentes;                   // duena de los Docente
    ArbolRojoNegro arbol;                            // dueno de las Asignatura
    HashDocentes hashDocentes;
    GeneradorNRC generador;
    GrafoHorarios grafo;
    ListaDoble<RegistroAsistencia*> historial;       // duena de los registros
    Persistencia persistencia;
    Vista vista;

    std::string guardar();
    std::string pedirCedula();
    int pedirNrc();
    std::string pedirNombreAsignatura();
    FranjaHoraria pedirFranja();
    int mostrarCatalogoParaAsignar(Docente* d);   // todos los NRC: los que se pueden asignar y los que no
    Docente* pedirDocente();
    Asignatura* pedirAsignaturaExistente();
    void informar(const std::string& error, const std::string& exito);
    void mostrarAsignatura(Asignatura* a);

    void menuDocentes();
    void menuAsignaturas();
    void menuAsignacion();
    void menuAsistencia();
    void menuConsultas();
    void menuGrafo();
    void dibujarArbolASCII();
    void dibujarGrafoASCII();
public:
    Controlador();
    ~Controlador();
    Controlador(const Controlador&) = delete;
    Controlador& operator=(const Controlador&) = delete;
    void ejecutar();

    // Reglas de negocio (sin teclado). Devuelven "" si todo salio bien, o el motivo.
    std::string registrarDocente(const std::string& cedula, const std::string& nombre,
                                 const std::string& apellido);
    std::string motivoNoEliminable(const Docente* d) const;                 // "" si se puede eliminar
    std::string eliminarDocente(const std::string& cedula);
    std::string registrarAsignatura(const std::string& nombre, const FranjaHoraria& franja, int& nrc);
    std::string modificarAsignatura(int nrc, const std::string& nombre, const FranjaHoraria& franja);
    std::string eliminarAsignatura(int nrc);
    std::string motivoNoAsignable(const Docente* d, const Asignatura* a) const;  // "" si se puede asignar
    std::string asignar(const std::string& cedula, int nrc);
    std::string desasignar(const std::string& cedula, int nrc);
    std::string registrarEntrada(const std::string& cedula, int nrc, const Fecha& fecha, const Hora& hora);
    std::string registrarSalida(const std::string& cedula, int nrc, const Fecha& fecha, const Hora& hora);

    Docente* buscarDocente(const std::string& cedula) const { return hashDocentes.buscar(cedula); }
    Asignatura* buscarAsignatura(int nrc) const { return arbol.buscar(nrc); }
    const ListaDoble<RegistroAsistencia*>& getHistorial() const { return historial; }
};
#endif
