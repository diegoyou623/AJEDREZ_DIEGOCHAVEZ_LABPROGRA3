#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>

class Jugador {
private:
    std::string nombre;
    int ganadas;
    int perdidas;
    int empates;

public:
    Jugador(const std::string& nombre, int ganadas = 0, int perdidas = 0, int empates = 0);
    ~Jugador();

    std::string getNombre() const;
    int getGanadas() const;
    int getPerdidas() const;
    int getEmpates() const;
    int getPartidas() const;
    int getPuntos() const;
    double getEfectividad() const;

    void registrarVictoria();
    void registrarDerrota();
    void registrarEmpate();
};

#endif
