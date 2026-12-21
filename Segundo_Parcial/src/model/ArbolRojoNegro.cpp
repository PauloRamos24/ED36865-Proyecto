#include "ArbolRojoNegro.h"
#include "../util/LienzoASCII.h"

ArbolRojoNegro::ArbolRojoNegro() {
    nulo = new NodoRN(nullptr);
    nulo->setIzquierda(nulo);
    nulo->setDerecha(nulo);
    nulo->setPadre(nulo);
    raiz = nulo;
    cantidad = 0;
}

ArbolRojoNegro::~ArbolRojoNegro() {
    liberar(raiz);
    delete nulo;
}

// Borra nodos y asignaturas (el arbol es su dueno).
void ArbolRojoNegro::liberar(NodoRN* nodo) {
    if (nodo == nulo) return;
    liberar(nodo->getIzquierda());
    liberar(nodo->getDerecha());
    delete nodo->getAsignatura();
    delete nodo;
}

NodoRN* ArbolRojoNegro::buscarNodo(int nrc) const {
    NodoRN* actual = raiz;
    while (actual != nulo) {
        int clave = actual->getAsignatura()->getNrc();
        if (nrc == clave) break;
        actual = nrc < clave ? actual->getIzquierda() : actual->getDerecha();
    }
    return actual;
}

Asignatura* ArbolRojoNegro::buscar(int nrc) const {
    return buscarNodo(nrc)->getAsignatura();      // el centinela devuelve nullptr
}

NodoRN* ArbolRojoNegro::minimo(NodoRN* nodo) const {
    while (nodo->getIzquierda() != nulo) nodo = nodo->getIzquierda();
    return nodo;
}

void ArbolRojoNegro::rotarIzquierda(NodoRN* x) {
    NodoRN* y = x->getDerecha();
    x->setDerecha(y->getIzquierda());
    if (y->getIzquierda() != nulo) y->getIzquierda()->setPadre(x);
    y->setPadre(x->getPadre());
    if (x->getPadre() == nulo) raiz = y;
    else if (x == x->getPadre()->getIzquierda()) x->getPadre()->setIzquierda(y);
    else x->getPadre()->setDerecha(y);
    y->setIzquierda(x);
    x->setPadre(y);
}

void ArbolRojoNegro::rotarDerecha(NodoRN* x) {
    NodoRN* y = x->getIzquierda();
    x->setIzquierda(y->getDerecha());
    if (y->getDerecha() != nulo) y->getDerecha()->setPadre(x);
    y->setPadre(x->getPadre());
    if (x->getPadre() == nulo) raiz = y;
    else if (x == x->getPadre()->getDerecha()) x->getPadre()->setDerecha(y);
    else x->getPadre()->setIzquierda(y);
    y->setDerecha(x);
    x->setPadre(y);
}

// ------------------------------ insercion ------------------------------

bool ArbolRojoNegro::insertar(Asignatura* asignatura) {
    if (!asignatura) return false;
    int nrc = asignatura->getNrc();
    NodoRN* padre = nulo;
    NodoRN* actual = raiz;
    while (actual != nulo) {
        padre = actual;
        int clave = actual->getAsignatura()->getNrc();
        if (nrc == clave) return false;
        actual = nrc < clave ? actual->getIzquierda() : actual->getDerecha();
    }

    NodoRN* z = new NodoRN(asignatura);
    z->setIzquierda(nulo);
    z->setDerecha(nulo);
    z->setPadre(padre);
    z->setRojo(true);                                  // todo nodo nuevo entra rojo
    if (padre == nulo) raiz = z;
    else if (nrc < padre->getAsignatura()->getNrc()) padre->setIzquierda(z);
    else padre->setDerecha(z);

    corregirInsercion(z);
    ++cantidad;
    return true;
}

