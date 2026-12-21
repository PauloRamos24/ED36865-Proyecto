#ifndef PANTALLA_H
#define PANTALLA_H

// Utilidad de consola: detecta el ancho disponible para centrar los dibujos ASCII.
class Pantalla {
private:
    Pantalla();                                   // solo se usan los metodos estaticos
public:
    static int columnas();                        // columnas visibles; 120 si no se puede detectar
    static int anchoDisponible();                 // columnas utiles, acotadas a un rango razonable
};
#endif
