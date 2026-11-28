#ifndef TABLERO_H
#define TABLERO_H

#include "Coordenada.h"
#include "Pieza.h"

class Tablero {
private:
    Pieza*** casillas;

public:
    static const int TAM = 8;

    Tablero();
    ~Tablero();

    void limpiar();
    void colocarPosicionInicial();

    Pieza* obtener(const Coordenada& c) const;
    void mover(const Coordenada& origen, const Coordenada& destino);

    void mostrar() const;
};

#endif