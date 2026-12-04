#ifndef MANUAL_H
#define MANUAL_H

#include <string>
#include <cmath>
#include "Modo.h"
#include "Nivel.h"
#include "Resolvedor.h"
#include "Puntuacion.h"

// modo en el que el jugador mueve las piezas
class ModoManual : public Modo {
    private:
        const Nivel &nivel;
        string alias;
        GestorPuntuaciones gestor;
        Solucionador solucionador;
        Tablero tablero, meta;
        int optimo, movimientos, sugerencias, puntos;
        int fichaSugerida; // número de la ficha que se sugiere mover (-1 = ninguna)
        bool terminado, ganado, guardado;
        Boton botones[3];

        // prepara una partida nueva según el nivel
        void nuevoJuego(){
            tablero = nivel.generarTablero(meta, optimo);
            movimientos = sugerencias = puntos = 0;
            fichaSugerida = -1;
            terminado = ganado = false;
            guardado = true;
        }

        // revisa si la partida se ganó o se perdió; al ganar guarda los puntos una sola vez
        void revisarFin(){
            int limite = nivel.limiteMovimientos(optimo);
            if (tablero == meta){
                terminado = ganado = true;
                puntos = nivel.calcularPuntos(movimientos, optimo, sugerencias);
                guardado = gestor.agregarPuntos(alias, puntos);
            } else if (limite != -1 && movimientos >= limite){
                terminado = true;
            }
        }

        // usa A* y marca la ficha del primer paso de la solución
        void sugerir(){
            int maximo = nivel.maximoSugerencias();
            if (terminado || fichaSugerida != -1) return; // no cobra dos veces la misma sugerencia
            if (maximo != -1 && sugerencias >= maximo) return;
            vector<Tablero> camino = solucionador.resolver(tablero, meta);
            if (camino.size() >= 2){
                int fv, cv;
                tablero.encontrarVacio(fv, cv);
                fichaSugerida = camino[1].obtener(fv, cv); // la ficha que pasa al espacio vacío
                sugerencias++;
            }
        }

        // posición y tamaño del tablero (a la izquierda)
        int lado() const { return altoPantalla / 5; }
        int inicioX() const { return anchoPantalla / 3 - lado() * 3 / 2; }
        int inicioY() const { return altoPantalla / 2 - lado() * 3 / 2; }

    protected:
        void dibujar() override {
            // casilla de la ficha sugerida, con un azul que pulsa
            int resaltada = -1;
            for (int i = 0; i < 9; i++)
                if (tablero.obtener(i / 3, i % 3) == fichaSugerida) resaltada = i;
            float brillo = (sin(al_get_time() * 4) + 1) / 2;
            dibujarTablero(tablero, inicioX(), inicioY(), lado(), resaltada,
                        al_map_rgb(255 - 80 * brillo, 255 - 40 * brillo, 255));

            int centroTablero = anchoPantalla / 3;
            int yInfo = inicioY() + lado() * 3 + 20;
            int alturaTexto = al_get_font_line_height(fuente);

            escribir((alias + " - " + nivel.nombre()).c_str(), centroTablero, inicioY() - alturaTexto - 20);

            int limite = nivel.limiteMovimientos(optimo);
            string texto = "MOVIMIENTOS " + to_string(movimientos);
            if (limite != -1) texto += " DE " + to_string(limite);
            escribir(texto.c_str(), centroTablero, yInfo);

            if (terminado){
                if (!ganado) texto = "SIN MOVIMIENTOS";
                else if (!guardado) texto = "NO SE PUDO GUARDAR";
                else texto = "RESUELTO +" + to_string(puntos) + " PUNTOS";
                escribir(texto.c_str(), anchoPantalla * 3 / 4, altoPantalla / 8);
            }

            for (int i = 0; i < 3; i++) botones[i].dibujar(fuente);
        }

        void manejarClic(int mx, int my) override {
            // clic en el tablero: solo mientras la partida siga activa
            int casilla = casillaClic(mx, my, inicioX(), inicioY(), lado());
            if (casilla != -1 && !terminado && tablero.mover(casilla / 3, casilla % 3)){
                movimientos++;
                fichaSugerida = -1;
                revisarFin();
            }

            if (botones[0].contiene(mx, my)) nuevoJuego();
            else if (botones[1].contiene(mx, my)) sugerir();
            else if (botones[2].contiene(mx, my)) salir();
        }

        // actualiza el texto del botón de sugerencias
        void actualizar() override {
            int maximo = nivel.maximoSugerencias();
            botones[1].ponerTexto(maximo == -1 ? "SUGERIR" : "SUGERIR " + to_string(maximo - sugerencias));
        }

    public:
        ModoManual(ALLEGRO_DISPLAY *d, int ancho, int alto, const Nivel &n, const string &jugador)
            : Modo(d, ancho, alto), nivel(n), alias(jugador) {
            const char *textos[3] = {"NUEVO JUEGO", "SUGERIR", "REGRESAR"};
            for (int i = 0; i < 3; i++){
                botones[i].colocar(anchoPantalla * 3 / 4 - 300, altoPantalla / 2 - 65 + (i - 1) * 170, 600, 130);
                botones[i].ponerTexto(textos[i]);
            }
            nuevoJuego();
            actualizar();
        }
};

#endif