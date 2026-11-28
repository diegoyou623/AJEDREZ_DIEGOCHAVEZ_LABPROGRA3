#include <iostream>
#include "Juego.h"
#include "Consola.h"

using namespace std;

int mostrarMenu()
{
    Consola::limpiarPantalla();
    cout << "\n   ==========================================\n";
    cout << "   |        AJEDREZ  |  DIEGO CHAVEZ         |\n";
    cout << "   ==========================================\n";
    cout << "   |   1. New Match (Nivel 1)             |\n";
    cout << "   |   0. Salir                               |\n";
    cout << "   ==========================================\n";
    return Consola::leerEntero("\n   Seleccione una opcion: ", 0, 1);
}

void iniciarPartida(Juego& juego)
{
    string blancas = Consola::leerTexto("\n   Jugador con BLANCAS: ", 20);
    string negras  = Consola::leerTexto("   Jugador con NEGRAS:  ", 20);
    juego.nuevaPartida(blancas, negras);
    juego.jugar();
}

int main()
{
    Juego juego;
    int opcion;

    do {
        opcion = mostrarMenu();
        if (opcion == 1) {
            iniciarPartida(juego);
        }
    } while (opcion != 0);

    cout << "\n   Gracias por jugar.\n";
    return 0;
}