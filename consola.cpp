#include "Consola.h"
#include <iostream>
#include <cstdlib>
#include <cctype>

using namespace std;

void Consola::limpiarPantalla()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Consola::pausar()
{
    cout << "\n  Presione ENTER para continuar...";
    string basura;
    getline(cin, basura);
}

int Consola::leerEntero(const string& mensaje, int minimo, int maximo)
{
    while (true) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            cin.clear();
            return minimo;
        }
        linea = recortar(linea);

        bool valido = !linea.empty() && linea.length() <= 9;
        for (size_t i = 0; i < linea.length() && valido; i++) {
            if (!isdigit(static_cast<unsigned char>(linea[i]))) valido = false;
        }
        if (valido) {
            int numero = atoi(linea.c_str());
            if (numero >= minimo && numero <= maximo) return numero;
        }
        cout << "  [!] Entrada invalida. Escriba un numero entre "
             << minimo << " y " << maximo << ".\n";
    }
}

string Consola::leerTexto(const string& mensaje, int largoMaximo)
{
    while (true) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            cin.clear();
            return "Jugador";
        }
        linea = recortar(linea);

        if (linea.empty()) {
            cout << "  [!] No puede estar vacio.\n";
        } else if (static_cast<int>(linea.length()) > largoMaximo) {
            cout << "  [!] Maximo " << largoMaximo << " caracteres.\n";
        } else {
            return linea;
        }
    }
}

string Consola::aMinusculas(const string& texto)
{
    string resultado = texto;
    for (size_t i = 0; i < resultado.length(); i++) {
        resultado[i] = static_cast<char>(tolower(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

string Consola::recortar(const string& texto)
{
    size_t inicio = 0;
    while (inicio < texto.length() && isspace(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }
    size_t fin = texto.length();
    while (fin > inicio && isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio);
}