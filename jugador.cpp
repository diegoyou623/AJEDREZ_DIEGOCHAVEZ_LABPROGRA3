#include "jugador.h"

Jugador::Jugador(const std::string& nombre, int ganadas, int perdidas, int empates)
    : nombre(nombre), ganadas(ganadas), perdidas(perdidas), empates(empates)
{
}

Jugador::~Jugador()
{
}

std::string Jugador::getNombre() const { return nombre; }
int Jugador::getGanadas() const { return ganadas; }
int Jugador::getPerdidas() const { return perdidas; }
int Jugador::getEmpates() const { return empates; }

int Jugador::getPartidas() const
{
    return ganadas + perdidas + empates;
}

int Jugador::getPuntos() const
{
    return ganadas * 3 + empates;
}

double Jugador::getEfectividad() const
{
    int partidas = getPartidas();
    if (partidas == 0) return 0.0;
    return (getPuntos() * 100.0) / (partidas * 3.0);
}

void Jugador::registrarVictoria() { ganadas++; }
void Jugador::registrarDerrota()  { perdidas++; }
void Jugador::registrarEmpate()   { empates++; }
