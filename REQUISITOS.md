# Ajedrez Básico: dónde va cada requisito

Leyenda: ✅ hecho · ⏳ pendiente (ya está marcado con un comentario `// NIVEL X` en el código)

## Niveles

| Nivel | Requisito | Estado | Dónde |
|---|---|---|---|
| 1 | Tablero 8x8 con matriz de punteros | ✅ | `Tablero.h/.cpp` → `Pieza*** casillas` (new/delete en constructor/destructor) |
| 1 | Representación de piezas | ✅ | `Pieza.h/.cpp` (clase abstracta + Rey, Torre, Peon, Caballo, Alfil, Dama) + sprites en `Juego::dibujar()` |
| 1 | Movimiento básico Rey, Torre, Peón, Caballo (sin obstáculos) | ✅ | `movimientoValido()` de cada pieza en `Pieza.cpp` |
| 1 | Sistema de turnos | ✅ | `Juego::procesarClic()` y `Juego::cambiarTurno()` |
| 2 | Colisiones / trayectorias | ⏳ | Nueva función `Tablero::caminoLibre(origen, destino)` llamada en `Juego::intentarMover()` |
| 2 | Captura de piezas rivales | ✅ básica | `Tablero::moverPieza()` borra la pieza del destino (`delete`) |
| 2 | Bloquear movimientos inválidos | ✅ básica | `Juego::intentarMover()` + no se puede mover a casilla propia (`procesarClic`) |
| 3 | Historial dinámico de movimientos | ⏳ | Nueva clase `Historial` = lista enlazada propia (`struct NodoMovimiento*`), se agrega en `Juego::intentarMover()` |
| 3 | Guardar / cargar partida en archivo | ⏳ | Nueva clase `ArchivoPartida` con `ofstream`/`ifstream`; se guarda el `getSimbolo()` de cada casilla + turno |
| 3 | Menú de gestión de partidas | ⏳ | Opción 2 de `Menu.cpp` (hoy dice "próximamente") |
| 4 | Detección de jaque | ⏳ | `Tablero::estaEnJaque(Color)`: buscar al Rey y ver si alguna pieza rival lo puede atacar; se llama en `Juego::cambiarTurno()` |
| 4 | Ranking de jugadores con estadísticas | ⏳ | Nuevas clases `Jugador` (nombre, ganadas, perdidas, movimientos) y `Ranking` (arreglo dinámico `Jugador**`, guardado en `ranking.txt`) |
| 4 | Ordenamiento dinámico | ⏳ | `Ranking::ordenarBurbuja()` (por partidas ganadas) |

## Requisitos técnicos obligatorios

| Requisito | Estado | Dónde |
|---|---|---|
| POO | ✅ | Clases `Pieza` (+6 hijas), `Tablero`, `Juego`, `Menu` |
| Constructores y destructores | ✅ | `Tablero` (crea/borra la matriz), `Juego` (crea/borra tablero y ventana) |
| Encapsulamiento | ✅ | Atributos `private`/`protected` + getters |
| Memoria dinámica | ✅ | `new`/`delete` en `Tablero`, `Juego`, `Menu` (crea el `Juego`) |
| Punteros y doble puntero | ✅ | `Pieza***` / `Pieza**` en `Tablero`; `Jugador**` en `Ranking` (pendiente) |
| Archivos | ⏳ | Nivel 3 (`ArchivoPartida`) y Nivel 4 (`ranking.txt`) |
| Separación .h / .cpp | ✅ | Cada clase en su par de archivos |
| Validaciones | ✅ | `Menu::leerOpcion()` (entrada no numérica / fuera de rango), `Coordenada::esValida()`, movimientos |
| Ordenamiento | ⏳ | `Ranking::ordenarBurbuja()` |
| Búsqueda | ⏳ | `Ranking::buscarJugador(nombre)` (búsqueda lineal) y búsqueda del Rey en `estaEnJaque()` |
| Mínimo 4 clases | ✅ | Ya hay 9 (contando las piezas) |
| struct para entidades | ✅ | `struct Coordenada` |
| Menú inicial | ✅ | `Menu.cpp` |
| main solo como controlador | ✅ | `main.cpp` solo crea `Menu` y llama `ejecutar()` |
| No usar vector/list/map | ✅ | No se usan; todo con arreglos y punteros propios |

## Elementos investigados (mínimo 2, para la bitácora)

1. **SFML** (librería gráfica): ventana, `sf::Texture`, `sf::Sprite`, `setTextureRect` para recortar cada pieza del sprite sheet, `sf::View` para escalar el pixel art, eventos del mouse. Se descarga sola con **CMake FetchContent**.
2. **Polimorfismo con funciones virtuales puras** (`virtual ... = 0`): cada pieza decide su propio movimiento.
3. (Para nivel 3/4) `fstream` para archivos y `<ctime>` para fecha de las partidas.

## Cómo abrirlo en Qt Creator

1. *File → Open File or Project* → `Codigo_Fuente/CMakeLists.txt`.
2. Elegir el kit **MinGW** y dar *Configure* (la primera vez descarga SFML, tarda unos minutos y necesita internet).
3. Ejecutar (botón verde). Sale el menú en consola; la opción 1 abre el tablero.
