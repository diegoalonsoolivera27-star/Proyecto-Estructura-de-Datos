#ifndef INTELIGENTE_H
#define INTELIGENTE_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "Tablero.h"
#include "Resolvedor.h"

// dibuja un tablero 3x3 con su esquina superior izquierda en (x0, y0)
void dibujarTableroInteligente(const Tablero &t, int x0, int y0, int lado, ALLEGRO_FONT *font){
    int alturaTexto = al_get_font_line_height(font);
    for (int f = 0; f < 3; f++){
        for (int c = 0; c < 3; c++){
            int valor = t.obtener(f, c);
            int x = x0 + c * lado;
            int y = y0 + f * lado;
            if (valor == 0)
                al_draw_filled_rectangle(x, y, x + lado, y + lado, al_map_rgb(235, 235, 235)); // el espacio en gris
            al_draw_rectangle(x, y, x + lado, y + lado, color.negro, 4);
            if (valor != 0)
                al_draw_textf(font, color.negro, x + lado / 2, y + lado / 2 - alturaTexto / 2, ALLEGRO_ALIGN_CENTRE, "%d", valor);
        }
    }
}

void modoInteligente(ALLEGRO_DISPLAY *display, int realWidth, int realHeight){
    ALLEGRO_FONT *fuente = al_load_font("APOLLO.otf", 60, 0);
    if (!fuente) return;

    ALLEGRO_EVENT_QUEUE *cola = al_create_event_queue();
    al_register_event_source(cola, al_get_keyboard_event_source());

    // inicio aleatorio y meta clásica
    Tablero inicio, meta;
    inicio.mezclar();
    Solucionador solucionador;
    vector<Tablero> camino = solucionador.resolver(inicio, meta);

    int paso = 0;                       // paso que se está mostrando
    double ultimoPaso = al_get_time();  // momento en que se mostró el último paso

    // posición y tamaño del tablero, centrado en la pantalla
    int lado = realHeight / 5;
    int x0 = realWidth / 2 - lado * 3 / 2;
    int y0 = realHeight / 2 - lado * 3 / 2;
    int alturaTexto = al_get_font_line_height(fuente);

    bool corriendo = true;
    while (corriendo){
        al_clear_to_color(al_map_rgb(255, 255, 255));
        if (camino.empty()){
            al_draw_text(fuente, color.negro, realWidth / 2, realHeight / 2, ALLEGRO_ALIGN_CENTRE, "SIN SOLUCION");
        } else {
            al_draw_textf(fuente, color.negro, realWidth / 2, y0 - alturaTexto - 30, ALLEGRO_ALIGN_CENTRE, "PASO %d DE %d", paso, (int)camino.size() - 1);

            // tablero en el paso actual
            dibujarTableroInteligente(camino[paso], x0, y0, lado, fuente);

            if (paso == (int)camino.size() - 1)
                al_draw_text(fuente, color.negro, realWidth / 2, y0 + lado * 3 + 30, ALLEGRO_ALIGN_CENTRE, "META ALCANZADA");
            else
                al_draw_text(fuente, color.negro, realWidth / 2, y0 + lado * 3 + 30, ALLEGRO_ALIGN_CENTRE, "ESC para volver");
        }
        al_flip_display();

        // espera un evento máximo 0.05 s para que la animación avance sola
        ALLEGRO_EVENT evento;
        if (al_wait_for_event_timed(cola, &evento, 0.05)){
            if (evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                corriendo = false;
        }

        // pasa al siguiente paso cada 1.5 segundos hasta llegar a la meta
        if (!camino.empty() && paso < (int)camino.size() - 1 && al_get_time() - ultimoPaso >= 1.5){
            paso++;
            ultimoPaso = al_get_time();
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
}

#endif