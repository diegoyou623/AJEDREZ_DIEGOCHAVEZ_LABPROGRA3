#include "Tablero.h"
#include "Piezas.h"
#include <iostream>

using namespace std;

Tablero::Tablero()
{
    casillas = new Pieza**[TAM];
    for (int f = 0; f < TAM; f++) {
        casillas[f] = new Pieza*[TAM];
        for (int c = 0; c < TAM; c++) {
            casillas[f][c] = nullptr;
        }
    }
}

Tablero::~Tablero()
{
    limpiar();
    for (int f = 0; f < TAM; f++) {
        delete[] casillas[f];
    }
    delete[] casillas;
}

void Tablero::limpiar()
{
    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            delete casillas[f][c];
            casillas[f][c] = nullptr;
        }
    }
}

void Tablero::colocarPosicionInicial()
{
    limpiar();

    const char* filaPrincipal = "TC..R.CT";

    for (int c = 0; c < TAM; c++) {
        char s = filaPrincipal[c];
        if (s != '.') {
            casillas[7][c] = crearPieza(s);
            casillas[0][c] = crearPieza(static_cast<char>(s - 'A' + 'a'));
        }
        casillas[6][c] = crearPieza('P');
        casillas[1][c] = crearPieza('p');
    }
}

Pieza* Tablero::obtener(const Coordenada& c) const
{
    if (!coordenadaValida(c)) return nullptr;
    return casillas[c.fila][c.columna];
}

void Tablero::mover(const Coordenada& origen, const Coordenada& destino)
{
    casillas[destino.fila][destino.columna] = casillas[origen.fila][origen.columna];
    casillas[origen.fila][origen.columna] = nullptr;
}

void Tablero::mostrar() const
{
    cout << "\n       a   b   c   d   e   f   g   h\n";
    cout << "     +---+---+---+---+---+---+---+---+\n";
    for (int f = 0; f < TAM; f++) {
        cout << "   " << (8 - f) << " |";
        for (int c = 0; c < TAM; c++) {
            Pieza* p = casillas[f][c];
            if (p != nullptr) {
                cout << ' ' << p->getSimbolo() << ' ';
            } else {
                cout << "   ";
            }
            cout << '|';
        }
        cout << ' ' << (8 - f) << "\n";
        cout << "     +---+---+---+---+---+---+---+---+\n";
    }
    cout << "       a   b   c   d   e   f   g   h\n";
    cout << "   MAYUSCULAS = Blancas   minusculas = negras\n";
    cout << "   R=Rey  T=Torre  C=Caballo  P=Peon\n";
}