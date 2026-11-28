#include "Pieza.h"
#include <cstdlib>   // abs

// ---------------- Pieza (base) ----------------
Pieza::Pieza(Color color, TipoPieza tipo) : color(color), tipo(tipo) {}

Pieza::~Pieza() {}

Color Pieza::getColor() const { return color; }

TipoPieza Pieza::getTipo() const { return tipo; }

char Pieza::getSimbolo() const {
    const char simbolos[] = { 'p', 'c', 't', 'a', 'd', 'r' };
    char s = simbolos[tipo];
    if (color == BLANCO) {
        s = s - 'a' + 'A';   // mayuscula
    }
    return s;
}

// ---------------- Rey: una casilla en cualquier direccion ----------------
Rey::Rey(Color color) : Pieza(color, REY) {}

bool Rey::movimientoValido(Coordenada origen, Coordenada destino, const Pieza*) const {
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return df <= 1 && dc <= 1;
}

// ---------------- Torre: linea recta ----------------
Torre::Torre(Color color) : Pieza(color, TORRE) {}

bool Torre::movimientoValido(Coordenada origen, Coordenada destino, const Pieza*) const {
    return origen.fila == destino.fila || origen.columna == destino.columna;
    // NIVEL 2: revisar que no haya piezas en el camino.
}

// ---------------- Peon: avanza 1 (o 2 al inicio), captura en diagonal ----------------
Peon::Peon(Color color) : Pieza(color, PEON) {}

bool Peon::movimientoValido(Coordenada origen, Coordenada destino,
                            const Pieza* piezaDestino) const {
    int direccion = (color == BLANCO) ? -1 : 1;   // blancas suben, negras bajan
    int filaInicial = (color == BLANCO) ? 6 : 1;
    int df = destino.fila - origen.fila;
    int dc = abs(destino.columna - origen.columna);

    if (dc == 0 && piezaDestino == nullptr) {
        if (df == direccion) return true;
        if (origen.fila == filaInicial && df == 2 * direccion) return true;
    }
    if (dc == 1 && df == direccion && piezaDestino != nullptr) {
        return true;   // captura diagonal
    }
    return false;
}

// ---------------- Caballo: forma de L ----------------
Caballo::Caballo(Color color) : Pieza(color, CABALLO) {}

bool Caballo::movimientoValido(Coordenada origen, Coordenada destino, const Pieza*) const {
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return (df == 2 && dc == 1) || (df == 1 && dc == 2);
}

// ---------------- Alfil: diagonal ----------------
Alfil::Alfil(Color color) : Pieza(color, ALFIL) {}

bool Alfil::movimientoValido(Coordenada origen, Coordenada destino, const Pieza*) const {
    return abs(destino.fila - origen.fila) == abs(destino.columna - origen.columna);
}

// ---------------- Dama: recta o diagonal ----------------
Dama::Dama(Color color) : Pieza(color, DAMA) {}

bool Dama::movimientoValido(Coordenada origen, Coordenada destino, const Pieza*) const {
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return df == 0 || dc == 0 || df == dc;
}
