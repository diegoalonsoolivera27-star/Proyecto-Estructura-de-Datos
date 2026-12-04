#ifndef TITULO_H
#define TITULO_H

#include <cstdlib>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "Boton.h"
#include "Menu.h"

// pantalla de título; al presionar una tecla pasa al menú
void titulo(ALLEGRO_DISPLAY *display, int realWidth, int realHeight, ALLEGRO_FONT *font, ALLEGRO_FONT *font2){
    // empieza la cola y registra los eventos del teclado
    ALLEGRO_EVENT_QUEUE *start = al_create_event_queue();
    al_register_event_source(start, al_get_keyboard_event_source());

    double tiempo = al_get_time();
    bool corriendo = true, visible = true;

    // posiciones del texto
    int lineHeight = al_get_font_line_height(font); // altura de una línea de texto
    int totalHeight = lineHeight * 2 + 40;          // 40 de espacio
    int startY = realHeight/2 - totalHeight/2 + 500;
    int centroX = realWidth / 2;

    while (corriendo){
        ALLEGRO_EVENT evento;
        // solo revisa el evento si de verdad llegó uno
        if (al_wait_for_event_timed(start, &evento, 0.05) && evento.type == ALLEGRO_EVENT_KEY_DOWN){
            if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE){
                al_destroy_event_queue(start);
                al_destroy_display(display);
                exit(0); // cierra el programa al presionar ESCAPE
            }
            corriendo = false; // cualquier otra tecla comienza el juego
        }
        al_clear_to_color(Colores::blanco());
        al_draw_text(font, Colores::negro(), centroX, startY, ALLEGRO_ALIGN_CENTRE, "8 PUZZLE");

        // parpadeo cada segundo
        if (al_get_time() - tiempo > 1){
            visible = !visible;
            tiempo = al_get_time();
        }
        if (visible)
            al_draw_text(font2, Colores::negro(), centroX, startY + lineHeight - 300, ALLEGRO_ALIGN_CENTRE, "press any key to start");

        al_flip_display();
    }

    // transición
    for (float i = 0; i <= 1; i += 0.05){
        al_clear_to_color(Colores::blanco());
        al_draw_text(font, Colores::negro(), centroX, startY, ALLEGRO_ALIGN_CENTRE, "8 PUZZLE");
        if (visible)
            al_draw_text(font2, Colores::negro(), centroX, startY + lineHeight - 300, ALLEGRO_ALIGN_CENTRE, "press any key to start");
        al_draw_filled_rectangle(0, 0, realWidth, realHeight, al_map_rgba_f(i, i, i, i)); // cuadro que se vuelve opaco
        al_flip_display();
        al_rest(0.02);
    }
    al_destroy_event_queue(start);

    Menu menu(display, realWidth, realHeight, font2);
    menu.ejecutar();
}

#endif