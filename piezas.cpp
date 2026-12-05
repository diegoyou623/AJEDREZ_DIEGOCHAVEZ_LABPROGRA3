#include "piezas.h"
#include "tablero.h"
#include <cstdlib>

Rey::Rey(char color) : Pieza(color, 'R', "Rey") {}

bool Rey::puedeMover(const Coordenada& origen, const Coordenada& destino,
                     const Tablero& tablero, bool validarCamino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return df <= 1 && dc <= 1 && (df + dc) > 0;
}

Dama::Dama(char color) : Pieza(color, 'D', "Dama") {}

bool Dama::puedeMover(const Coordenada& origen, const Coordenada& destino,
                      const Tablero& tablero, bool validarCamino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    bool recta = (df == 0) != (dc == 0);
    bool diagonal = (df == dc) && df > 0;

    if (!recta && !diagonal) return false;
    if (validarCamino) return caminoLibre(origen, destino, tablero);
    return true;
}

Torre::Torre(char color) : Pieza(color, 'T', "Torre") {}

bool Torre::puedeMover(const Coordenada& origen, const Coordenada& destino,
                       const Tablero& tablero, bool validarCamino) const
{
    int df = destino.fila - origen.fila;
    int dc = destino.columna - origen.columna;
    bool recta = (df == 0) != (dc == 0);

    if (!recta) return false;
    if (validarCamino) return caminoLibre(origen, destino, tablero);
    return true;
}

Alfil::Alfil(char color) : Pieza(color, 'A', "Alfil") {}

bool Alfil::puedeMover(const Coordenada& origen, const Coordenada& destino,
                       const Tablero& tablero, bool validarCamino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);

    if (df != dc || df == 0) return false;
    if (validarCamino) return caminoLibre(origen, destino, tablero);
    return true;
}

Caballo::Caballo(char color) : Pieza(color, 'C', "Caballo") {}

bool Caballo::puedeMover(const Coordenada& origen, const Coordenada& destino,
                         const Tablero& tablero, bool validarCamino) const
{
    int df = abs(destino.fila - origen.fila);
    int dc = abs(destino.columna - origen.columna);
    return (df == 2 && dc == 1) || (df == 1 && dc == 2);
}

Peon::Peon(char color) : Pieza(color, 'P', "Peon") {}

bool Peon::puedeMover(const Coordenada& origen, const Coordenada& destino,
                      const Tablero& tablero, bool validarCamino) const
{
    int direccion = 1;
    int filaInicial = 1;
    if (color == 'B') {
        direccion = -1;
        filaInicial = 6;
    }

    int df = destino.fila - origen.fila;
    int dc = destino.columna - origen.columna;
    Pieza* piezaDestino = tablero.obtener(destino);

    if (dc == 0) {
        if (piezaDestino != nullptr) return false;
        if (df == direccion) return true;
        if (df == 2 * direccion && origen.fila == filaInicial) {
            if (!validarCamino) return true;
            return tablero.obtener(origen.fila + direccion, origen.columna) == nullptr;
        }
        return false;
    }

    if ((dc == 1 || dc == -1) && df == direccion) {
        return esEnemiga(piezaDestino);
    }
    return false;
}

Pieza* crearPieza(char simbolo)
{
    char color = 'N';
    if (simbolo >= 'A' && simbolo <= 'Z') {
        color = 'B';
    }
    char letra = simbolo;
    if (letra >= 'a' && letra <= 'z') {
        letra = (char)(letra - 'a' + 'A');
    }

    switch (letra) {
    case 'R': return new Rey(color);
    case 'D': return new Dama(color);
    case 'T': return new Torre(color);
    case 'A': return new Alfil(color);
    case 'C': return new Caballo(color);
    case 'P': return new Peon(color);
    default:  return nullptr;
    }
}
