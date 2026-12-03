#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H

#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
using namespace std;

// datos de un jugador en el archivo
struct Registro {
    string alias;
    int puntos;
    string fecha; // última fecha en que ganó puntos (dd/mm/aaaa)
};

// maneja el archivo de texto de puntuaciones, una línea por jugador: alias puntos fecha
class GestorPuntuaciones {
private:
    string archivo;

    // lee el archivo a un mapa (alias -> registro); las líneas dañadas se ignoran
    map<string, Registro> cargar() const {
        map<string, Registro> jugadores;
        ifstream entrada(archivo.c_str());
        string linea;
        while (getline(entrada, linea)){
            istringstream datos(linea);
            Registro r;
            if (datos >> r.alias >> r.puntos >> r.fecha && r.puntos >= 0)
                jugadores[r.alias] = r;
        }
        return jugadores;
    }

    // fecha de hoy como texto
    static string fechaActual(){
        time_t ahora = time(NULL);
        char texto[11];
        strftime(texto, sizeof(texto), "%d/%m/%Y", localtime(&ahora));
        return texto;
    }

    // criterio de orden: más puntos primero, en empate por alias
    static bool vaAntes(const Registro &a, const Registro &b){
        if (a.puntos != b.puntos) return a.puntos > b.puntos;
        return a.alias < b.alias;
    }

public:
    GestorPuntuaciones(const string &nombreArchivo = "puntuaciones.txt") : archivo(nombreArchivo) {}

    // suma puntos al jugador (lo crea si no existe) y reescribe el archivo
    // devuelve false si no se pudo guardar
    bool agregarPuntos(const string &alias, int puntos){
        map<string, Registro> jugadores = cargar();
        Registro &r = jugadores[alias];
        if (r.alias.empty()){ r.alias = alias; r.puntos = 0; }
        r.puntos += puntos;
        r.fecha = fechaActual();

        ofstream salida(archivo.c_str());
        if (!salida) return false;
        for (map<string, Registro>::iterator it = jugadores.begin(); it != jugadores.end(); ++it)
            salida << it->second.alias << ' ' << it->second.puntos << ' ' << it->second.fecha << '\n';
        salida.flush();
        return salida.good();
    }

    // jugadores ordenados de mayor a menor puntuación
    vector<Registro> obtenerReporte() const {
        map<string, Registro> jugadores = cargar();
        vector<Registro> lista;
        for (map<string, Registro>::iterator it = jugadores.begin(); it != jugadores.end(); ++it)
            lista.push_back(it->second);
        sort(lista.begin(), lista.end(), vaAntes);
        return lista;
    }
};

#endif
