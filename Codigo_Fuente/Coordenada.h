#ifndef COORDENADA_H
#define COORDENADA_H

// Posicion de una casilla en la matriz 8x8.
// fila 0 = arriba (fila 8 del ajedrez), columna 0 = 'a'.
struct Coordenada {
    int fila;
    int columna;

    bool esValida() const {
        return fila >= 0 && fila < 8 && columna >= 0 && columna < 8;
    }
};

#endif // COORDENADA_H
