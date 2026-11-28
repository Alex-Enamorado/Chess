#include "Juego.h"
#include <iostream>

Juego::Juego() {
    tablero = new Tablero();
    turnoBlancas = true;
}

Juego::~Juego() {
    delete tablero;
}

void Juego::jugar() {
    string textoOrigen;
    string textoDestino;
    Coordenada origen;
    Coordenada destino;

    tablero->colocarPiezas();
    tablero->mostrar();

    while (true) {
        if (turnoBlancas) {
            cout << "Turno de las BLANCAS (mayusculas)" << endl;
        } else {
            cout << "Turno de las NEGRAS (minusculas)" << endl;
        }

        cout << "Movimiento (ej: e2 e4) o 'salir': ";
        cin >> textoOrigen;
        if (cin.fail() || textoOrigen == "salir") {
            break;
        }
        cin >> textoDestino;

        if (!convertirCasilla(textoOrigen, origen) || !convertirCasilla(textoDestino, destino)) {
            cout << "Casilla invalida. Usa una letra de a-h y un numero de 1-8." << endl;
            continue;
        }

        if (!validarMovimiento(origen, destino)) {
            continue;
        }

        if (tablero->getPieza(destino) != nullptr) {
            cout << "Captura!" << endl;
        }
        tablero->moverPieza(origen, destino);
        // Nivel 3: guardar el movimiento en el historial

        tablero->mostrar();
        cambiarTurno();
    }
}

// Convierte un texto como "e2" a fila y columna de la matriz
bool Juego::convertirCasilla(string texto, Coordenada& casilla) const {
    if (texto.length() != 2) {
        return false;
    }

    char letra = texto[0];
    char numero = texto[1];

    if (letra < 'a' || letra > 'h') {
        return false;
    }
    if (numero < '1' || numero > '8') {
        return false;
    }

    casilla.columna = letra - 'a';
    casilla.fila = 8 - (numero - '0');
    return true;
}

bool Juego::validarMovimiento(Coordenada origen, Coordenada destino) const {
    Pieza* pieza = tablero->getPieza(origen);
    Pieza* piezaDestino = tablero->getPieza(destino);

    if (pieza == nullptr) {
        cout << "No hay ninguna pieza en esa casilla." << endl;
        return false;
    }
    if (pieza->esBlanca() != turnoBlancas) {
        cout << "Esa pieza no es tuya." << endl;
        return false;
    }
    if (piezaDestino != nullptr && piezaDestino->esBlanca() == turnoBlancas) {
        cout << "No puedes capturar tu propia pieza." << endl;
        return false;
    }
    if (!pieza->movimientoValido(origen, destino, piezaDestino != nullptr)) {
        cout << "Esa pieza no se mueve asi." << endl;
        return false;
    }
    // Nivel 2: revisar que no haya piezas en el camino

    return true;
}

void Juego::cambiarTurno() {
    turnoBlancas = !turnoBlancas;
    // Nivel 4: revisar si el rey quedo en jaque
}
