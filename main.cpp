#include "aplicacion.h"

int main()
{
    Aplicacion app;
    int opcion;

    app.ofrecerContinuar();

    do {
        opcion = app.menuPrincipal();
        switch (opcion) {
        case 1: app.nuevaPartida();      break;
        case 2: app.continuarPartida();  break;
        case 3: app.gestionarPartidas(); break;
        case 4: app.verRanking();        break;
        case 5: app.mostrarReglas();     break;
        case 0: app.despedida();         break;
        }
    } while (opcion != Aplicacion::OPCION_SALIR);

    return 0;
}
