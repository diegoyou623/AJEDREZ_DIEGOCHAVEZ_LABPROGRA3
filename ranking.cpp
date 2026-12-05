#include "ranking.h"
#include "consola.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

Ranking::Ranking(const string& archivo)
    : jugadores(nullptr), cantidad(0), capacidad(4), archivo(archivo)
{
    jugadores = new Jugador*[capacidad];
    cargar();
}

Ranking::~Ranking()
{
    for (int i = 0; i < cantidad; i++) {
        delete jugadores[i];
    }
    delete[] jugadores;
}

void Ranking::crecer()
{
    int nuevaCapacidad = capacidad * 2;
    Jugador** nuevo = new Jugador*[nuevaCapacidad];
    for (int i = 0; i < cantidad; i++) {
        nuevo[i] = jugadores[i];
    }
    delete[] jugadores;
    jugadores = nuevo;
    capacidad = nuevaCapacidad;
}

Jugador* Ranking::buscar(const string& nombre) const
{
    string buscado = Consola::aMinusculas(nombre);
    for (int i = 0; i < cantidad; i++) {
        if (Consola::aMinusculas(jugadores[i]->getNombre()) == buscado) {
            return jugadores[i];
        }
    }
    return nullptr;
}

Jugador* Ranking::obtenerOCrear(const string& nombre)
{
    Jugador* j = buscar(nombre);
    if (j != nullptr) return j;

    if (cantidad == capacidad) crecer();
    jugadores[cantidad] = new Jugador(nombre);
    cantidad++;
    return jugadores[cantidad - 1];
}

void Ranking::registrarPartida(const string& blancas, const string& negras, char resultado)
{
    Jugador* b = obtenerOCrear(blancas);
    Jugador* n = obtenerOCrear(negras);

    if (resultado == 'B') {
        b->registrarVictoria();
        n->registrarDerrota();
    } else if (resultado == 'N') {
        n->registrarVictoria();
        b->registrarDerrota();
    } else {
        b->registrarEmpate();
        n->registrarEmpate();
    }
    guardar();
}

bool Ranking::vaAntes(const Jugador* a, const Jugador* b, int criterio)
{
    switch (criterio) {
    case POR_VICTORIAS:
        if (a->getGanadas() != b->getGanadas()) return a->getGanadas() > b->getGanadas();
        return a->getPuntos() > b->getPuntos();
    case POR_EFECTIVIDAD:
        if (a->getEfectividad() != b->getEfectividad()) return a->getEfectividad() > b->getEfectividad();
        return a->getPartidas() > b->getPartidas();
    case POR_NOMBRE:
        return Consola::aMinusculas(a->getNombre()) < Consola::aMinusculas(b->getNombre());
    case POR_PUNTOS:
    default:
        if (a->getPuntos() != b->getPuntos()) return a->getPuntos() > b->getPuntos();
        return a->getGanadas() > b->getGanadas();
    }
}

void Ranking::ordenarBurbuja(int criterio)
{
    for (int pasada = 0; pasada < cantidad - 1; pasada++) {
        bool huboCambio = false;
        for (int i = 0; i < cantidad - 1 - pasada; i++) {
            if (vaAntes(jugadores[i + 1], jugadores[i], criterio)) {
                Jugador* temporal = jugadores[i];
                jugadores[i] = jugadores[i + 1];
                jugadores[i + 1] = temporal;
                huboCambio = true;
            }
        }
        if (!huboCambio) break;
    }
}

void Ranking::mostrar(int criterio)
{
    ordenarBurbuja(criterio);

    cout << "\n  " << left << setw(4) << "#" << setw(22) << "Jugador"
         << right << setw(5) << "PJ" << setw(5) << "G" << setw(5) << "P"
         << setw(5) << "E" << setw(7) << "Pts" << setw(10) << "Efect." << "\n";
    cout << "  " << string(63, '-') << "\n";

    if (cantidad == 0) {
        cout << "  (No hay jugadores registrados. Juegue una partida de Nivel 4.)\n";
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        const Jugador* j = jugadores[i];
        cout << "  " << left << setw(4) << (i + 1) << setw(22) << j->getNombre().substr(0, 21)
             << right << setw(5) << j->getPartidas() << setw(5) << j->getGanadas()
             << setw(5) << j->getPerdidas() << setw(5) << j->getEmpates()
             << setw(7) << j->getPuntos()
             << setw(9) << fixed << setprecision(1) << j->getEfectividad() << "%\n";
    }
}

