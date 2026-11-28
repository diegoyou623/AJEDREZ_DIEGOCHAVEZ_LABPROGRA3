#include "Piezas.h"
#include <cstdlib>

Rey::Rey(char color) : Pieza(color, 'R', "Rey") {}

bool Rey::puedeMover(const Coordenada& origen, const Coordenada& destino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return df <= 1 && dc <= 1 && (df + dc) > 0;
}

Torre::Torre(char color) : Pieza(color, 'T', "Torre") {}

bool Torre::puedeMover(const Coordenada& origen, const Coordenada& destino) const
{
    int df = destino.fila - origen.fila;
    int dc = destino.columna - origen.columna;
    return (df == 0) != (dc == 0);
}

Caballo::Caballo(char color) : Pieza(color, 'C', "Caballo") {}

bool Caballo::puedeMover(const Coordenada& origen, const Coordenada& destino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return (df == 2 && dc == 1) || (df == 1 && dc == 2);
}

Peon::Peon(char color) : Pieza(color, 'P', "Peon") {}

bool Peon::puedeMover(const Coordenada& origen, const Coordenada& destino) const
{
    int direccion = (color == 'B') ? -1 : 1;
    int filaInicial = (color == 'B') ? 6 : 1;

    int df = destino.fila - origen.fila;
    int dc = destino.columna - origen.columna;

    if (dc != 0) return false;
    if (df == direccion) return true;
    if (df == 2 * direccion && origen.fila == filaInicial) return true;
    return false;
}

Pieza* crearPieza(char simbolo)
{
    char color = (simbolo >= 'A' && simbolo <= 'Z') ? 'B' : 'N';
    char letra = simbolo;
    if (letra >= 'a' && letra <= 'z') {
        letra = static_cast<char>(letra - 'a' + 'A');
    }

    switch (letra) {
    case 'R': return new Rey(color);
    case 'T': return new Torre(color);
    case 'C': return new Caballo(color);
    case 'P': return new Peon(color);
    default:  return nullptr;
    }
}