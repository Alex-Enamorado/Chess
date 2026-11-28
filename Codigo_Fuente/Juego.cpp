#include "Juego.h"
#include <iostream>

using namespace std;

// Medidas de los assets (en pixeles de la imagen original)
const int TAM_IMAGEN = 142;   // board_plain_01.png mide 142x142
const int BORDE = 7;          // la primera casilla empieza en el pixel 7
const int CASILLA = 16;       // cada casilla y cada pieza miden 16x16
const int ESCALA = 4;         // la ventana se ve 4 veces mas grande

Juego::Juego()
    : tablero(new Tablero()), turno(BLANCO), haySeleccion(false),
      seleccion{0, 0}, ventana(nullptr) {}

Juego::~Juego() {
    delete tablero;
    delete ventana;
}

bool Juego::cargarAssets() {
    return texTablero.loadFromFile("assets/boards/board_plain_01.png")
        && texBlancas.loadFromFile("assets/16x16 pieces/WhitePieces.png")
        && texNegras.loadFromFile("assets/16x16 pieces/BlackPieces.png")
        && texCursor.loadFromFile("assets/cursor.png");
}

void Juego::iniciar() {
    if (!cargarAssets()) {
        cout << "Error: no se encontraron las imagenes en la carpeta assets/.\n";
        return;
    }

    tablero->inicializar();
    turno = BLANCO;
    haySeleccion = false;

    ventana = new sf::RenderWindow(sf::VideoMode(TAM_IMAGEN * ESCALA, TAM_IMAGEN * ESCALA),
                                   "Ajedrez", sf::Style::Titlebar | sf::Style::Close);
    // La "vista" trabaja en pixeles de la imagen original (142x142).
    ventana->setView(sf::View(sf::FloatRect(0, 0, TAM_IMAGEN, TAM_IMAGEN)));
    ventana->setMouseCursorVisible(false);   // usamos cursor.png
    ventana->setFramerateLimit(60);
    actualizarTitulo();

    cout << "\nPartida iniciada. Juega en la ventana; cierrala para volver al menu.\n";
    tablero->imprimirConsola();

    while (ventana->isOpen()) {
        sf::Event evento;
        while (ventana->pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                ventana->close();
            } else if (evento.type == sf::Event::MouseButtonPressed
                       && evento.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f punto = ventana->mapPixelToCoords(
                    sf::Vector2i(evento.mouseButton.x, evento.mouseButton.y));
                procesarClic(pixelACasilla(punto));
            }
        }
        dibujar();
    }

    delete ventana;
    ventana = nullptr;
    // NIVEL 3: preguntar aqui si se desea guardar la partida en archivo.
}

Coordenada Juego::pixelACasilla(sf::Vector2f punto) const {
    Coordenada c;
    c.columna = ((int)punto.x - BORDE) / CASILLA;
    c.fila = ((int)punto.y - BORDE) / CASILLA;
    if (punto.x < BORDE || punto.y < BORDE) {
        c.fila = -1;   // clic en el borde: casilla invalida
    }
    return c;
}

// Primer clic: selecciona una pieza propia. Segundo clic: intenta moverla.
void Juego::procesarClic(Coordenada casilla) {
    if (!casilla.esValida()) return;

    Pieza* pieza = tablero->getPieza(casilla);

    if (pieza != nullptr && pieza->getColor() == turno) {
        seleccion = casilla;           // (re)seleccionar pieza propia
        haySeleccion = true;
        return;
    }

    if (!haySeleccion) {
        cout << "Selecciona una pieza de las " << (turno == BLANCO ? "blancas" : "negras") << ".\n";
        return;
    }

    if (intentarMover(seleccion, casilla)) {
        cambiarTurno();
    }
    haySeleccion = false;
}

bool Juego::intentarMover(Coordenada origen, Coordenada destino) {
    Pieza* pieza = tablero->getPieza(origen);
    Pieza* piezaDestino = tablero->getPieza(destino);

    if (!pieza->movimientoValido(origen, destino, piezaDestino)) {
        cout << "Movimiento invalido para esa pieza.\n";
        return false;
    }
    // NIVEL 2: validar colisiones/trayectoria aqui antes de mover.

    cout << (turno == BLANCO ? "Blancas: " : "Negras:  ")
         << pieza->getSimbolo() << " " << nombreCasilla(origen)
         << " -> " << nombreCasilla(destino) << "\n";
    // NIVEL 3: agregar este movimiento al historial dinamico.

    tablero->moverPieza(origen, destino);
    tablero->imprimirConsola();
    return true;
}

void Juego::cambiarTurno() {
    turno = (turno == BLANCO) ? NEGRO : BLANCO;
    actualizarTitulo();
    // NIVEL 4: revisar si el rey del nuevo turno esta en jaque.
}

void Juego::actualizarTitulo() {
    ventana->setTitle(turno == BLANCO ? "Ajedrez - Turno: BLANCAS" : "Ajedrez - Turno: NEGRAS");
}

string Juego::nombreCasilla(Coordenada c) const {
    string s;
    s += (char)('a' + c.columna);
    s += (char)('0' + (8 - c.fila));
    return s;
}

void Juego::dibujar() {
    ventana->clear();

    // 1) Tablero
    sf::Sprite fondo(texTablero);
    ventana->draw(fondo);

    // 2) Casilla seleccionada
    if (haySeleccion) {
        sf::RectangleShape marca(sf::Vector2f(CASILLA, CASILLA));
        marca.setPosition(BORDE + seleccion.columna * CASILLA, BORDE + seleccion.fila * CASILLA);
        marca.setFillColor(sf::Color(255, 220, 0, 110));
        ventana->draw(marca);
    }

    // 3) Piezas: se recorta la pieza correcta del sprite sheet segun su tipo
    for (int f = 0; f < Tablero::TAM; f++) {
        for (int c = 0; c < Tablero::TAM; c++) {
            Pieza* p = tablero->getPieza(Coordenada{f, c});
            if (p == nullptr) continue;

            sf::Sprite sprite(p->getColor() == BLANCO ? texBlancas : texNegras);
            sprite.setTextureRect(sf::IntRect(p->getTipo() * CASILLA, 0, CASILLA, CASILLA));
            sprite.setPosition(BORDE + c * CASILLA, BORDE + f * CASILLA);
            ventana->draw(sprite);
        }
    }

    // 4) Cursor (cursor.png tiene 3 cuadros de 16x16)
    sf::Vector2f mouse = ventana->mapPixelToCoords(sf::Mouse::getPosition(*ventana));
    sf::Sprite cursor(texCursor);
    cursor.setTextureRect(sf::IntRect(haySeleccion ? 2 * CASILLA : 0, 0, CASILLA, CASILLA));
    cursor.setPosition(mouse.x - 4, mouse.y - 4);
    ventana->draw(cursor);

    ventana->display();
}
