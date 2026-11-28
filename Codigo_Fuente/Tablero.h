#ifndef TABLERO_H
#define TABLERO_H

#include "Pieza.h"

// Tablero 8x8 hecho con una MATRIZ DE PUNTEROS en memoria dinamica:
//   casillas  -> arreglo de 8 filas            (Pieza***)
//   casillas[f] -> arreglo de 8 punteros      (Pieza**)
//   casillas[f][c] -> la pieza o nullptr      (Pieza*)
class Tablero {
private:
    Pieza*** casillas;

    void vaciar();   // borra todas las piezas

public:
    static const int TAM = 8;

    Tablero();
    ~Tablero();

    void inicializar();                       // pone las piezas en posicion inicial
    Pieza* getPieza(Coordenada c) const;
    void moverPieza(Coordenada origen, Coordenada destino);
    void imprimirConsola() const;
};

#endif // TABLERO_H
