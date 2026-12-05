#include "juego.h"
#include "piezas.h"
#include "consola.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>

using namespace std;


Juego::Juego(Ranking* ranking, GestorPartidas* gestor)
    : tablero(new Tablero()), historial(new Historial()),
      ranking(ranking), gestor(gestor),
      nombreBlancas("Blancas"), nombreNegras("Negras"),
      turno('B'), nivel(1), terminada(false), volverAlMenu(false),
      archivoAutoguardado("autoguardado.txt"), archivoTemporal("autoguardado.tmp")
{
}

Juego::~Juego()
{
    delete tablero;
    delete historial;
}

string Juego::textoColor(char color)
{
    if (color == 'B') {
        return "Blancas";
    }
    return "Negras";
}

char Juego::rival(char color)
{
    if (color == 'B') {
        return 'N';
    }
    return 'B';
}

string Juego::nombreDe(char color) const
{
    if (color == 'B') {
        return nombreBlancas;
    }
    return nombreNegras;
}

string Juego::descripcionNivel(int nivel)
{
    switch (nivel) {
    case 1: return "Nivel 1 - Basico: Rey, Torre, Caballo y Peon. Sin obstaculos ni capturas.";
    case 2: return "Nivel 2 - Validacion estricta: obstaculos, capturas y todas las piezas.";
    case 3: return "Nivel 3 - Gestion: historial de jugadas y guardar/cargar partidas.";
    case 4: return "Nivel 4 - Completo: jaque, jaque mate, ahogado y ranking de jugadores.";
    default: return "Nivel desconocido";
    }
}

void Juego::nuevaPartida(int nivelElegido, const string& blancas, const string& negras)
{
    nivel = nivelElegido;
    nombreBlancas = blancas;
    nombreNegras = negras;
    turno = 'B';
    terminada = false;
    volverAlMenu = false;
    historial->limpiar();
    tablero->colocarPosicionInicial(nivel);
    autoguardar();
}

bool Juego::validarMovimiento(const Coordenada& origen, const Coordenada& destino,
                              char color, string& error)
{
    Pieza* pieza = tablero->obtener(origen);
    Pieza* objetivo = tablero->obtener(destino);

    if (origen.fila == destino.fila && origen.columna == destino.columna) {
        error = "El origen y el destino son la misma casilla.";
        return false;
    }
    if (pieza == nullptr) {
        error = "No hay ninguna pieza en " + coordenadaATexto(origen) + ".";
        return false;
    }
    if (pieza->getColor() != color) {
        error = "La pieza en " + coordenadaATexto(origen) + " es del rival. Mueva sus " +
                textoColor(color) + ".";
        return false;
    }
    if (objetivo != nullptr && objetivo->getColor() == color) {
        error = "No puede capturar sus propias piezas.";
        return false;
    }
    if (nivel == 1 && objetivo != nullptr) {
        error = "En el Nivel 1 no hay capturas: la casilla destino debe estar vacia.";
        return false;
    }

    if (!pieza->puedeMover(origen, destino, *tablero, false)) {
        error = "Por reglas, " + pieza->getNombreConArticulo() + " no puede moverse de esa forma.";
        return false;
    }
    if (nivel >= 2 && !pieza->puedeMover(origen, destino, *tablero, true)) {
        error = "Hay piezas bloqueando el camino de " + pieza->getNombreConArticulo() + ".";
        return false;
    }
    if (nivel == 4 && dejaReyEnJaque(origen, destino, color)) {
        error = "Movimiento ilegal: su Rey quedaria en jaque.";
        return false;
    }
    return true;
}

