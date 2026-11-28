#ifndef JUEGO_H
#define JUEGO_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Tablero.h"

// Controla una partida: turnos, clics del mouse y dibujo con los assets.
class Juego {
private:
    Tablero* tablero;
    Color turno;
    bool haySeleccion;
    Coordenada seleccion;

    sf::RenderWindow* ventana;
    sf::Texture texTablero;
    sf::Texture texBlancas;
    sf::Texture texNegras;
    sf::Texture texCursor;

    bool cargarAssets();
    Coordenada pixelACasilla(sf::Vector2f punto) const;
    void procesarClic(Coordenada casilla);
    bool intentarMover(Coordenada origen, Coordenada destino);
    void cambiarTurno();
    void actualizarTitulo();
    void dibujar();
    std::string nombreCasilla(Coordenada c) const;   // ej: "e2"

public:
    Juego();
    ~Juego();

    void iniciar();
};

#endif // JUEGO_H
