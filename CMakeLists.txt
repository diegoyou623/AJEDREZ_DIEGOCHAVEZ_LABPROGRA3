cmake_minimum_required(VERSION 3.16)

project(AJEDREZ_DIEGOCHAVEZ_LABPROGRA3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(AJEDREZ_DIEGOCHAVEZ_LABPROGRA3 main.cpp
    coordenada.h coordenada.cpp
    pieza.h pieza.cpp
    piezas.h piezas.cpp
    tablero.h tablero.cpp
    historial.h historial.cpp
    jugador.h jugador.cpp
    ranking.h ranking.cpp
    gestorpartidas.h gestorpartidas.cpp
    consola.h consola.cpp
    juego.h juego.cpp
    aplicacion.h aplicacion.cpp)

if(WIN32)
    target_link_options(AJEDREZ_DIEGOCHAVEZ_LABPROGRA3 PRIVATE -static)
endif()

include(GNUInstallDirs)
install(TARGETS AJEDREZ_DIEGOCHAVEZ_LABPROGRA3
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
