#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include <cstdlib>
#include <cmath>
using namespace std;

class Tablero {
private:
    int celdas[3][3]; // la matriz del juego, el 0 es el espacio vacío

public:
    // al crear un tablero queda ya en la meta clásica: 1 2 3 / 4 5 6 / 7 8 _
    Tablero(){
        int n = 1;
        for (int f = 0; f < 3; f++)
            for (int c = 0; c < 3; c++)
                celdas[f][c] = n++; // llena del 1 al 9 en orden
        celdas[2][2] = 0;           // el 9 de la última casilla lo cambio por el espacio
    }

    // devuelve lo que hay en una casilla
    int obtener(int f, int c) const { return celdas[f][c]; }

    // pone un valor en una casilla (sirve para armar inicio y meta a mano)
    void asignar(int f, int c, int valor){ celdas[f][c] = valor; }

    // busca dónde está el 0 y guarda su fila y columna en fv y cv
    void encontrarVacio(int &fv, int &cv) const {
        for (int f = 0; f < 3; f++)
            for (int c = 0; c < 3; c++)
                if (celdas[f][c] == 0){ fv = f; cv = c; }
    }

    // mueve la ficha de (f,c) al espacio vacío, solo si está pegada a él
    // devuelve true si se movió y false si el movimiento no era válido
    bool mover(int f, int c){
        int fv, cv;
        encontrarVacio(fv, cv);
        if (abs(f - fv) + abs(c - cv) != 1) return false; // si la distancia no es 1 no es vecina
        celdas[fv][cv] = celdas[f][c]; // la ficha pasa al lugar del espacio
        celdas[f][c] = 0;              // y el espacio queda donde estaba la ficha
        return true;
    }

    // regresa todos los tableros a los que se llega con un solo movimiento
    // son los vecinos de este nodo en el grafo
    vector<Tablero> vecinos() const {
        vector<Tablero> lista;
        int fv, cv;
        encontrarVacio(fv, cv);
        // desplazamientos para ir arriba, abajo, izquierda y derecha del espacio
        int df[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++){
            int f = fv + df[i], c = cv + dc[i]; // casilla vecina del espacio
            // revisa que no se salga del tablero
            if (f >= 0 && f < 3 && c >= 0 && c < 3){
                Tablero nuevo = *this; // trabaja sobre una copia para no alterar el original
                nuevo.mover(f, c);
                lista.push_back(nuevo);
            }
        }
        return lista;
    }

    // dos tableros son iguales si todas sus casillas coinciden
    bool operator==(const Tablero &otro) const {
        for (int f = 0; f < 3; f++)
            for (int c = 0; c < 3; c++)
                if (celdas[f][c] != otro.celdas[f][c]) return false;
        return true;
    }

    // define un orden entre tableros comparando casilla por casilla
    bool operator<(const Tablero &otro) const {
        for (int f = 0; f < 3; f++)
            for (int c = 0; c < 3; c++)
                if (celdas[f][c] != otro.celdas[f][c])
                    return celdas[f][c] < otro.celdas[f][c]; // decide la primera casilla distinta
        return false; // si son iguales ninguno es menor
    }

    // h(n): suma de cuántas casillas le faltan a cada ficha para llegar a su lugar en la meta
    int distanciaManhattan(const Tablero &meta) const {
        int total = 0;
        for (int f = 0; f < 3; f++)
            for (int c = 0; c < 3; c++){
                int valor = celdas[f][c];
                if (valor == 0) continue;
                // busca en la meta dónde debería estar esta ficha
                for (int mf = 0; mf < 3; mf++)
                    for (int mc = 0; mc < 3; mc++)
                        if (meta.celdas[mf][mc] == valor)
                            total += abs(f - mf) + abs(c - mc); // filas + columnas de diferencia
            }
        return total;
    }

    // cuenta las inversiones: pares de fichas donde la de la izquierda es mayor
    // el tablero se lee como una fila de 9 y el 0 se ignora
    int contarInversiones() const {
        int inv = 0;
        for (int i = 0; i < 9; i++)
            for (int j = i + 1; j < 9; j++){
                // convierte la posición lineal (0-8) a fila y columna
                int a = celdas[i/3][i%3], b = celdas[j/3][j%3];
                if (a != 0 && b != 0 && a > b) inv++;
            }
        return inv;
    }

    // dos tableros se pueden resolver entre sí solo si sus inversiones tienen la misma paridad
    bool tieneSolucionHacia(const Tablero &meta) const {
        return contarInversiones() % 2 == meta.contarInversiones() % 2;
    }

    // revuelve el tablero haciendo movimientos válidos al azar
    // así nunca queda una combinación imposible de resolver
    void mezclar(int pasos = 100){
        for (int i = 0; i < pasos; i++){
            vector<Tablero> v = vecinos();     // movimientos posibles desde aquí
            *this = v[rand() % v.size()];      // elije uno al azar y se queda con ese tablero
        }
    }
};

#endif