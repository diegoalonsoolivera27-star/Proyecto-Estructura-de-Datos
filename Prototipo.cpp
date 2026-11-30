#include <iostream>
using namespace std;
#include "Tablero.h"
#include "Resolvedor.h"

int main(){
    Tablero t;
    t.mezclar();
    Tablero meta;
    Solucionador s;
    vector<Tablero> camino = s.resolver(t, meta);
    cout << "pasos = " << camino.size() - 1 << endl;
}