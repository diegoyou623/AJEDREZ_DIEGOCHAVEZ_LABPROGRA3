#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <iostream>
#include "tablero.h"
#include "historial.h"
#include "ranking.h"
#include "gestorpartidas.h"

class Juego {
private:
    Tablero* tablero;
    Historial* historial;
    Ranking* ranking;
    GestorPartidas* gestor;

    std::string nombreBlancas;
    std::string nombreNegras;
    char turno;
    int nivel;
    bool terminada;
    bool volverAlMenu;
    std::string mensaje;
    std::string archivoAutoguardado;
    std::string archivoTemporal;

    bool validarMovimiento(const Coordenada& origen, const Coordenada& destino,
                           char color, std::string& error);
    bool dejaReyEnJaque(const Coordenada& origen, const Coordenada& destino, char color);
    bool estaEnJaque(char color) const;
    bool tieneMovimientosLegales(char color);
    char ejecutarMovimiento(const Coordenada& origen, const Coordenada& destino);

    bool procesarComando(const std::string& entrada);
    void procesarJugada(const std::string& entrada);
    void guardarDesdeJuego();
    void autoguardar() const;
    bool leerClave(std::istream& entrada, const std::string& clave, std::string& valor) const;
    void finalizar(char resultado, const std::string& motivo);
    void mostrarEncabezado() const;
    void mostrarAyuda() const;

    std::string nombreDe(char color) const;
    static std::string textoColor(char color);
    static char rival(char color);

public:
    Juego(Ranking* ranking, GestorPartidas* gestor);
    ~Juego();

    void nuevaPartida(int nivel, const std::string& blancas, const std::string& negras);
    bool guardar(const std::string& archivo) const;
    bool cargar(const std::string& archivo, std::string& error);
    void jugar();

    static std::string descripcionNivel(int nivel);

    bool hayAutoguardado() const;
    bool resumenAutoguardado(std::string& resumen) const;
    void borrarAutoguardado() const;
    bool cargarAutoguardado(std::string& error);
};

#endif
