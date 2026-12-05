#ifndef RANKING_H
#define RANKING_H

#include <string>
#include "jugador.h"

class Ranking {
private:
    Jugador** jugadores;
    int cantidad;
    int capacidad;
    std::string archivo;

    void crecer();
    static bool vaAntes(const Jugador* a, const Jugador* b, int criterio);


public:
    static const int POR_PUNTOS = 1;
    static const int POR_VICTORIAS = 2;
    static const int POR_EFECTIVIDAD = 3;
    static const int POR_NOMBRE = 4;

    explicit Ranking(const std::string& archivo);
    ~Ranking();

    Jugador* buscar(const std::string& nombre) const;
    Jugador* obtenerOCrear(const std::string& nombre);
    void registrarPartida(const std::string& blancas, const std::string& negras,
                          char resultado);

    void ordenarBurbuja(int criterio);
    void mostrar(int criterio);
    void mostrarJugador(const std::string& nombre) const;
    void mostrarEstadisticas() const;

    bool guardar() const;
    bool cargar();
    int getCantidad() const;
};

#endif
