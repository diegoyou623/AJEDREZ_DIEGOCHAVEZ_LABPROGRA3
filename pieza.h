#ifndef PIEZA_H
#define PIEZA_H

#include <string>
#include "coordenada.h"

class Tablero;

class Pieza {
protected:
    char color;
    char letra;
    std::string nombre;

    bool caminoLibre(const Coordenada& origen, const Coordenada& destino,
                     const Tablero& tablero) const;

private:
    static int piezasEnMemoria;

public:
    Pieza(char color, char letra, const std::string& nombre);
    virtual ~Pieza();

    char getColor() const;
    char getLetra() const;
    char getSimbolo() const;
    std::string getNombre() const;
    std::string getNombreConArticulo() const;
    bool esEnemiga(const Pieza* otra) const;

    virtual bool puedeMover(const Coordenada& origen, const Coordenada& destino,
                            const Tablero& tablero, bool validarCamino) const = 0;

    static int getPiezasEnMemoria();
};

#endif