void Ranking::mostrarJugador(const string& nombre) const
{
    const Jugador* j = buscar(nombre);
    if (j == nullptr) {
        cout << "  [!] No se encontro al jugador \"" << nombre << "\".\n";
        return;
    }
    cout << "\n  Jugador:      " << j->getNombre() << "\n";
    cout << "  Partidas:     " << j->getPartidas() << "\n";
    cout << "  Victorias:    " << j->getGanadas() << "\n";
    cout << "  Derrotas:     " << j->getPerdidas() << "\n";
    cout << "  Empates:      " << j->getEmpates() << "\n";
    cout << "  Puntos:       " << j->getPuntos() << "\n";
    cout << "  Efectividad:  " << fixed << setprecision(1) << j->getEfectividad() << "%\n";
}

void Ranking::mostrarEstadisticas() const
{
    if (cantidad == 0) {
        cout << "  (Sin datos todavia.)\n";
        return;
    }
    int totalVictorias = 0, totalEmpates = 0;
    const Jugador* masActivo = jugadores[0];
    const Jugador* mejor = jugadores[0];

    for (int i = 0; i < cantidad; i++) {
        totalVictorias += jugadores[i]->getGanadas();
        totalEmpates += jugadores[i]->getEmpates();
        if (jugadores[i]->getPartidas() > masActivo->getPartidas()) masActivo = jugadores[i];
        if (vaAntes(jugadores[i], mejor, POR_PUNTOS)) mejor = jugadores[i];
    }
    int partidas = totalVictorias + totalEmpates / 2;

    cout << "\n  Jugadores registrados:   " << cantidad << "\n";
    cout << "  Partidas registradas:    " << partidas << "\n";
    cout << "  Partidas con ganador:    " << totalVictorias << "\n";
    cout << "  Partidas empatadas:      " << totalEmpates / 2 << "\n";
    cout << "  Lider del ranking:       " << mejor->getNombre()
         << " (" << mejor->getPuntos() << " pts)\n";
    cout << "  Jugador mas activo:      " << masActivo->getNombre()
         << " (" << masActivo->getPartidas() << " partidas)\n";
}

bool Ranking::guardar() const
{
    ofstream salida(archivo.c_str());
    if (!salida.is_open()) return false;

    for (int i = 0; i < cantidad; i++) {
        salida << jugadores[i]->getNombre() << '|' << jugadores[i]->getGanadas() << '|'
               << jugadores[i]->getPerdidas() << '|' << jugadores[i]->getEmpates() << '\n';
    }
    return true;
}

bool Ranking::cargar()
{
    ifstream entrada(archivo.c_str());
    if (!entrada.is_open()) return false;

    string linea;
    while (getline(entrada, linea)) {
        if (linea.empty()) continue;
        istringstream partes(linea);
        string nombre, g, p, e;
        if (!getline(partes, nombre, '|') || !getline(partes, g, '|') ||
            !getline(partes, p, '|') || !getline(partes, e)) {
            continue;
        }
        int ganadas = atoi(g.c_str());
        int perdidas = atoi(p.c_str());
        int empates = atoi(e.c_str());
        if (nombre.empty() || ganadas < 0 || perdidas < 0 || empates < 0) continue;
        if (buscar(nombre) != nullptr) continue;

        if (cantidad == capacidad) crecer();
        jugadores[cantidad++] = new Jugador(nombre, ganadas, perdidas, empates);
    }
    return true;
}

int Ranking::getCantidad() const
{
    return cantidad;
}
