#ifndef GESTORPARTIDAS_H
#define GESTORPARTIDAS_H

#include <string>

struct RegistroPartida {
    std::string archivo;
    std::string fecha;
    int nivel;
    std::string blancas;
    std::string negras;
};

class GestorPartidas {
private:
    RegistroPartida* registros;
    int cantidad;
    int capacidad;
    std::string archivoIndice;

    void crecer();

public:
    explicit GestorPartidas(const std::string& archivoIndice);
    ~GestorPartidas();

    bool cargarIndice();
    bool guardarIndice() const;

    void registrar(const RegistroPartida& r);
    int buscar(const std::string& archivo) const;
    bool eliminar(int posicion);

    void ordenarPorFechaInsercion();
    void listar() const;
    int listarPorJugador(const std::string& nombre) const;

    int getCantidad() const;
    const RegistroPartida* obtener(int posicion) const;
};

#endif
