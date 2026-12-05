#ifndef APLICACION_H
#define APLICACION_H

#include "ranking.h"
#include "gestorpartidas.h"
#include "juego.h"

class Aplicacion {
private:
    Ranking* ranking;
    GestorPartidas* gestor;
    Juego* juego;


public:
    static const int OPCION_SALIR = 0;

    Aplicacion();
    ~Aplicacion();

    int menuPrincipal();
    void ofrecerContinuar();
    void continuarPartida();
    void nuevaPartida();
    void gestionarPartidas();
    void verRanking();
    void mostrarReglas();
    void despedida();
};

#endif
