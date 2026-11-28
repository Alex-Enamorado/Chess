cmake_minimum_required(VERSION 3.16)
project(AjedrezBasico LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------
# SFML (libreria investigada #1): se descarga sola la primera vez
# que Qt Creator configura el proyecto (necesita internet una vez).
# Se usa SOLO para dibujar el tablero con los sprites de pixel chess.
# ---------------------------------------------------------------
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SFML
    URL https://github.com/SFML/SFML/archive/refs/tags/2.6.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP ON)
FetchContent_MakeAvailable(SFML)

add_executable(AjedrezBasico
    main.cpp
    Coordenada.h
    Pieza.h      Pieza.cpp
    Tablero.h    Tablero.cpp
    Juego.h      Juego.cpp
    Menu.h       Menu.cpp
)

target_link_libraries(AjedrezBasico PRIVATE sfml-graphics)

# Ejecutable autocontenido (no pide DLLs de MinGW en otra PC)
if(MINGW)
    target_link_options(AjedrezBasico PRIVATE -static)
endif()

# Copia las imagenes junto al ejecutable
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
