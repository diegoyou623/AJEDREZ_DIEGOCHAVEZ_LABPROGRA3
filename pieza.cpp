#include "pieza.h"
#include "tablero.h"

int Pieza::piezasEnMemoria = 0;

Pieza::Pieza(char color, char letra, const std::string& nombre)
    : color(color), letra(letra), nombre(nombre)
{
    piezasEnMemoria++;
}

Pieza::~Pieza()
{
    piezasEnMemoria--;
}

char Pieza::getColor() const
{
    return color;
}

char Pieza::getLetra() const
{
    return letra;
}

char Pieza::getSimbolo() const
{
    if (color == 'B') {
        return letra;
    }
    return (char)(letra - 'A' + 'a');
}

std::string Pieza::getNombre() const
{
    return nombre;
}

std::string Pieza::getNombreConArticulo() const
{
    if (letra == 'D' || letra == 'T') return "la " + nombre;
    return "el " + nombre;
}

bool Pieza::esEnemiga(const Pieza* otra) const
{
    return otra != nullptr && otra->color != color;
}

int Pieza::getPiezasEnMemoria()
{
    return piezasEnMemoria;
}

bool Pieza::caminoLibre(const Coordenada& origen, const Coordenada& destino,
                        const Tablero& tablero) const
{
    int pasoFila = 0;
    int pasoColumna = 0;

    if (destino.fila > origen.fila) pasoFila = 1;
    else if (destino.fila < origen.fila) pasoFila = -1;

    if (destino.columna > origen.columna) pasoColumna = 1;
    else if (destino.columna < origen.columna) pasoColumna = -1;

    int f = origen.fila + pasoFila;
    int c = origen.columna + pasoColumna;

    while (f != destino.fila || c != destino.columna) {
        if (tablero.obtener(f, c) != nullptr) {
            return false;
        }
        f += pasoFila;
        c += pasoColumna;
    }
    return true;
}
