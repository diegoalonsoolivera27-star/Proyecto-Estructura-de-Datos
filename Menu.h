#ifndef MENU_H
#define MENU_H

#include <cstdlib>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "Boton.h"
#include "Modo.h"
#include "Nivel.h"
#include "Seleccion.h"
#include "Manual.h"
#include "Inteligente.h"
#include "Reporte.h"

// menú principal del juego
class Menu {
private:
    static const int OPCIONES = 4;
    ALLEGRO_DISPLAY *display;
    ALLEGRO_FONT *fuente;
    int anchoPantalla, altoPantalla;
    Boton botones[OPCIONES];

    // dibuja los botones del menú
    void dibujar() const {
        al_clear_to_color(Colores::blanco());
        for (int i = 0; i < OPCIONES; i++) botones[i].dibujar(fuente);
    }

    // aparece = true va de blanco al menú, false va del menú a blanco
    void fundido(bool aparece) const {
        for (float k = 0; k <= 1; k += 0.05){
            float i = aparece ? 1 - k : k; // opacidad del cuadro blanco
            dibujar();
            al_draw_filled_rectangle(0, 0, anchoPantalla, altoPantalla, al_map_rgba_f(i, i, i, i));
            al_flip_display();
            al_rest(0.02);
        }
    }

    // ejecuta cualquier pantalla por medio de la clase base (polimorfismo)
    void abrir(Modo &modo) const { modo.ejecutar(); }

    // pide alias y nivel, y empieza el modo manual
    void jugarManual(){
        Seleccion seleccion(display, anchoPantalla, altoPantalla);
        abrir(seleccion);
        if (seleccion.obtenerNivel() == 0) return;

        NivelFacil facil;
        NivelDificil dificil;
        const Nivel *nivel = &facil;
        if (seleccion.obtenerNivel() == 2) nivel = &dificil;

        ModoManual manual(display, anchoPantalla, altoPantalla, *nivel, seleccion.obtenerAlias());
        abrir(manual);
    }

public:
    Menu(ALLEGRO_DISPLAY *d, int ancho, int alto, ALLEGRO_FONT *f)
        : display(d), fuente(f), anchoPantalla(ancho), altoPantalla(alto) {
        const char *textos[OPCIONES] = {"MODO MANUAL", "MODO INTELIGENTE", "PUNTUACIONES", "SALIR"};
        int anchoBoton = al_get_text_width(fuente, "MODO INTELIGENTE") + 200;
        int altoBoton = altoPantalla / 6;
        for (int i = 0; i < OPCIONES; i++){
            botones[i].colocar(anchoPantalla / 2 - anchoBoton / 2, altoPantalla / 10 + i * (altoBoton + 40), anchoBoton, altoBoton);
            botones[i].ponerTexto(textos[i]);
        }
    }

    // ciclo del menú, termina al elegir SALIR o presionar ESC
    void ejecutar(){
        ALLEGRO_EVENT_QUEUE *cola = al_create_event_queue();
        al_register_event_source(cola, al_get_keyboard_event_source());
        al_register_event_source(cola, al_get_mouse_event_source());
        bool aparecer = true, corriendo = true;

        while (corriendo){
            if (aparecer){
                fundido(true);
                aparecer = false;
            }
            dibujar();
            al_flip_display();

            ALLEGRO_EVENT evento;
            al_wait_for_event(cola, &evento);

            if (evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                corriendo = false;
            if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1){
                int elegido = -1;
                for (int i = 0; i < OPCIONES; i++)
                    if (botones[i].contiene(evento.mouse.x, evento.mouse.y)) elegido = i;
                if (elegido == -1) continue;
                fundido(false);

                if (elegido == 0){
                    jugarManual();
                } else if (elegido == 1){
                    ModoInteligente inteligente(display, anchoPantalla, altoPantalla);
                    abrir(inteligente);
                } else if (elegido == 2){
                    ModoReporte reporte(display, anchoPantalla, altoPantalla);
                    abrir(reporte);
                } else {
                    corriendo = false;
                }
                al_flush_event_queue(cola); // descarta los clics acumulados
                aparecer = true;
            }
        }
        al_destroy_event_queue(cola);
    }
};

#endif