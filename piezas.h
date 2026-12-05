#ifndef PIEZAS_H
#define PIEZAS_H

#include "pieza.h"

class Rey : public Pieza {
public:
    explicit Rey(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

class Dama : public Pieza {
public:
    explicit Dama(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

class Torre : public Pieza {
public:
    explicit Torre(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

class Alfil : public Pieza {
public:
    explicit Alfil(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

class Caballo : public Pieza {
public:
    explicit Caballo(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

class Peon : public Pieza {
public:
    explicit Peon(char color);
    bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                    const Tablero& tablero, bool validarCamino) const override;
};

Pieza* crearPieza(char simbolo);

#endif
