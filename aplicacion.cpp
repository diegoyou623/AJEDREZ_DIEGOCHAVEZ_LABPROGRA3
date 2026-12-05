#include "aplicacion.h"
#include "consola.h"
#include "pieza.h"
#include <iostream>

using namespace std;

Aplicacion::Aplicacion()
{
    ranking = new Ranking("ranking.txt");
    gestor = new GestorPartidas("partidas_guardadas.txt");
    juego = new Juego(ranking, gestor);
}

Aplicacion::~Aplicacion()
{
    delete juego;
    delete gestor;
    delete ranking;
}

int Aplicacion::menuPrincipal()
{
    Consola::limpiarPantalla();
    cout << "\n";
    cout << "   +================================================+\n";
    cout << "   |          AJEDREZ  -  DIEGO CHAVEZ              |\n";
    cout << "   |        Laboratorio de Programacion 3           |\n";
    cout << "   +================================================+\n";
    cout << "   |   1. Nueva partida (elegir nivel)              |\n";
    cout << "   |   2. Continuar ultima partida                  |\n";
    cout << "   |   3. Gestion de partidas guardadas             |\n";
    cout << "   |   4. Ranking de jugadores                      |\n";
    cout << "   |   5. Reglas y controles                        |\n";
    cout << "   |   0. Salir                                     |\n";
    cout << "   +================================================+\n";

    string resumen;
    if (juego->resumenAutoguardado(resumen)) {
        cout << "\n   Partida sin terminar: " << resumen << "\n";
    }
    return Consola::leerEntero("\n   Seleccione una opcion: ", 0, 5);
}

void Aplicacion::ofrecerContinuar()
{
    string resumen;
    if (!juego->resumenAutoguardado(resumen)) return;

    Consola::limpiarPantalla();
    Consola::titulo("PARTIDA SIN TERMINAR ENCONTRADA");
    cout << "  " << resumen << "\n";
    if (Consola::leerSiNo("\n  Desea continuar donde se quedo?")) {
        continuarPartida();
    }
}

void Aplicacion::continuarPartida()
{
    if (!juego->hayAutoguardado()) {
        cout << "\n  No hay ninguna partida sin terminar.\n";
        Consola::pausar();
        return;
    }
    string error;
    if (juego->cargarAutoguardado(error)) {
        juego->jugar();
    } else {
        cout << "\n  [!] El autoguardado esta danado: " << error << "\n";
        if (Consola::leerSiNo("  Desea borrarlo?")) {
            juego->borrarAutoguardado();
        }
        Consola::pausar();
    }
}

void Aplicacion::nuevaPartida()
{
    Consola::limpiarPantalla();
    Consola::titulo("NUEVA PARTIDA - SELECCION DE NIVEL");
    for (int n = 1; n <= 4; n++) {
        cout << "  " << Juego::descripcionNivel(n) << "\n";
    }
    cout << "  0. Volver\n";

    int nivel = Consola::leerEntero("\n  Nivel (1-4): ", 0, 4);
    if (nivel == 0) return;

    if (juego->hayAutoguardado() &&
        !Consola::leerSiNo("  Hay una partida sin terminar y se va a reemplazar. Continuar?")) {
        return;
    }

    string blancas = Consola::leerTexto("  Nombre del jugador con BLANCAS: ", 20);
    string negras = Consola::leerTexto("  Nombre del jugador con NEGRAS:  ", 20);
    while (Consola::aMinusculas(negras) == Consola::aMinusculas(blancas)) {
        cout << "  [!] Los jugadores deben tener nombres diferentes.\n";
        negras = Consola::leerTexto("  Nombre del jugador con NEGRAS:  ", 20);
    }

    juego->nuevaPartida(nivel, blancas, negras);
    juego->jugar();
}

