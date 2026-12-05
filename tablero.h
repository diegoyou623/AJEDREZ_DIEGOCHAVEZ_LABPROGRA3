#ifndef TABLERO_H
#define TABLERO_H

#include <string>
#include "coordenada.h"
#include "pieza.h"

class Tablero {
private:
    Pieza*** casillas;


public:
    static const int TAM = 8;

    Tablero();
    ~Tablero();

    void limpiar();
    void colocarPosicionInicial(int nivel);

    Pieza* obtener(int fila, int columna) const;
    Pieza* obtener(const Coordenada& c) const;
    void colocar(const Coordenada& c, Pieza* pieza);
    Pieza* quitar(const Coordenada& c);
    void reemplazar(const Coordenada& c, Pieza* nueva);

    bool buscarRey(char color, Coordenada& posicion) const;
    int contarPiezas(char color) const;

    std::string filaComoTexto(int fila) const;
    bool cargarDesdeTexto(const std::string filas[TAM]);

    void mostrar() const;
};

#endif
