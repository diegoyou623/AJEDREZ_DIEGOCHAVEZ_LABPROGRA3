#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>

class Consola {
public:
    static void limpiarPantalla();
    static void pausar();
    static int leerEntero(const std::string& mensaje, int minimo, int maximo);
    static std::string leerTexto(const std::string& mensaje, int largoMaximo);
    static std::string aMinusculas(const std::string& texto);
    static std::string recortar(const std::string& texto);
};

#endif