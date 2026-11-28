#include "Pieza.h"

Pieza::Pieza(char color, char letra, const std::string& nombre)
    : color(color), letra(letra), nombre(nombre)
{
}

Pieza::~Pieza()
{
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
    return static_cast<char>(letra - 'A' + 'a');
}

std::string Pieza::getNombre() const
{
    return nombre;
}