void ArbolRojoNegro::corregirInsercion(NodoRN* z) {
    while (z->getPadre()->esRojo()) {
        NodoRN* abuelo = z->getPadre()->getPadre();
        bool padreIzq = z->getPadre() == abuelo->getIzquierda();
        NodoRN* tio = padreIzq ? abuelo->getDerecha() : abuelo->getIzquierda();

        if (tio->esRojo()) {                           // caso 1: tio rojo -> recolorear
            z->getPadre()->setRojo(false);
            tio->setRojo(false);
            abuelo->setRojo(true);
            z = abuelo;
        } else if (padreIzq) {
            if (z == z->getPadre()->getDerecha()) {    // caso 2: triangulo
                z = z->getPadre();
                rotarIzquierda(z);
            }
            z->getPadre()->setRojo(false);             // caso 3: linea
            abuelo->setRojo(true);
            rotarDerecha(abuelo);
        } else {                                       // los mismos casos, en espejo
            if (z == z->getPadre()->getIzquierda()) {
                z = z->getPadre();
                rotarDerecha(z);
            }
            z->getPadre()->setRojo(false);
            abuelo->setRojo(true);
            rotarIzquierda(abuelo);
        }
    }
    raiz->setRojo(false);
}

// ------------------------------ eliminacion ------------------------------

void ArbolRojoNegro::transplantar(NodoRN* viejo, NodoRN* nuevo) {
    if (viejo->getPadre() == nulo) raiz = nuevo;
    else if (viejo == viejo->getPadre()->getIzquierda()) viejo->getPadre()->setIzquierda(nuevo);
    else viejo->getPadre()->setDerecha(nuevo);
    nuevo->setPadre(viejo->getPadre());
}

bool ArbolRojoNegro::eliminar(int nrc) {
    NodoRN* z = buscarNodo(nrc);
    if (z == nulo) return false;

    NodoRN* y = z;
    NodoRN* x;
    bool eraRojo = y->esRojo();
    if (z->getIzquierda() == nulo) {
        x = z->getDerecha();
        transplantar(z, x);
    } else if (z->getDerecha() == nulo) {
        x = z->getIzquierda();
        transplantar(z, x);
    } else {                                           // dos hijos: lo reemplaza su sucesor
        y = minimo(z->getDerecha());
        eraRojo = y->esRojo();
        x = y->getDerecha();
        if (y->getPadre() == z) x->setPadre(y);
        else {
            transplantar(y, x);
            y->setDerecha(z->getDerecha());
            y->getDerecha()->setPadre(y);
        }
        transplantar(z, y);
        y->setIzquierda(z->getIzquierda());
        y->getIzquierda()->setPadre(y);
        y->setRojo(z->esRojo());
    }
    delete z->getAsignatura();
    delete z;
    --cantidad;
    if (!eraRojo) corregirEliminacion(x);              // quitar un negro rompe la propiedad 5
    nulo->setPadre(nulo);
    return true;
}

void ArbolRojoNegro::corregirEliminacion(NodoRN* x) {
    while (x != raiz && !x->esRojo()) {
        NodoRN* p = x->getPadre();
        if (x == p->getIzquierda()) {
            NodoRN* h = p->getDerecha();               // hermano de x
            if (h->esRojo()) {                         // caso 1: hermano rojo
                h->setRojo(false);
                p->setRojo(true);
                rotarIzquierda(p);
                h = p->getDerecha();
            }
            if (!h->getIzquierda()->esRojo() && !h->getDerecha()->esRojo()) {
                h->setRojo(true);                      // caso 2: hermano con hijos negros
                x = p;
            } else {
                if (!h->getDerecha()->esRojo()) {      // caso 3: sobrino lejano negro
                    h->getIzquierda()->setRojo(false);
                    h->setRojo(true);
                    rotarDerecha(h);
                    h = p->getDerecha();
                }
                h->setRojo(p->esRojo());               // caso 4: sobrino lejano rojo
                p->setRojo(false);
                h->getDerecha()->setRojo(false);
                rotarIzquierda(p);
                x = raiz;
            }
        } else {                                       // los mismos casos, en espejo
            NodoRN* h = p->getIzquierda();
            if (h->esRojo()) {
                h->setRojo(false);
                p->setRojo(true);
                rotarDerecha(p);
                h = p->getIzquierda();
            }
            if (!h->getIzquierda()->esRojo() && !h->getDerecha()->esRojo()) {
                h->setRojo(true);
                x = p;
            } else {
                if (!h->getIzquierda()->esRojo()) {
                    h->getDerecha()->setRojo(false);
                    h->setRojo(true);
                    rotarIzquierda(h);
                    h = p->getIzquierda();
                }
                h->setRojo(p->esRojo());
                p->setRojo(false);
                h->getIzquierda()->setRojo(false);
                rotarDerecha(p);
                x = raiz;
            }
        }
    }
    x->setRojo(false);
}

