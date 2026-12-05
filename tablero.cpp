#include "tablero.h"
#include "piezas.h"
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

void Tablero::colocarPosicionInicial(int nivel)
{
    limpiar();

    const char* filaPrincipal = "TCADRACT";
    if (nivel == 1) {
        filaPrincipal = "TC..R.CT";
    }

    for (int c = 0; c < TAM; c++) {
        char s = filaPrincipal[c];
        if (s != '.') {
            casillas[7][c] = crearPieza(s);
            casillas[0][c] = crearPieza((char)(s - 'A' + 'a'));
        }
        casillas[6][c] = crearPieza('P');
        casillas[1][c] = crearPieza('p');
    }
}

Pieza* Tablero::obtener(int fila, int columna) const
{
    if (fila < 0 || fila >= TAM || columna < 0 || columna >= TAM) {
        return nullptr;
    }
    return casillas[fila][columna];
}

Pieza* Tablero::obtener(const Coordenada& c) const
{
    return obtener(c.fila, c.columna);
}

void Tablero::colocar(const Coordenada& c, Pieza* pieza)
{
    if (coordenadaValida(c)) {
        casillas[c.fila][c.columna] = pieza;
    }
}

Pieza* Tablero::quitar(const Coordenada& c)
{
    if (!coordenadaValida(c)) return nullptr;
    Pieza* p = casillas[c.fila][c.columna];
    casillas[c.fila][c.columna] = nullptr;
    return p;
}

void Tablero::reemplazar(const Coordenada& c, Pieza* nueva)
{
    if (!coordenadaValida(c)) return;
    delete casillas[c.fila][c.columna];
    casillas[c.fila][c.columna] = nueva;
}

bool Tablero::buscarRey(char color, Coordenada& posicion) const
{
    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            Pieza* p = casillas[f][c];
            if (p != nullptr && p->getLetra() == 'R' && p->getColor() == color) {
                posicion = crearCoordenada(f, c);
                return true;
            }
        }
    }
    return false;
}

int Tablero::contarPiezas(char color) const
{
    int total = 0;
    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            if (casillas[f][c] != nullptr && casillas[f][c]->getColor() == color) {
                total++;
            }
        }
    }
    return total;
}

string Tablero::filaComoTexto(int fila) const
{
    string texto(TAM, '.');
    for (int c = 0; c < TAM; c++) {
        if (casillas[fila][c] != nullptr) {
            texto[c] = casillas[fila][c]->getSimbolo();
        }
    }
    return texto;
}

bool Tablero::cargarDesdeTexto(const string filas[TAM])
{
    for (int f = 0; f < TAM; f++) {
        if (filas[f].length() != (size_t)TAM) return false;
        for (int c = 0; c < TAM; c++) {
            char s = filas[f][c];
            if (s == '.') continue;
            Pieza* prueba = crearPieza(s);
            if (prueba == nullptr) return false;
            delete prueba;
        }
    }

    limpiar();
    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            char s = filas[f][c];
            if (s == '.') {
                casillas[f][c] = nullptr;
            } else {
                casillas[f][c] = crearPieza(s);
            }
        }
    }
    return true;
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
                if ((f + c) % 2 == 1) {
                    cout << " : ";
                } else {
                    cout << "   ";
                }
            }
            cout << '|';
        }
        cout << ' ' << (8 - f) << "\n";
        cout << "     +---+---+---+---+---+---+---+---+\n";
    }
    cout << "       a   b   c   d   e   f   g   h\n";
    cout << "   MAYUSCULAS = Blancas   minusculas = negras\n";
    cout << "   R=Rey D=Dama T=Torre A=Alfil C=Caballo P=Peon\n";
}
