#include "consola.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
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

void Consola::titulo(const string& texto)
{
    cout << "\n  ==================================================\n";
    cout << "     " << texto << "\n";
    cout << "  ==================================================\n";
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

        bool valido = !linea.empty();
        for (size_t i = 0; i < linea.length() && valido; i++) {
            if (!(isdigit((unsigned char)linea[i]) || (i == 0 && linea[i] == '-'))) {
                valido = false;
            }
        }
        if (valido && linea.length() <= 9 && linea != "-") {
            int numero = atoi(linea.c_str());
            if (numero >= minimo && numero <= maximo) {
                return numero;
            }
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
            cout << "  [!] El texto no puede estar vacio.\n";
        } else if ((int)linea.length() > largoMaximo) {
            cout << "  [!] Maximo " << largoMaximo << " caracteres.\n";
        } else if (linea.find('|') != string::npos) {
            cout << "  [!] No se permite el caracter '|'.\n";
        } else {
            return linea;
        }
    }
}

bool Consola::leerSiNo(const string& mensaje)
{
    while (true) {
        cout << mensaje << " (s/n): ";
        string linea;
        if (!getline(cin, linea)) {
            cin.clear();
            return false;
        }
        linea = aMinusculas(recortar(linea));
        if (linea == "s" || linea == "si") return true;
        if (linea == "n" || linea == "no") return false;
        cout << "  [!] Responda 's' o 'n'.\n";
    }
}

string Consola::aMinusculas(const string& texto)
{
    string resultado = texto;
    for (size_t i = 0; i < resultado.length(); i++) {
        resultado[i] = (char)(tolower((unsigned char)resultado[i]));
    }
    return resultado;
}

string Consola::recortar(const string& texto)
{
    size_t inicio = 0;
    while (inicio < texto.length() && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    size_t fin = texto.length();
    while (fin > inicio && isspace((unsigned char)texto[fin - 1])) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio);
}

bool Consola::esNombreArchivoValido(const string& texto)
{
    if (texto.empty() || texto.length() > 30) return false;
    for (size_t i = 0; i < texto.length(); i++) {
        char c = texto[i];
        if (!isalnum((unsigned char)c) && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

string Consola::fechaHoraActual()
{
    time_t ahora = time(nullptr);
    tm* local = localtime(&ahora);
    char buffer[25];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    return string(buffer);
}
