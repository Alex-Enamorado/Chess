#include "Tablero.h"
#include <iostream>

using namespace std;

Tablero::Tablero() {
    casillas = new Pieza**[TAM];
    for (int f = 0; f < TAM; f++) {
        casillas[f] = new Pieza*[TAM];
        for (int c = 0; c < TAM; c++) {
            casillas[f][c] = nullptr;
        }
    }
}

Tablero::~Tablero() {
    vaciar();
    for (int f = 0; f < TAM; f++) {
        delete[] casillas[f];
    }
    delete[] casillas;
}

void Tablero::vaciar() {
    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            delete casillas[f][c];
            casillas[f][c] = nullptr;
        }
    }
}

void Tablero::inicializar() {
    vaciar();

    // Fila trasera: Torre, Caballo, Alfil, Dama, Rey, Alfil, Caballo, Torre
    for (int i = 0; i < 2; i++) {
        Color color = (i == 0) ? NEGRO : BLANCO;
        int filaTrasera = (i == 0) ? 0 : 7;
        int filaPeones = (i == 0) ? 1 : 6;

        casillas[filaTrasera][0] = new Torre(color);
        casillas[filaTrasera][1] = new Caballo(color);
        casillas[filaTrasera][2] = new Alfil(color);
        casillas[filaTrasera][3] = new Dama(color);
        casillas[filaTrasera][4] = new Rey(color);
        casillas[filaTrasera][5] = new Alfil(color);
        casillas[filaTrasera][6] = new Caballo(color);
        casillas[filaTrasera][7] = new Torre(color);

        for (int c = 0; c < TAM; c++) {
            casillas[filaPeones][c] = new Peon(color);
        }
    }
}

Pieza* Tablero::getPieza(Coordenada c) const {
    if (!c.esValida()) return nullptr;
    return casillas[c.fila][c.columna];
}

// Mueve la pieza. Si habia una pieza en el destino se elimina (captura).
// La validacion se hace antes, en Juego.
void Tablero::moverPieza(Coordenada origen, Coordenada destino) {
    delete casillas[destino.fila][destino.columna];
    casillas[destino.fila][destino.columna] = casillas[origen.fila][origen.columna];
    casillas[origen.fila][origen.columna] = nullptr;
}

void Tablero::imprimirConsola() const {
    cout << "\n    a b c d e f g h\n";
    for (int f = 0; f < TAM; f++) {
        cout << "  " << (TAM - f) << " ";
        for (int c = 0; c < TAM; c++) {
            Pieza* p = casillas[f][c];
            cout << (p ? p->getSimbolo() : '.') << ' ';
        }
        cout << (TAM - f) << "\n";
    }
    cout << "    a b c d e f g h\n\n";
}