void Aplicacion::gestionarPartidas()
{
    int opcion;
    do {
        Consola::limpiarPantalla();
        Consola::titulo("GESTION DE PARTIDAS GUARDADAS");
        gestor->ordenarPorFechaInsercion();
        gestor->listar();
        cout << "\n  1. Cargar y continuar una partida\n";
        cout << "  2. Eliminar una partida\n";
        cout << "  3. Buscar partidas por jugador\n";
        cout << "  0. Volver\n";
        opcion = Consola::leerEntero("\n  Opcion: ", 0, 3);

        if (opcion == 1 || opcion == 2) {
            if (gestor->getCantidad() == 0) {
                cout << "  No hay partidas guardadas.\n";
                Consola::pausar();
                continue;
            }
            int numero = Consola::leerEntero("  Numero de partida (0 = cancelar): ",
                                             0, gestor->getCantidad());
            if (numero == 0) continue;
            const RegistroPartida* r = gestor->obtener(numero - 1);

            if (opcion == 1) {
                string error;
                if (juego->cargar(r->archivo, error)) {
                    juego->jugar();
                } else {
                    cout << "  [!] " << error << "\n";
                    Consola::pausar();
                }
            } else if (Consola::leerSiNo("  Seguro que desea eliminar \"" + r->archivo + "\"?")) {
                gestor->eliminar(numero - 1);
                cout << "  Partida eliminada.\n";
                Consola::pausar();
            }
        } else if (opcion == 3) {
            string nombre = Consola::leerTexto("  Nombre (o parte del nombre): ", 20);
            int n = gestor->listarPorJugador(nombre);
            cout << "  Encontradas: " << n << "\n";
            Consola::pausar();
        }
    } while (opcion != 0);
}

void Aplicacion::verRanking()
{
    int opcion;
    do {
        Consola::limpiarPantalla();
        Consola::titulo("RANKING DE JUGADORES (partidas de Nivel 4)");
        cout << "  1. Ordenar por puntos (3 por victoria, 1 por empate)\n";
        cout << "  2. Ordenar por victorias\n";
        cout << "  3. Ordenar por efectividad\n";
        cout << "  4. Ordenar por nombre (A-Z)\n";
        cout << "  5. Buscar un jugador\n";
        cout << "  6. Estadisticas generales\n";
        cout << "  0. Volver\n";
        opcion = Consola::leerEntero("\n  Opcion: ", 0, 6);

        if (opcion >= 1 && opcion <= 4) {
            ranking->mostrar(opcion);
            Consola::pausar();
        } else if (opcion == 5) {
            ranking->mostrarJugador(Consola::leerTexto("  Nombre del jugador: ", 20));
            Consola::pausar();
        } else if (opcion == 6) {
            ranking->mostrarEstadisticas();
            Consola::pausar();
        }
    } while (opcion != 0);
}

void Aplicacion::mostrarReglas()
{
    Consola::limpiarPantalla();
    Consola::titulo("REGLAS Y CONTROLES");
    cout << "  * Las BLANCAS (MAYUSCULAS) juegan abajo y mueven primero.\n";
    cout << "  * Las negras (minusculas) juegan arriba.\n";
    cout << "  * Para mover escriba origen y destino:  e2 e4\n";
    cout << "    columnas a-h (izquierda a derecha), filas 1-8 (abajo hacia arriba).\n\n";
    cout << "  Piezas: R=Rey  D=Dama  T=Torre  A=Alfil  C=Caballo  P=Peon\n\n";
    cout << "  Niveles:\n";
    for (int n = 1; n <= 4; n++) {
        cout << "   " << Juego::descripcionNivel(n) << "\n";
    }
    cout << "\n  Fin de partida: captura del Rey (niveles 1-3), jaque mate o\n";
    cout << "  ahogado (nivel 4), rendicion o tablas acordadas.\n";
    cout << "  Un peon que llega a la ultima fila se convierte en Dama.\n";
    cout << "\n  La partida se autoguarda despues de cada jugada: si cierra el\n";
    cout << "  programa, puede seguirla con 'Continuar ultima partida'.\n";
    cout << "\n  Dentro de la partida escriba 'ayuda' para ver los comandos.\n";
    Consola::pausar();
}

void Aplicacion::despedida()
{
    cout << "\n  Gracias por jugar. Datos guardados en ranking.txt\n";
    cout << "  Piezas aun en memoria antes de cerrar: " << Pieza::getPiezasEnMemoria()
         << " (se liberan al destruir el juego)\n\n";
}
