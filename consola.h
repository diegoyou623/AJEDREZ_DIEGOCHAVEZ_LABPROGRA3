#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>

class Consola {
public:
    static void limpiarPantalla();
    static void pausar();
    static void titulo(const std::string& texto);

    static int leerEntero(const std::string& mensaje, int minimo, int maximo);
    static std::string leerTexto(const std::string& mensaje, int largoMaximo);
    static bool leerSiNo(const std::string& mensaje);

    static std::string aMinusculas(const std::string& texto);
    static std::string recortar(const std::string& texto);
    static bool esNombreArchivoValido(const std::string& texto);
    static std::string fechaHoraActual();
};

#endif
