#ifndef COORDENADA_H
#define COORDENADA_H

#include <string>

struct Coordenada {
    int fila;
    int columna;
};

bool textoACoordenada(const std::string& texto, Coordenada& resultado);

std::string coordenadaATexto(const Coordenada& c);

bool coordenadaValida(const Coordenada& c);

Coordenada crearCoordenada(int fila, int columna);

#endif
