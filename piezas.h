#ifndef PIEZAS_H
#define PIEZAS_H

#include "Pieza.h"

class Rey : public Pieza {
public:
    explicit Rey(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino) const override;
};

class Torre : public Pieza {
public:
    explicit Torre(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino) const override;
};

class Caballo : public Pieza {
public:
    explicit Caballo(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino) const override;
};

class Peon : public Pieza {
public:
    explicit Peon(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino) const override;
};

Pieza* crearPieza(char simbolo);

#endif