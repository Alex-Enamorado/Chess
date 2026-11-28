#include "Tablero.h"
#include <iostream>

using namespace std;

Tablero::Tablero() {
    casillas = new Pieza**[8];
    for (int f = 0; f < 8; f++) {
        casillas[f] = new Pieza*[8];
        for (int c = 0; c < 8; c++) {
            casillas[f][c] = nullptr;
        }
    }
}

Tablero::~Tablero() {
    for (int f = 0; f < 8; f++) {
        for (int c = 0; c < 8; c++) {
            delete casillas[f][c];
        }
        delete[] casillas[f];
    }
    delete[] casillas;
}

void Tablero::colocarPiezas() {
    char orden[] = {'T', 'C', 'A', 'D', 'R', 'A', 'C', 'T'};

    for (int c = 0; c < 8; c++) {
        casillas[0][c] = new Pieza(orden[c], false);
        casillas[1][c] = new Pieza('P', false);
        casillas[6][c] = new Pieza('P', true);
        casillas[7][c] = new Pieza(orden[c], true);
    }
}

void Tablero::mostrar() const {
    cout << endl;
    cout << "     a b c d e f g h" << endl;
    cout << "   +-----------------+" << endl;
    for (int f = 0; f < 8; f++) {
        cout << " " << 8 - f << " | ";
        for (int c = 0; c < 8; c++) {
            if (casillas[f][c] == nullptr) {
                cout << ".";
            } else {
                cout << casillas[f][c]->getSimbolo();
            }
            cout << " ";
        }
        cout << "| " << 8 - f << endl;
    }
    cout << "   +-----------------+" << endl;
    cout << "     a b c d e f g h" << endl << endl;
}

Pieza* Tablero::getPieza(Coordenada c) const {
    return casillas[c.fila][c.columna];
}

// Si en el destino habia una pieza se borra (captura)
void Tablero::moverPieza(Coordenada origen, Coordenada destino) {
    delete casillas[destino.fila][destino.columna];
    casillas[destino.fila][destino.columna] = casillas[origen.fila][origen.columna];
    casillas[origen.fila][origen.columna] = nullptr;
}
