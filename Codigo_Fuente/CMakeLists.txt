cmake_minimum_required(VERSION 3.16)

project(Ajedrez LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Ajedrez
    main.cpp
    Coordenada.h
    Pieza.h Pieza.cpp
    Tablero.h Tablero.cpp
    Juego.h Juego.cpp
    Menu.h Menu.cpp
)
