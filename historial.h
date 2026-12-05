#ifndef HISTORIAL_H
#define HISTORIAL_H

#include <iostream>
#include <string>
#include "coordenada.h"

struct Movimiento {
    int numero;
    char turno;
    char pieza;
    char capturada;
    Coordenada origen;
    Coordenada destino;
    bool daJaque;
};

struct NodoMovimiento {
    Movimiento dato;
    NodoMovimiento* siguiente;
};

class Historial {
private:
    NodoMovimiento* cabeza;
    NodoMovimiento* cola;
    int cantidad;


public:
    Historial();
    ~Historial();

    void agregar(const Movimiento& m);
    void limpiar();
    int getCantidad() const;

    void mostrar() const;
    int buscarPorPieza(char letra) const;

    void guardar(std::ostream& salida) const;
    bool cargarLinea(const std::string& linea);

    static std::string describir(const Movimiento& m);
};

#endif