// ------------------------------ comprobacion ------------------------------

// Devuelve la altura negra del subarbol, o -1 si se rompe alguna propiedad.
int ArbolRojoNegro::alturaNegra(NodoRN* nodo, const int* min, const int* max) const {
    if (nodo == nulo) return 1;
    int clave = nodo->getAsignatura()->getNrc();
    if ((min && clave <= *min) || (max && clave >= *max)) return -1;
    if (nodo->esRojo() && (nodo->getIzquierda()->esRojo() || nodo->getDerecha()->esRojo())) return -1;
    int izq = alturaNegra(nodo->getIzquierda(), min, &clave);
    int der = alturaNegra(nodo->getDerecha(), &clave, max);
    if (izq == -1 || der == -1 || izq != der) return -1;
    return izq + (nodo->esRojo() ? 0 : 1);
}

bool ArbolRojoNegro::esValido() const {
    return !raiz->esRojo() && !nulo->esRojo() && alturaNegra(raiz, nullptr, nullptr) != -1;
}

void ArbolRojoNegro::inordenDesde(NodoRN* nodo, ListaDoble<Asignatura*>& salida) const {
    if (nodo == nulo) return;
    inordenDesde(nodo->getIzquierda(), salida);
    salida.insertarFinal(nodo->getAsignatura());
    inordenDesde(nodo->getDerecha(), salida);
}

void ArbolRojoNegro::inorden(ListaDoble<Asignatura*>& salida) const { inordenDesde(raiz, salida); }

// ------------------------------ dibujo ASCII ------------------------------

std::string ArbolRojoNegro::etiquetaNodo(const NodoRN* nodo) const {
    if (!nodo || nodo == nulo || !nodo->getAsignatura()) return "";
    return std::to_string(nodo->getAsignatura()->getNrc()) + (nodo->esRojo() ? "(R)" : "(N)");
}

// Distribucion in-order: el subarbol izquierdo ocupa las columnas de la izquierda,
// luego el nodo y finalmente el subarbol derecho. Devuelve la siguiente columna libre.
int ArbolRojoNegro::dibujarNodo(NodoRN* nodo, int x, int y, int separacion,
                                LienzoASCII& lienzo, int& raizX) const {
    if (nodo == nulo) {
        raizX = -1;
        return x;
    }

    int xIzquierda = -1;
    int siguiente = x;
    if (nodo->getIzquierda() != nulo)
        siguiente = dibujarNodo(nodo->getIzquierda(), x, y + 3, separacion, lienzo, xIzquierda);

    int miX = siguiente;
    std::string etiqueta = etiquetaNodo(nodo);
    lienzo.escribirTexto(miX, y, etiqueta);
    raizX = miX;

    // Un solo trazo por rama: '/' a la izquierda del padre y '\' a la derecha.
    if (xIzquierda >= 0) {
        std::string etiquetaIzq = etiquetaNodo(nodo->getIzquierda());
        int centroPadre = miX + static_cast<int>(etiqueta.size()) / 2;
        int centroHijo = xIzquierda + static_cast<int>(etiquetaIzq.size()) / 2;
        char trazo = centroHijo < centroPadre ? '/' : '\\';
        int xTrazo = centroPadre - 1;
        if (xTrazo < 0) xTrazo = 0;
        lienzo.ponerCaracter(xTrazo, y + 1, trazo);
    }

    int xDerecha = -1;
    int inicioDerecha = miX + separacion;
    int fin = inicioDerecha;
    if (nodo->getDerecha() != nulo) {
        fin = dibujarNodo(nodo->getDerecha(), inicioDerecha, y + 3, separacion, lienzo, xDerecha);
        if (xDerecha >= 0) {
            std::string etiquetaDer = etiquetaNodo(nodo->getDerecha());
            int centroPadre = miX + static_cast<int>(etiqueta.size()) / 2;
            int centroHijo = xDerecha + static_cast<int>(etiquetaDer.size()) / 2;
            char trazo = centroHijo < centroPadre ? '/' : '\\';
            lienzo.ponerCaracter(centroPadre + 1, y + 1, trazo);
        }
    }
    return fin;
}

void ArbolRojoNegro::dibujar(LienzoASCII& lienzo) const {
    if (raiz == nulo) return;
    int raizX = 0;
    dibujarNodo(raiz, 2, 0, 10, lienzo, raizX);
}
