#ifndef NIVEL_H
#define NIVEL_H

#include "Tablero.h"
#include "Resolvedor.h"

// clase base abstracta de los niveles de dificultad
class Nivel {
    public:
        virtual ~Nivel() {}

        virtual const char *nombre() const = 0;
        virtual int minimoOptimo() const = 0;                 // menor solución óptima permitida
        virtual int maximoOptimo() const = 0;                 // mayor solución óptima permitida
        virtual int maximoSugerencias() const = 0;            // -1 = sin límite
        virtual int limiteMovimientos(int optimo) const = 0;  // -1 = sin límite
        virtual int puntosBase() const = 0;
        virtual int costoSugerencia() const = 0;

        // puntos ganados: base, menos 5 por movimiento de más y menos el costo de las sugerencias
        int calcularPuntos(int movimientos, int optimo, int sugerencias) const {
            int extra = movimientos > optimo ? movimientos - optimo : 0;
            int puntos = puntosBase() - 5 * extra - costoSugerencia() * sugerencias;
            int minimo = puntosBase() / 10; // ganar siempre da algo
            return puntos > minimo ? puntos : minimo;
        }

        // mezcla desde la meta hasta que la solución óptima (según A*) quede en el rango del nivel
        // en optimo se guarda el número de movimientos de esa solución
        Tablero generarTablero(const Tablero &meta, int &optimo) const {
            Solucionador solucionador;
            while (true){
                Tablero t = meta;
                // para soluciones cortas basta una mezcla corta, para largas una mezcla larga
                int pasos = maximoOptimo() <= 12 ? minimoOptimo() + rand() % 30 : 80 + rand() % 60;
                t.mezclar(pasos);
                optimo = (int)solucionador.resolver(t, meta).size() - 1;
                if (optimo >= minimoOptimo() && optimo <= maximoOptimo()) return t;
            }
        }
};

// nivel fácil: soluciones cortas, sin límites
class NivelFacil : public Nivel {
    public:
        const char *nombre() const override { return "FACIL"; }
        int minimoOptimo() const override { return 6; }
        int maximoOptimo() const override { return 12; }
        int maximoSugerencias() const override { return -1; }
        int limiteMovimientos(int) const override { return -1; }
        int puntosBase() const override { return 100; }
        int costoSugerencia() const override { return 10; }
};

// nivel difícil: soluciones largas, 3 sugerencias y límite de movimientos
class NivelDificil : public Nivel {
    public:
        const char *nombre() const override { return "DIFICIL"; }
        int minimoOptimo() const override { return 18; }
        int maximoOptimo() const override { return 26; }
        int maximoSugerencias() const override { return 3; }
        int limiteMovimientos(int optimo) const override { return optimo * 3; }
        int puntosBase() const override { return 300; }
        int costoSugerencia() const override { return 30; }
};

#endif
