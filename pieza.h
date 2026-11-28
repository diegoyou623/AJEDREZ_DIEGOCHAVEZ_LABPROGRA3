#ifndef PIEZA_H
#define PIEZA_H

#include <string>
#include "Coordenada.h"

class Pieza {
protected:
    char color;
    char letra;
    std::string nombre;

public:
    Pieza(char color, char letra, const std::string& nombre);
    virtual ~Pieza();

    char getColor() const;
    char getLetra() const;
    char getSimbolo() const;
    std::string getNombre() const;

    virtual bool puedeMover(const Coordenada& origen, const Coordenada& destino) const = 0;
};

#endif