#include "Juego.h"
#include "Consola.h"
#include <iostream>

using namespace std;

Juego::Juego()
    : tablero(new Tablero()), nombreBlancas("Blancas"), nombreNegras("Negras"),
    turno('B'), jugadas(0)
{
}

Juego::~Juego()
{
    delete tablero;
}

string Juego::nombreDe(char color) const
{
    return (color == 'B') ? nombreBlancas : nombreNegras;
}

void Juego::nuevaPartida(const string& blancas, const string& negras)
{
    nombreBlancas = blancas;
    nombreNegras = negras;
    turno = 'B';
    jugadas = 0;
    tablero->colocarPosicionInicial();
}

bool Juego::validarMovimiento(const Coordenada& origen, const Coordenada& destino,
                              string& error) const
{
    Pieza* pieza = tablero->obtener(origen);

    if (pieza == nullptr) {
        error = "No hay ninguna pieza en " + coordenadaATexto(origen) + ".";
        return false;
    }
    if (pieza->getColor() != turno) {
        error = "Esa pieza es del rival. Es turno de " + nombreDe(turno) + ".";
        return false;
    }
    if (tablero->obtener(destino) != nullptr) {
        error = "En el Nivel 1 no hay capturas: el destino debe estar vacio.";
        return false;
    }
    if (!pieza->puedeMover(origen, destino)) {
        error = pieza->getNombre() + ": movimiento no permitido para esta pieza.";
        return false;
    }
    return true;
}

bool Juego::procesarJugada(const string& entrada)
{
    string limpia;
    for (size_t i = 0; i < entrada.length(); i++) {
        if (entrada[i] != ' ' && entrada[i] != '-') limpia += entrada[i];
    }

    Coordenada origen, destino;
    if (limpia.length() != 4 ||
        !textoACoordenada(limpia.substr(0, 2), origen) ||
        !textoACoordenada(limpia.substr(2, 2), destino)) {
        mensaje = "Entrada no reconocida. Ejemplo: e2 e4";
        return false;
    }

    string error;
    if (!validarMovimiento(origen, destino, error)) {
        mensaje = "Movimiento invalido: " + error;
        return false;
    }

    tablero->mover(origen, destino);
    jugadas++;
    turno = (turno == 'B') ? 'N' : 'B';
    return true;
}

void Juego::jugar()
{
    mensaje = "Escriba su jugada (ej. e2 e4) o 'salir' para volver al menu.";

    while (true) {
        Consola::limpiarPantalla();
        cout << "\n  ========== AJEDREZ - NIVEL 1 ==========\n";
        cout << "  Blancas: " << nombreBlancas << "   |   Negras: " << nombreNegras
             << "   |   Jugadas: " << jugadas << "\n";
        tablero->mostrar();

        if (!mensaje.empty()) {
            cout << "\n  >> " << mensaje << "\n";
            mensaje = "";
        }

        cout << "\n  Turno de " << nombreDe(turno)
             << (turno == 'B' ? " (Blancas)" : " (Negras)") << " > ";
        string entrada;
        if (!getline(cin, entrada)) {
            cin.clear();
            return;
        }
        entrada = Consola::aMinusculas(Consola::recortar(entrada));

        if (entrada == "salir") return;
        if (!entrada.empty()) procesarJugada(entrada);
    }
}