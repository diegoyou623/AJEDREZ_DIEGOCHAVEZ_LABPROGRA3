#include "gestorpartidas.h"
#include "consola.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>

using namespace std;

GestorPartidas::GestorPartidas(const string& archivoIndice)
    : registros(nullptr), cantidad(0), capacidad(4), archivoIndice(archivoIndice)
{
    registros = new RegistroPartida[capacidad];
    cargarIndice();
}

GestorPartidas::~GestorPartidas()
{
    delete[] registros;
}

void GestorPartidas::crecer()
{
    int nuevaCapacidad = capacidad * 2;
    RegistroPartida* nuevo = new RegistroPartida[nuevaCapacidad];
    for (int i = 0; i < cantidad; i++) {
        nuevo[i] = registros[i];
    }
    delete[] registros;
    registros = nuevo;
    capacidad = nuevaCapacidad;
}

bool GestorPartidas::cargarIndice()
{
    ifstream entrada(archivoIndice.c_str());
    if (!entrada.is_open()) return false;

    string linea;
    while (getline(entrada, linea)) {
        if (linea.empty()) continue;
        istringstream partes(linea);
        RegistroPartida r;
        string nivel;
        if (!getline(partes, r.archivo, '|') || !getline(partes, r.fecha, '|') ||
            !getline(partes, nivel, '|') || !getline(partes, r.blancas, '|') ||
            !getline(partes, r.negras)) {
            continue;
        }
        r.nivel = atoi(nivel.c_str());
        if (r.nivel < 1 || r.nivel > 4) continue;

        ifstream prueba(r.archivo.c_str());
        if (!prueba.is_open()) continue;

        if (cantidad == capacidad) crecer();
        registros[cantidad++] = r;
    }
    return true;
}

bool GestorPartidas::guardarIndice() const
{
    ofstream salida(archivoIndice.c_str());
    if (!salida.is_open()) return false;
    for (int i = 0; i < cantidad; i++) {
        salida << registros[i].archivo << '|' << registros[i].fecha << '|'
               << registros[i].nivel << '|' << registros[i].blancas << '|'
               << registros[i].negras << '\n';
    }
    return true;
}

void GestorPartidas::registrar(const RegistroPartida& r)
{
    int pos = buscar(r.archivo);
    if (pos >= 0) {
        registros[pos] = r;
    } else {
        if (cantidad == capacidad) crecer();
        registros[cantidad++] = r;
    }
    guardarIndice();
}

int GestorPartidas::buscar(const string& archivo) const
{
    string buscado = Consola::aMinusculas(archivo);
    for (int i = 0; i < cantidad; i++) {
        if (Consola::aMinusculas(registros[i].archivo) == buscado) return i;
    }
    return -1;
}

bool GestorPartidas::eliminar(int posicion)
{
    if (posicion < 0 || posicion >= cantidad) return false;

    remove(registros[posicion].archivo.c_str());

    for (int i = posicion; i < cantidad - 1; i++) {
        registros[i] = registros[i + 1];
    }
    cantidad--;
    guardarIndice();
    return true;
}

void GestorPartidas::ordenarPorFechaInsercion()
{
    for (int i = 1; i < cantidad; i++) {
        RegistroPartida actual = registros[i];
        int j = i - 1;
        while (j >= 0 && registros[j].fecha < actual.fecha) {
            registros[j + 1] = registros[j];
            j--;
        }
        registros[j + 1] = actual;
    }
}

void GestorPartidas::listar() const
{
    if (cantidad == 0) {
        cout << "  (No hay partidas guardadas.)\n";
        return;
    }
    cout << "\n  " << left << setw(4) << "#" << setw(24) << "Archivo" << setw(21) << "Fecha"
         << setw(7) << "Nivel" << "Jugadores\n";
    cout << "  " << string(78, '-') << "\n";
    for (int i = 0; i < cantidad; i++) {
        cout << "  " << left << setw(4) << (i + 1) << setw(24) << registros[i].archivo
             << setw(21) << registros[i].fecha << setw(7) << registros[i].nivel
             << registros[i].blancas << " vs " << registros[i].negras << "\n";
    }
}

int GestorPartidas::listarPorJugador(const string& nombre) const
{
    string buscado = Consola::aMinusculas(nombre);
    int encontrados = 0;
    for (int i = 0; i < cantidad; i++) {
        if (Consola::aMinusculas(registros[i].blancas).find(buscado) != string::npos ||
            Consola::aMinusculas(registros[i].negras).find(buscado) != string::npos) {
            cout << "  " << (i + 1) << ". " << registros[i].archivo << "  (" << registros[i].fecha
                 << ")  " << registros[i].blancas << " vs " << registros[i].negras << "\n";
            encontrados++;
        }
    }
    return encontrados;
}

int GestorPartidas::getCantidad() const
{
    return cantidad;
}

const RegistroPartida* GestorPartidas::obtener(int posicion) const
{
    if (posicion < 0 || posicion >= cantidad) return nullptr;
    return &registros[posicion];
}