bool Juego::estaEnJaque(char color) const
{
    Coordenada posRey;
    if (!tablero->buscarRey(color, posRey)) {
        return false;
    }
    for (int f = 0; f < Tablero::TAM; f++) {
        for (int c = 0; c < Tablero::TAM; c++) {
            Pieza* p = tablero->obtener(f, c);
            if (p != nullptr && p->getColor() != color) {
                if (p->puedeMover(crearCoordenada(f, c), posRey, *tablero, true)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Juego::dejaReyEnJaque(const Coordenada& origen, const Coordenada& destino, char color)
{
    Pieza* capturada = tablero->quitar(destino);
    Pieza* movida = tablero->quitar(origen);
    tablero->colocar(destino, movida);

    bool enJaque = estaEnJaque(color);

    tablero->colocar(origen, movida);
    tablero->colocar(destino, capturada);
    return enJaque;
}

bool Juego::tieneMovimientosLegales(char color)
{
    string ignorar;
    for (int fo = 0; fo < Tablero::TAM; fo++) {
        for (int co = 0; co < Tablero::TAM; co++) {
            Pieza* p = tablero->obtener(fo, co);
            if (p == nullptr || p->getColor() != color) continue;

            for (int fd = 0; fd < Tablero::TAM; fd++) {
                for (int cd = 0; cd < Tablero::TAM; cd++) {
                    if (validarMovimiento(crearCoordenada(fo, co), crearCoordenada(fd, cd),
                                          color, ignorar)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

char Juego::ejecutarMovimiento(const Coordenada& origen, const Coordenada& destino)
{
    Pieza* movida = tablero->obtener(origen);
    Pieza* objetivo = tablero->obtener(destino);

    Movimiento m;
    m.numero = historial->getCantidad() + 1;
    m.turno = turno;
    m.pieza = movida->getSimbolo();
    m.capturada = '.';
    if (objetivo != nullptr) {
        m.capturada = objetivo->getSimbolo();
    }
    m.origen = origen;
    m.destino = destino;
    m.daJaque = false;

    tablero->reemplazar(destino, tablero->quitar(origen));

    if (movida->getLetra() == 'P' && (destino.fila == 0 || destino.fila == 7)) {
        if (turno == 'B') {
            tablero->reemplazar(destino, crearPieza('D'));
        } else {
            tablero->reemplazar(destino, crearPieza('d'));
        }
        mensaje += "El Peon corono y ahora es una Dama! ";
    }

    if (nivel == 4) {
        m.daJaque = estaEnJaque(rival(turno));
    }
    historial->agregar(m);
    return m.capturada;
}

void Juego::mostrarEncabezado() const
{
    cout << "\n  ============ AJEDREZ - NIVEL " << nivel << " ============\n";
    cout << "  Blancas (MAYUS): " << nombreBlancas
         << "   |   Negras (minus): " << nombreNegras << "\n";
    cout << "  Jugadas: " << historial->getCantidad()
         << "   Piezas -> Blancas: " << tablero->contarPiezas('B')
         << "  Negras: " << tablero->contarPiezas('N') << "\n";
}

void Juego::mostrarAyuda() const
{
    cout << "\n  ------------------ AYUDA ------------------\n";
    cout << "  Para mover escriba ORIGEN y DESTINO, por ejemplo:  e2 e4\n";
    cout << "  (tambien se acepta e2e4 o e2-e4)\n\n";
    cout << "  Comandos disponibles:\n";
    cout << "    ayuda      Muestra esta ayuda\n";
    if (nivel >= 3) {
        cout << "    historial  Muestra todas las jugadas\n";
        cout << "    buscar     Busca las jugadas de un tipo de pieza\n";
        cout << "    guardar    Guarda la partida en un archivo\n";
    }
    cout << "    tablas     Propone empate al rival\n";
    cout << "    rendirse   Abandona la partida\n";
    cout << "    salir      Vuelve al menu principal\n";
    cout << "\n  La partida se autoguarda despues de cada jugada.\n";
    cout << "\n  " << descripcionNivel(nivel) << "\n";
}

void Juego::jugar()
{
    mensaje = "Escriba 'ayuda' para ver los comandos.";

    while (!terminada && !volverAlMenu) {
        Consola::limpiarPantalla();
        mostrarEncabezado();
        tablero->mostrar();

        if (nivel == 4 && estaEnJaque(turno)) {
            cout << "\n  *** JAQUE al Rey de las " << textoColor(turno) << " ***\n";
        }
        if (!mensaje.empty()) {
            cout << "\n  >> " << mensaje << "\n";
            mensaje = "";
        }

        cout << "\n  Turno de " << nombreDe(turno) << " (" << textoColor(turno) << ") > ";
        string entrada;
        if (!getline(cin, entrada)) {
            cin.clear();
            return;
        }
        entrada = Consola::aMinusculas(Consola::recortar(entrada));
        if (entrada.empty()) continue;

        if (!procesarComando(entrada)) {
            procesarJugada(entrada);
        }
    }
}

bool Juego::procesarComando(const string& entrada)
{
    if (entrada == "ayuda") {
        mostrarAyuda();
        Consola::pausar();
        return true;
    }
    if (entrada == "historial" || entrada == "buscar" || entrada == "guardar") {
        if (nivel < 3) {
            mensaje = "El comando '" + entrada + "' esta disponible desde el Nivel 3.";
            return true;
        }
        if (entrada == "historial") {
            historial->mostrar();
            Consola::pausar();
        } else if (entrada == "buscar") {
            cout << "\n  Letra de la pieza a buscar (R, D, T, A, C, P): ";
            string letra;
            getline(cin, letra);
            letra = Consola::recortar(letra);
            Pieza* prueba = nullptr;
            if (letra.length() == 1) {
                prueba = crearPieza(letra[0]);
            }
            if (prueba == nullptr) {
                mensaje = "Letra de pieza invalida.";
            } else {
                cout << "\n  Jugadas de " << prueba->getNombre() << ":\n";
                delete prueba;
                int n = historial->buscarPorPieza(letra[0]);
                cout << "  Encontradas: " << n << "\n";
                Consola::pausar();
            }
        } else {
            guardarDesdeJuego();
        }
        return true;
    }
    if (entrada == "rendirse") {
        if (Consola::leerSiNo("\n  " + nombreDe(turno) + ", seguro que desea rendirse?")) {
            finalizar(rival(turno), nombreDe(turno) + " se rindio.");
        }
        return true;
    }
    if (entrada == "tablas") {
        if (Consola::leerSiNo("\n  " + nombreDe(rival(turno)) + ", acepta el empate?")) {
            finalizar('E', "Empate de mutuo acuerdo.");
        } else {
            mensaje = "El empate fue rechazado.";
        }
        return true;
    }
    if (entrada == "salir") {
        if (nivel >= 3 && Consola::leerSiNo("\n  Desea guardar la partida antes de salir?")) {
            guardarDesdeJuego();
        }
        cout << "\n  La partida queda autoguardada. Puede continuarla desde el menu.\n";
        Consola::pausar();
        volverAlMenu = true;
        return true;
    }
    return false;
}

void Juego::procesarJugada(const string& entrada)
{
    string limpia;
    for (size_t i = 0; i < entrada.length(); i++) {
        if (entrada[i] != ' ' && entrada[i] != '-') limpia += entrada[i];
    }

    Coordenada origen, destino;
    if (limpia.length() != 4 ||
        !textoACoordenada(limpia.substr(0, 2), origen) ||
        !textoACoordenada(limpia.substr(2, 2), destino)) {
        mensaje = "Entrada no reconocida. Ejemplo de jugada: e2 e4  (o escriba 'ayuda').";
        return;
    }

    string error;
    if (!validarMovimiento(origen, destino, turno, error)) {
        mensaje = "Movimiento invalido: " + error;
        return;
    }

    char capturada = ejecutarMovimiento(origen, destino);
    if (capturada != '.') {
        Pieza* temp = crearPieza(capturada);
        mensaje += "Se capturo: " + temp->getNombre() + ". ";
        delete temp;
    }

    if (capturada == 'R' || capturada == 'r') {
        finalizar(turno, nombreDe(turno) + " capturo al Rey rival.");
        return;
    }

    turno = rival(turno);

    if (nivel == 4 && !tieneMovimientosLegales(turno)) {
        if (estaEnJaque(turno)) {
            finalizar(rival(turno), "JAQUE MATE! Gana " + nombreDe(rival(turno)) + ".");
        } else {
            finalizar('E', "Rey ahogado: no hay movimientos legales. Es empate.");
        }
        return;
    }
    autoguardar();
}

void Juego::finalizar(char resultado, const string& motivo)
{
    terminada = true;
    borrarAutoguardado();
    Consola::limpiarPantalla();
    mostrarEncabezado();
    tablero->mostrar();

    Consola::titulo("FIN DE LA PARTIDA");
    cout << "  " << motivo << "\n";
    if (resultado == 'E') {
        cout << "  Resultado: EMPATE\n";
    } else {
        cout << "  Ganador: " << nombreDe(resultado) << " (" << textoColor(resultado) << ")\n";
    }

    if (nivel == 4) {
        ranking->registrarPartida(nombreBlancas, nombreNegras, resultado);
        cout << "  El resultado se registro en el ranking.\n";
    } else {
        cout << "  (El ranking solo registra partidas de Nivel 4.)\n";
    }
    if (nivel >= 3) {
        historial->mostrar();
    }
    Consola::pausar();
}

void Juego::guardarDesdeJuego()
{
    cout << "\n  Nombre para la partida (letras, numeros, _ o -): ";
    string nombre;
    getline(cin, nombre);
    nombre = Consola::recortar(nombre);
    if (!Consola::esNombreArchivoValido(nombre)) {
        mensaje = "Nombre invalido. No se guardo la partida.";
        return;
    }

    string archivo = "partida_" + nombre + ".txt";
    if (gestor->buscar(archivo) >= 0 &&
        !Consola::leerSiNo("  Ya existe una partida con ese nombre. Sobrescribir?")) {
        mensaje = "Guardado cancelado.";
        return;
    }

    if (guardar(archivo)) {
        RegistroPartida r;
        r.archivo = archivo;
        r.fecha = Consola::fechaHoraActual();
        r.nivel = nivel;
        r.blancas = nombreBlancas;
        r.negras = nombreNegras;
        gestor->registrar(r);
        mensaje = "Partida guardada en \"" + archivo + "\".";
    } else {
        mensaje = "ERROR: no se pudo escribir el archivo.";
    }
}

bool Juego::guardar(const string& archivo) const
{
    ofstream salida(archivo.c_str());
    if (!salida.is_open()) return false;

    salida << "AJEDREZ_PARTIDA\n";
    salida << "fecha=" << Consola::fechaHoraActual() << "\n";
    salida << "nivel=" << nivel << "\n";
    salida << "turno=" << turno << "\n";
    salida << "blancas=" << nombreBlancas << "\n";
    salida << "negras=" << nombreNegras << "\n";
    salida << "tablero\n";
    for (int f = 0; f < Tablero::TAM; f++) {
        salida << tablero->filaComoTexto(f) << "\n";
    }
    salida << "historial=" << historial->getCantidad() << "\n";
    historial->guardar(salida);
    return true;
}

bool Juego::leerClave(istream& entrada, const string& clave, string& valor) const
{
    string linea;
    if (!getline(entrada, linea)) return false;
    if (!linea.empty() && linea[linea.length() - 1] == '\r') {
        linea.erase(linea.length() - 1);
    }
    string prefijo = clave + "=";
    if (linea.compare(0, prefijo.length(), prefijo) != 0) return false;
    valor = linea.substr(prefijo.length());
    return true;
}

bool Juego::cargar(const string& archivo, string& error)
{
    ifstream entrada(archivo.c_str());
    if (!entrada.is_open()) {
        error = "No se pudo abrir el archivo " + archivo + ".";
        return false;
    }

    string linea, fecha, textoNivel, textoTurno, blancas, negras, textoCantidad;
    getline(entrada, linea);
    if (linea.compare(0, 15, "AJEDREZ_PARTIDA") != 0) {
        error = "El archivo no es una partida de este programa.";
        return false;
    }
    if (!leerClave(entrada, "fecha", fecha) || !leerClave(entrada, "nivel", textoNivel) ||
        !leerClave(entrada, "turno", textoTurno) || !leerClave(entrada, "blancas", blancas) ||
        !leerClave(entrada, "negras", negras)) {
        error = "Encabezado de la partida danado.";
        return false;
    }

    int nivelLeido = atoi(textoNivel.c_str());
    if (nivelLeido < 1 || nivelLeido > 4 || (textoTurno != "B" && textoTurno != "N") ||
        blancas.empty() || negras.empty()) {
        error = "Datos de nivel, turno o jugadores invalidos.";
        return false;
    }

    getline(entrada, linea);
    string filas[Tablero::TAM];
    int reyesBlancos = 0, reyesNegros = 0;
    for (int f = 0; f < Tablero::TAM; f++) {
        if (!getline(entrada, filas[f])) {
            error = "Faltan filas del tablero.";
            return false;
        }
        if (!filas[f].empty() && filas[f][filas[f].length() - 1] == '\r') {
            filas[f].erase(filas[f].length() - 1);
        }
        for (size_t c = 0; c < filas[f].length(); c++) {
            if (filas[f][c] == 'R') reyesBlancos++;
            if (filas[f][c] == 'r') reyesNegros++;
        }
    }
    if (reyesBlancos != 1 || reyesNegros != 1) {
        error = "El tablero debe tener exactamente un Rey de cada color.";
        return false;
    }
    if (!tablero->cargarDesdeTexto(filas)) {
        error = "El tablero contiene simbolos invalidos.";
        return false;
    }

    nivel = nivelLeido;
    turno = textoTurno[0];
    nombreBlancas = blancas;
    nombreNegras = negras;
    terminada = false;
    volverAlMenu = false;
    historial->limpiar();

    int cantidad = 0;
    if (leerClave(entrada, "historial", textoCantidad)) {
        cantidad = atoi(textoCantidad.c_str());
    }
    for (int i = 0; i < cantidad && getline(entrada, linea); i++) {
        historial->cargarLinea(linea);
    }
    entrada.close();
    if (archivo != archivoAutoguardado) {
        autoguardar();
    }
    return true;
}

void Juego::autoguardar() const
{
    if (!guardar(archivoTemporal)) return;
    remove(archivoAutoguardado.c_str());
    rename(archivoTemporal.c_str(), archivoAutoguardado.c_str());
}

bool Juego::hayAutoguardado() const
{
    ifstream prueba(archivoAutoguardado.c_str());
    return prueba.is_open();
}

bool Juego::resumenAutoguardado(string& resumen) const
{
    ifstream entrada(archivoAutoguardado.c_str());
    if (!entrada.is_open()) return false;

    string linea, fecha, textoNivel, textoTurno, blancas, negras;
    getline(entrada, linea);
    if (linea.compare(0, 15, "AJEDREZ_PARTIDA") != 0) return false;
    if (!leerClave(entrada, "fecha", fecha) || !leerClave(entrada, "nivel", textoNivel) ||
        !leerClave(entrada, "turno", textoTurno) || !leerClave(entrada, "blancas", blancas) ||
        !leerClave(entrada, "negras", negras)) {
        return false;
    }
    string jugadorEnTurno = negras;
    if (textoTurno == "B") {
        jugadorEnTurno = blancas;
    }
    resumen = blancas + " vs " + negras + "  |  Nivel " + textoNivel + "  |  Turno de " +
              jugadorEnTurno + "  |  " + fecha;
    return true;
}

void Juego::borrarAutoguardado() const
{
    remove(archivoAutoguardado.c_str());
}

bool Juego::cargarAutoguardado(string& error)
{
    return cargar(archivoAutoguardado, error);
}
