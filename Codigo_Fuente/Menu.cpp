#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include "Menu.h"
#include "Juego.h"

using namespace std;

// Si Qt Creator corre el programa en "Application Output" no se puede escribir.
// En ese caso se vuelve a abrir el mismo .exe en una ventana de consola nueva.
bool Menu::abrirEnConsola() const {
    if (_isatty(_fileno(stdin))) {
        return false;
    }

    char ruta[MAX_PATH];
    GetModuleFileNameA(NULL, ruta, MAX_PATH);

    string comando = "start \"Ajedrez\" \"" + string(ruta) + "\"";
    system(comando.c_str());
    return true;
}

void Menu::ejecutar() {
    int opcion;

    if (abrirEnConsola()) {
        return;
    }

    do {
        mostrarOpciones();
        opcion = leerOpcion();

        switch (opcion) {
        case 1: {
            Juego* juego = new Juego();
            juego->jugar();
            delete juego;
            break;
        }
        case 2:
            cout << "Cargar partida: todavia no disponible." << endl;
            break;
        case 3:
            cout << "Ranking: todavia no disponible." << endl;
            break;
        case 4:
            mostrarInstrucciones();
            break;
        case 0:
            cout << "Adios." << endl;
            break;
        }
    } while (opcion != 0);
}

void Menu::mostrarOpciones() const {
    cout << endl;
    cout << "===== AJEDREZ BASICO =====" << endl;
    cout << "1. Nueva partida" << endl;
    cout << "2. Cargar partida" << endl;
    cout << "3. Ranking" << endl;
    cout << "4. Instrucciones" << endl;
    cout << "0. Salir" << endl;
}

// Pide un numero hasta que sea valido (0 a 4)
int Menu::leerOpcion() const {
    int opcion;

    cout << "Opcion: ";
    cin >> opcion;

    while (cin.fail() || opcion < 0 || opcion > 4) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Opcion invalida, escribe un numero del 0 al 4: ";
        cin >> opcion;
    }
    return opcion;
}

void Menu::mostrarInstrucciones() const {
    cout << endl;
    cout << "----- INSTRUCCIONES -----" << endl;
    cout << "Las blancas son MAYUSCULAS y las negras minusculas." << endl;
    cout << "R = rey, D = dama, T = torre, A = alfil, C = caballo, P = peon" << endl;
    cout << "Para mover escribe la casilla de origen y la de destino." << endl;
    cout << "Ejemplo: e2 e4" << endl;
    cout << "Escribe 'salir' para volver al menu." << endl;
}
