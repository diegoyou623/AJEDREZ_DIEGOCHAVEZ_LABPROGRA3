#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include "Tablero.h"

class Juego {
private:
    Tablero* tablero;
    std::string nombreBlancas;
    std::string nombreNegras;
    char turno;
    int jugadas;
    std::string mensaje;

    bool validarMovimiento(const Coordenada& origen, const Coordenada& destino,
                           std::string& error) const;
    bool procesarJugada(const std::string& entrada);
    std::string nombreDe(char color) const;

public:
    Juego();
    ~Juego();

    void nuevaPartida(const std::string& blancas, const std::string& negras);
    void jugar();
};

#endif