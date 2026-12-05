#include "historial.h"
#include <sstream>
#include <iomanip>

using namespace std;

Historial::Historial() : cabeza(nullptr), cola(nullptr), cantidad(0) {}

Historial::~Historial()
{
    limpiar();
}

void Historial::agregar(const Movimiento& m)
{
    NodoMovimiento* nuevo = new NodoMovimiento;
    nuevo->dato = m;
    nuevo->siguiente = nullptr;

    if (cabeza == nullptr) {
        cabeza = nuevo;
        cola = nuevo;
    } else {
        cola->siguiente = nuevo;
        cola = nuevo;
    }
    cantidad++;
}

void Historial::limpiar()
{
    NodoMovimiento* actual = cabeza;
    while (actual != nullptr) {
        NodoMovimiento* aBorrar = actual;
        actual = actual->siguiente;
        delete aBorrar;
    }
    cabeza = nullptr;
    cola = nullptr;
    cantidad = 0;
}

int Historial::getCantidad() const
{
    return cantidad;
}

string Historial::describir(const Movimiento& m)
{
    ostringstream texto;
    string color;
    if (m.turno == 'B') {
        color = "Blancas";
    } else {
        color = "Negras ";
    }
    texto << setw(3) << m.numero << ". "
          << color << "  "
          << m.pieza << "  "
          << coordenadaATexto(m.origen) << " -> " << coordenadaATexto(m.destino);
    if (m.capturada != '.') {
        texto << "   captura " << m.capturada;
    }
    if (m.daJaque) {
        texto << "   JAQUE";
    }
    return texto.str();
}

void Historial::mostrar() const
{
    cout << "\n=========== HISTORIAL DE MOVIMIENTOS ===========\n";
    if (cabeza == nullptr) {
        cout << "  (todavia no hay movimientos)\n";
        return;
    }
    NodoMovimiento* actual = cabeza;
    while (actual != nullptr) {
        cout << "  " << describir(actual->dato) << "\n";
        actual = actual->siguiente;
    }
    cout << "  Total de jugadas: " << cantidad << "\n";
}

int Historial::buscarPorPieza(char letra) const
{
    if (letra >= 'a' && letra <= 'z') letra = (char)(letra - 'a' + 'A');

    int encontrados = 0;
    NodoMovimiento* actual = cabeza;
    while (actual != nullptr) {
        char p = actual->dato.pieza;
        if (p >= 'a' && p <= 'z') p = (char)(p - 'a' + 'A');
        if (p == letra) {
            cout << "  " << describir(actual->dato) << "\n";
            encontrados++;
        }
        actual = actual->siguiente;
    }
    return encontrados;
}

void Historial::guardar(ostream& salida) const
{
    NodoMovimiento* actual = cabeza;
    while (actual != nullptr) {
        const Movimiento& m = actual->dato;
        salida << m.numero << ' ' << m.turno << ' ' << m.pieza << ' ' << m.capturada << ' '
               << m.origen.fila << ' ' << m.origen.columna << ' '
               << m.destino.fila << ' ' << m.destino.columna << ' '
               << m.daJaque << '\n';
        actual = actual->siguiente;
    }
}

bool Historial::cargarLinea(const string& linea)
{
    istringstream entrada(linea);
    Movimiento m;
    int jaque = 0;
    entrada >> m.numero >> m.turno >> m.pieza >> m.capturada
            >> m.origen.fila >> m.origen.columna
            >> m.destino.fila >> m.destino.columna >> jaque;

    if (entrada.fail()) return false;
    if (!coordenadaValida(m.origen) || !coordenadaValida(m.destino)) return false;
    if (m.turno != 'B' && m.turno != 'N') return false;

    m.daJaque = (jaque == 1);
    agregar(m);
    return true;
}
