#ifndef PIEZA_H
#define PIEZA_H

#include "Coordenada.h"

enum Color { BLANCO, NEGRO };

// El valor de cada tipo es su posicion dentro del sprite sheet (16x16 pieces).
enum TipoPieza { PEON = 0, CABALLO = 1, TORRE = 2, ALFIL = 3, DAMA = 4, REY = 5 };

// Clase base abstracta: cada pieza sabe si un movimiento tiene la forma correcta.
// NIVEL 1: solo se revisa la forma del movimiento, NO los obstaculos.
class Pieza {
protected:
    Color color;
    TipoPieza tipo;

public:
    Pieza(Color color, TipoPieza tipo);
    virtual ~Pieza();

    Color getColor() const;
    TipoPieza getTipo() const;
    char getSimbolo() const;   // Para imprimir en consola (mayuscula = blanca)

    virtual bool movimientoValido(Coordenada origen, Coordenada destino,
                                  const Pieza* piezaDestino) const = 0;
};

class Rey : public Pieza {
public:
    Rey(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

class Torre : public Pieza {
public:
    Torre(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

class Peon : public Pieza {
public:
    Peon(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

class Caballo : public Pieza {
public:
    Caballo(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

class Alfil : public Pieza {
public:
    Alfil(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

class Dama : public Pieza {
public:
    Dama(Color color);
    bool movimientoValido(Coordenada origen, Coordenada destino,
                          const Pieza* piezaDestino) const override;
};

#endif // PIEZA_H
