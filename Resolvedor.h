#ifndef RESOLVEDOR_H
#define RESOLVEDOR_H

#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include "Tablero.h"
using namespace std;

class Solucionador {
private:
    // cada nodo guarda el tablero, cuántos movimientos llevo (g) y quién lo generó
    struct Nodo {
        Tablero estado;
        int g;
        int padre; // posición del padre en el vector nodos, -1 si es el inicial
    };
    vector<Nodo> nodos; // aquí van todos los nodos que voy descubriendo

public:
    // devuelve los tableros del inicio a la meta, o vacío si no se puede
    vector<Tablero> resolver(const Tablero &inicio, const Tablero &meta){
        nodos.clear();
        vector<Tablero> camino;

        // si la paridad de inversiones no coincide, no se puede resolver y no intenta
        if (!inicio.tieneSolucionHacia(meta)) return camino;

        // cola de prioridad con (f, índice del nodo), sale el de menor f
        typedef pair<int,int> Par;
        priority_queue<Par, vector<Par>, greater<Par> > abierta; // invierte el orden para que salga el MENOR

        // el menor g con el que he llegado a cada tablero, para no repetir
        map<Tablero,int> mejorG;

        // mete el tablero inicial
        nodos.push_back({inicio, 0, -1});
        mejorG[inicio] = 0;
        abierta.push(Par(inicio.distanciaManhattan(meta), 0));

        while (!abierta.empty()){
            // saco el nodo con menor f
            int idx = abierta.top().second;
            abierta.pop();
            Nodo actual = nodos[idx]; // copia porque el vector puede crecer y mover los datos

            // si ya encontró un camino más corto a este tablero, este se ignora
            if (actual.g > mejorG[actual.estado]) continue;

            // llega a la meta, regresa siguiendo los padres para armar el camino
            if (actual.estado == meta){
                for (int i = idx; i != -1; i = nodos[i].padre)
                    camino.push_back(nodos[i].estado);
                reverse(camino.begin(), camino.end()); // quedó al revés, lo voltea
                return camino;
            }

            // genera los tableros a un movimiento de distancia
            vector<Tablero> lista = actual.estado.vecinos();
            for (size_t i = 0; i < lista.size(); i++){
                int g = actual.g + 1; // un movimiento más
                map<Tablero,int>::iterator it = mejorG.find(lista[i]);

                // lo agregoa solo si es nuevo o si se llegó a él con menos movimientos
                if (it == mejorG.end() || g < it->second){
                    mejorG[lista[i]] = g;
                    nodos.push_back({lista[i], g, idx});
                    int f = g + lista[i].distanciaManhattan(meta); // f = g + h
                    abierta.push(Par(f, (int)nodos.size() - 1));
                }
            }
        }
        return camino; // si se acaba la cola no hubo solución
    }
};

#endif