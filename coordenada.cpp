#include "Coordenada.h"

bool textoACoordenada(const std::string& texto, Coordenada& resultado)
{
    if (texto.length() != 2) {
        return false;
    }

    char letra = texto[0];
    char numero = texto[1];

    if (letra >= 'A' && letra <= 'H') {
        letra = letra - 'A' + 'a';
    }

    if (letra < 'a' || letra > 'h' || numero < '1' || numero > '8') {
        return false;
    }

    resultado.columna = letra - 'a';
    resultado.fila = 8 - (numero - '0');
    return true;
}

std::string coordenadaATexto(const Coordenada& c)
{
    std::string texto = "  ";
    texto[0] = static_cast<char>('a' + c.columna);
    texto[1] = static_cast<char>('0' + (8 - c.fila));
    return texto;
}

bool coordenadaValida(const Coordenada& c)
{
    return c.fila >= 0 && c.fila < 8 && c.columna >= 0 && c.columna < 8;
}

Coordenada crearCoordenada(int fila, int columna)
{
    Coordenada c;
    c.fila = fila;
    c.columna = columna;
    return c;
}