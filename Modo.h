#ifndef MODO_H
#define MODO_H

#include <cstdlib>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "Tablero.h"
#include "Boton.h"

// clase base abstracta de todas las pantallas del juego
// aquí está lo que todas comparten: fuente, cola de eventos, ciclo principal y fundidos
// cada clase hija solo define cómo se dibuja y cómo responde al usuario
class Modo {
private:
    ALLEGRO_DISPLAY *display;
    ALLEGRO_EVENT_QUEUE *cola;
    bool corriendo, saliendo;
    double inicioFundido, inicioSalida;

    // aparición y salida con un cuadro blanco de opacidad variable (0.5 s)
    void dibujarFundido(){
        float a = 1 - (al_get_time() - inicioFundido) / 0.5;
        if (a > 0)
            al_draw_filled_rectangle(0, 0, anchoPantalla, altoPantalla, al_map_rgba_f(a, a, a, a));

        if (saliendo){
            float s = (al_get_time() - inicioSalida) / 0.5;
            if (s >= 1){
                s = 1;
                corriendo = false;
            }
            al_draw_filled_rectangle(0, 0, anchoPantalla, altoPantalla, al_map_rgba_f(s, s, s, s));
        }
    }

    // libera la cola y la fuente
    void liberar(){
        if (cola) al_destroy_event_queue(cola);
        if (fuente) al_destroy_font(fuente);
        cola = NULL;
        fuente = NULL;
    }

protected:
    ALLEGRO_FONT *fuente;
    int anchoPantalla, altoPantalla;

    // empieza el fundido de salida
    void salir(){
        saliendo = true;
        inicioSalida = al_get_time();
    }

    // dibuja un texto centrado en x
    void escribir(const char *texto, int x, int y) const {
        al_draw_text(fuente, Colores::negro(), x, y, ALLEGRO_ALIGN_CENTRE, texto);
    }

    // dibuja un tablero 3x3 desde (x0, y0); la casilla resaltada (0-8, o -1) usa el color dado
    void dibujarTablero(const Tablero &t, int x0, int y0, int lado, int resaltada, ALLEGRO_COLOR colorResaltado) const {
        int alturaTexto = al_get_font_line_height(fuente);
        for (int f = 0; f < 3; f++){
            for (int c = 0; c < 3; c++){
                int valor = t.obtener(f, c);
                int x = x0 + c * lado;
                int y = y0 + f * lado;
                if (f * 3 + c == resaltada)
                    al_draw_filled_rectangle(x, y, x + lado, y + lado, colorResaltado);
                else if (valor == 0)
                    al_draw_filled_rectangle(x, y, x + lado, y + lado, Colores::gris()); // el espacio en gris

                al_draw_rectangle(x, y, x + lado, y + lado, Colores::negro(), 4);
                if (valor != 0)
                    al_draw_textf(fuente, Colores::negro(), x + lado / 2, y + lado / 2 - alturaTexto / 2,
                                  ALLEGRO_ALIGN_CENTRE, "%d", valor);
            }
        }
    }

    // devuelve la casilla (0-8) donde cayó el clic, o -1 si cayó fuera del tablero
    int casillaClic(int mx, int my, int x0, int y0, int lado) const {
        if (mx < x0 || mx >= x0 + 3 * lado || my < y0 || my >= y0 + 3 * lado) return -1;
        return ((my - y0) / lado) * 3 + (mx - x0) / lado;
    }

    // métodos que cada pantalla redefine (polimorfismo)
    virtual void dibujar() = 0;                    // obligatorio
    virtual void manejarClic(int mx, int my) = 0;  // obligatorio
    virtual void manejarTecla(int, int) {}         // opcional: (código de tecla, carácter)
    virtual void actualizar() {}                   // opcional: cambios que avanzan con el tiempo

public:
    Modo(ALLEGRO_DISPLAY *d, int ancho, int alto)
        : display(d), cola(NULL), corriendo(false), saliendo(false), inicioFundido(0), inicioSalida(0),
          fuente(NULL), anchoPantalla(ancho), altoPantalla(alto) {
        fuente = al_load_font("APOLLO.otf", 60, 0);
        cola = al_create_event_queue();
        if (cola){
            al_register_event_source(cola, al_get_keyboard_event_source());
            al_register_event_source(cola, al_get_mouse_event_source());
        }
    }

    // destructor virtual para poder borrar una hija desde un apuntador a Modo
    virtual ~Modo(){ liberar(); }

    // ciclo principal, igual para todas las pantallas
    void ejecutar(){
        if (!fuente || !cola) return;
        corriendo = true;
        saliendo = false;
        inicioFundido = al_get_time();

        while (corriendo){
            al_clear_to_color(Colores::blanco());
            dibujar();
            dibujarFundido();
            al_flip_display();

            ALLEGRO_EVENT evento;
            bool hayEvento = al_wait_for_event_timed(cola, &evento, 0.016);
            while (hayEvento){
                // ESC cierra el programa
                if (evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE){
                    liberar();
                    al_destroy_display(display);
                    exit(0);
                }
                if (!saliendo){ // ignora la entrada mientras se desvanece
                    if (evento.type == ALLEGRO_EVENT_KEY_CHAR)
                        manejarTecla(evento.keyboard.keycode, evento.keyboard.unichar);
                    if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1)
                        manejarClic(evento.mouse.x, evento.mouse.y);
                }
                hayEvento = al_get_next_event(cola, &evento);
            }
            actualizar();
        }
    }
};

#endif
