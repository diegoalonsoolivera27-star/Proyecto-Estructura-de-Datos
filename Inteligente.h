#ifndef INTELIGENTE_H
#define INTELIGENTE_H

#include <string>
#include "Modo.h"
#include "Resolvedor.h"

// modo en el que se eligen inicio y meta, y el programa muestra la solución con A*
class ModoInteligente : public Modo {
    private:
        Tablero inicio, meta;
        Solucionador solucionador;
        vector<Tablero> camino;
        bool editando;
        int selInicio, selMeta; // primera casilla elegida en cada tablero (-1 = ninguna)
        const char *mensaje;
        int paso;               // paso que se está mostrando
        double ultimoPaso;      // momento en que se mostró el último paso
        Boton botones[3];

        // posición y tamaño de los 2 tableros
        int lado() const { return altoPantalla / 6; }
        int xInicio() const { return anchoPantalla / 4 - lado() * 3 / 2; }
        int xMeta() const { return anchoPantalla * 3 / 4 - lado() * 3 / 2; }
        int yTableros() const { return altoPantalla / 2 - lado() * 3 / 2 - 40; }

        // intercambia dos casillas (siempre queda una permutación válida)
        void intercambiarCasillas(Tablero &t, int a, int b){
            int va = t.obtener(a / 3, a % 3);
            int vb = t.obtener(b / 3, b % 3);
            t.asignar(a / 3, a % 3, vb);
            t.asignar(b / 3, b % 3, va);
        }

        // primer clic elige una casilla, el segundo la intercambia
        void seleccionar(Tablero &t, int &seleccion, int casilla){
            if (casilla == -1) return;
            if (seleccion == -1) seleccion = casilla;
            else {
                if (casilla != seleccion) 
                    intercambiarCasillas(t, seleccion, casilla);
                seleccion = -1;
                mensaje = "";
            }
        }

        // reinicia la animación de la solución
        void reproducir(){
            editando = false;
            paso = 0;
            ultimoPaso = al_get_time();
            mensaje = "";
        }

    protected:
        void dibujar() override {
            int alturaTexto = al_get_font_line_height(fuente);
            int yTitulo = yTableros() - alturaTexto - 20;
            string titulo = editando ? "INICIO" : "PASO " + to_string(paso) + " DE " + to_string((int)camino.size() - 1);
            escribir(titulo.c_str(), xInicio() + lado() * 3 / 2, yTitulo);
            escribir("META", xMeta() + lado() * 3 / 2, yTitulo);

            // izquierda: el inicio (editando) o el paso actual; derecha: siempre la meta
            dibujarTablero(editando ? inicio : camino[paso], xInicio(), yTableros(), lado(),
                        editando ? selInicio : -1, Colores::azul());
            dibujarTablero(meta, xMeta(), yTableros(), lado(), selMeta, Colores::azul());

            const char *ayuda = mensaje;
            if (editando && mensaje[0] == '\0') ayuda = "Intercambia casillas con clic";
            if (!editando && paso == (int)camino.size() - 1) ayuda = "META ALCANZADA";
            escribir(ayuda, anchoPantalla / 2, yTableros() + lado() * 3 + 30);

            for (int i = 0; i < 3; i++){
                botones[i].dibujar(fuente);
            }
        }

        void manejarClic(int mx, int my) override {
            // los tableros solo se editan antes de resolver
            if (editando){
                seleccionar(inicio, selInicio, casillaClic(mx, my, xInicio(), yTableros(), lado()));
                seleccionar(meta, selMeta, casillaClic(mx, my, xMeta(), yTableros(), lado()));
            }

            if (botones[2].contiene(mx, my)){                 // REGRESAR
                salir();
            } else if (botones[0].contiene(mx, my)){
                if (editando){                                // ALEATORIO
                    inicio = meta;
                    inicio.mezclar(60 + rand() % 60);
                    selInicio = selMeta = -1;
                    mensaje = "";
                } else {                                      // EDITAR
                    editando = true;
                    mensaje = "";
                }
            } else if (botones[1].contiene(mx, my)){
                if (editando){                                // RESOLVER
                    camino = solucionador.resolver(inicio, meta);
                    selInicio = selMeta = -1;
                    if (camino.empty()){
                        mensaje = "SIN SOLUCION";
                    } else reproducir();
                } else reproducir();                          // REPETIR
            }
        }

        // avanza un paso cada segundo y cambia el texto de los botones
        void actualizar() override {
            if (!editando && paso < (int)camino.size() - 1 && al_get_time() - ultimoPaso >= 1){
                paso++;
                ultimoPaso = al_get_time();
            }
            botones[0].ponerTexto(editando ? "ALEATORIO" : "EDITAR");
            botones[1].ponerTexto(editando ? "RESOLVER" : "REPETIR");
        }

    public:
        ModoInteligente(ALLEGRO_DISPLAY *d, int ancho, int alto)
            : Modo(d, ancho, alto), editando(true), selInicio(-1), selMeta(-1), mensaje(""), paso(0), ultimoPaso(0) {
            inicio.mezclar();
            for (int i = 0; i < 3; i++)
                botones[i].colocar(anchoPantalla * (2 * i + 1) / 6 - 220, altoPantalla - 170, 440, 110);
                // botones[0] = ALEATORIO / EDITAR, botones[1] = RESOLVER / REPETIR, botones[2] = REGRESAR
            botones[2].ponerTexto("REGRESAR");
            actualizar();
        }
};

#endif