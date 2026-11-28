#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include "Tablero.h"

using namespace std;

class Juego {
private:
    Tablero* tablero;
    bool turnoBlancas;

    bool convertirCasilla(string texto, Coordenada& casilla) const;
    bool validarMovimiento(Coordenada origen, Coordenada destino) const;
    void cambiarTurno();

public:
    Juego();
    ~Juego();

    void jugar();
};

#endif
