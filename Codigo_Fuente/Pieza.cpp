#include "Pieza.h"
#include <cstdlib>

Pieza::Pieza(char tipo, bool blanca) {
    this->tipo = tipo;
    this->blanca = blanca;
}

Pieza::~Pieza() {
}

char Pieza::getTipo() const {
    return tipo;
}

bool Pieza::esBlanca() const {
    return blanca;
}

// Blancas en mayuscula y negras en minuscula
char Pieza::getSimbolo() const {
    if (blanca) {
        return tipo;
    }
    return tipo + 32;
}

// Solo revisa la forma del movimiento, todavia no revisa si hay piezas en el camino
bool Pieza::movimientoValido(Coordenada origen, Coordenada destino, bool hayPiezaEnDestino) const {
    int difFila = destino.fila - origen.fila;
    int difColumna = destino.columna - origen.columna;
    int distFila = abs(difFila);
    int distColumna = abs(difColumna);

    if (distFila == 0 && distColumna == 0) {
        return false;
    }

    switch (tipo) {
    case 'R':
        return distFila <= 1 && distColumna <= 1;

    case 'T':
        return difFila == 0 || difColumna == 0;

    case 'C':
        return (distFila == 2 && distColumna == 1) || (distFila == 1 && distColumna == 2);

    case 'A':
        return distFila == distColumna;

    case 'D':
        return difFila == 0 || difColumna == 0 || distFila == distColumna;

    case 'P': {
        int direccion = -1;
        int filaInicial = 6;
        if (!blanca) {
            direccion = 1;
            filaInicial = 1;
        }

        if (difColumna == 0 && !hayPiezaEnDestino) {
            if (difFila == direccion) {
                return true;
            }
            if (origen.fila == filaInicial && difFila == 2 * direccion) {
                return true;
            }
        }
        if (distColumna == 1 && difFila == direccion && hayPiezaEnDestino) {
            return true;
        }
        return false;
    }
    }
    return false;
}
