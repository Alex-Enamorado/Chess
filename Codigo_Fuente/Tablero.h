#ifndef TABLERO_H
#define TABLERO_H

#include "Pieza.h"

// Matriz de punteros 8x8. Cada casilla guarda un Pieza* o nullptr si esta vacia.
class Tablero {
private:
    Pieza*** casillas;

public:
    Tablero();
    ~Tablero();

    void colocarPiezas();
    void mostrar() const;
    Pieza* getPieza(Coordenada c) const;
    void moverPieza(Coordenada origen, Coordenada destino);
};

#endif
