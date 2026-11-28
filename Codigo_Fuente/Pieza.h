#ifndef PIEZA_H
#define PIEZA_H

#include "Coordenada.h"

// tipo: 'R' rey, 'D' dama, 'T' torre, 'A' alfil, 'C' caballo, 'P' peon
class Pieza {
private:
    char tipo;
    bool blanca;

public:
    Pieza(char tipo, bool blanca);
    ~Pieza();

    char getTipo() const;
    bool esBlanca() const;
    char getSimbolo() const;

    bool movimientoValido(Coordenada origen, Coordenada destino, bool hayPiezaEnDestino) const;
};

#endif
