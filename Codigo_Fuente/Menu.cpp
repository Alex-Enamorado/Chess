#include "Menu.h"
#include "Juego.h"
#include <iostream>
#include <limits>

using namespace std;

Menu::Menu() {}

Menu::~Menu() {}

void Menu::ejecutar() {
    int opcion;
    do {
        mostrarOpciones();
        opcion = leerOpcion(0, 4);

        switch (opcion) {
        case 1: {
            Juego* juego = new Juego();
            juego->iniciar();
            delete juego;
            break;
        }
        case 2: proximamente("Nivel 3 - Guardar / cargar partidas"); break;
        case 3: proximamente("Nivel 4 - Ranking de jugadores"); break;
        case 4: mostrarInstrucciones(); break;
        case 0: cout << "Hasta luego.\n"; break;
        }
    } while (opcion != 0);
}

void Menu::mostrarOpciones() const {
    cout << "\n==============================\n";
    cout << "        AJEDREZ BASICO\n";
    cout << "==============================\n";
    cout << " 1. Nueva partida\n";
    cout << " 2. Cargar partida   (proximamente)\n";
    cout << " 3. Ranking          (proximamente)\n";
    cout << " 4. Instrucciones\n";
    cout << " 0. Salir\n";
    cout << "------------------------------\n";
}

// Lee un entero y repite hasta que este en el rango [minimo, maximo].
int Menu::leerOpcion(int minimo, int maximo) const {
    int opcion;
    while (true) {
        cout << "Opcion: ";
        if (cin >> opcion && opcion >= minimo && opcion <= maximo) {
            return opcion;
        }
        cout << "Opcion invalida. Escribe un numero entre " << minimo
             << " y " << maximo << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void Menu::mostrarInstrucciones() const {
    cout << "\n--- INSTRUCCIONES ---\n";
    cout << "- Se abre una ventana con el tablero.\n";
    cout << "- Clic en una pieza de tu color para seleccionarla.\n";
    cout << "- Clic en la casilla destino para moverla.\n";
    cout << "- Empiezan las blancas; el turno se ve en el titulo de la ventana.\n";
    cout << "- En consola se muestra cada movimiento y el tablero en texto\n";
    cout << "  (MAYUSCULAS = blancas, minusculas = negras).\n";
    cout << "- Cierra la ventana para volver a este menu.\n";
    cout << "\nGraficos: \"Pixel Chess\" por Dani Maccari (dani-maccari.itch.io)\n";
}

void Menu::proximamente(const char* nivel) const {
    cout << "\n[" << nivel << "] todavia no esta implementado.\n";
}
