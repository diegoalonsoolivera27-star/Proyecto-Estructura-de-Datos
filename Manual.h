#ifndef MANUAL_H
#define MANUAL_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "Tablero.h"
#include "Resolvedor.h"

// dibuja el tablero 3x3 con su esquina superior izquierda en (x0, y0)
// fichaSugerida es el número de la ficha que se resalta, o -1 si no hay ninguna
void dibujarTableroManual(const Tablero &t, int x0, int y0, int lado, ALLEGRO_FONT *font, int fs, float brillo){
    int altTexto = al_get_font_line_height(font);
    for (int f = 0; f < 3; f++){
        for (int c = 0; c < 3; c++){
            int valor = t.obtener(f, c);
            int x = x0 + c * lado;
            int y = y0 + f * lado;
            if (valor == fs){
                // brillo = 1 / azul fuerte y brillo = 0 / blanco
                al_draw_filled_rectangle(x, y, x + lado, y + lado, al_map_rgb(255 - 80 * brillo, 255 - 40 * brillo, 255));
            } else if (valor == 0){
                al_draw_filled_rectangle(x, y, x + lado, y + lado, al_map_rgb(235, 235, 235)); // el espacio en gris
            }
            
            al_draw_rectangle(x, y, x + lado, y + lado, color.negro, 4);
            if (valor != 0)
                al_draw_textf(font, color.negro, x + lado / 2, y + lado / 2 - altTexto / 2, ALLEGRO_ALIGN_CENTRE, "%d", valor);
        }
    }
}

void modoManual(ALLEGRO_DISPLAY *display, int realWidth, int realHeight){
    ALLEGRO_FONT *fuente = al_load_font("APOLLO.otf", 60, 0);
    if (!fuente) return;

    ALLEGRO_EVENT_QUEUE *cola = al_create_event_queue();
    al_register_event_source(cola, al_get_keyboard_event_source());
    al_register_event_source(cola, al_get_mouse_event_source());

    // meta clásica y un tablero inicial mezclado al azar
    Tablero tablero, meta;
    tablero.mezclar(60 + rand() % 60);
    Solucionador solucionador;

    int fichaSugerida = -1; // número de la ficha que se sugiere mover (-1 = ninguna)
    double inicioFundido = al_get_time(); // momento en que empieza la aparición
    bool saliendo = false;  // true cuando se presiona regresar
    double inicioSalida = 0; // momento en que empieza el fundido de salida

    // posición y tamaño del tablero (izquierda)
    int lado = realHeight / 5;
    int x0 = realWidth / 3 - lado * 3 / 2;
    int y0 = realHeight / 2 - lado * 3 / 2;
    int alturaTexto = al_get_font_line_height(fuente);

    // posición y tamaño de los 3 botones (derecha)
    const char *etiquetas[3] = {"NUEVO JUEGO", "SUGERIR", "REGRESAR"};
    int ancho = al_get_text_width(fuente, "NUEVO JUEGO") + 80;
    int alto = alturaTexto + 30;
    int xBoton = realWidth * 3 / 4 - ancho / 2;
    int yBoton[3];
    yBoton[1] = realHeight / 2 - alto / 2; // el de en medio queda centrado
    yBoton[0] = yBoton[1] - alto - 30; // arriba
    yBoton[2] = yBoton[1] + alto + 30; // abajo

    bool corriendo = true;
    while (corriendo){
        al_clear_to_color(al_map_rgb(255, 255, 255));

        float brillo = (sin(al_get_time() * 4) + 1) / 2; // 4 controla velocidad, brillo va de 0 a 1 y de vuelta en 1.5 s
        // tablero actual
        dibujarTableroManual(tablero, x0, y0, lado, fuente, fichaSugerida, brillo);

        // botones
        for (int i = 0; i < 3; i++){
            al_draw_rectangle(xBoton, yBoton[i], xBoton + ancho, yBoton[i] + alto, color.negro, 4);
            al_draw_text(fuente, color.negro, xBoton + ancho / 2, yBoton[i] + 15, ALLEGRO_ALIGN_CENTRE, etiquetas[i]);
        }

        // aviso cuando el tablero ya está en la meta
        if (tablero == meta)
            al_draw_text(fuente, color.negro, realWidth / 2, y0 - alturaTexto - 30, ALLEGRO_ALIGN_CENTRE, "RESUELTO");

        // aparición con fundido: el cuadro blanco empieza opaco y se vuelve transparente en 0.5 s
        float a = 1 - (al_get_time() - inicioFundido) / 0.5;
        if (a > 0)
            al_draw_filled_rectangle(0, 0, realWidth, realHeight, al_map_rgba_f(a, a, a, a));

        // salida con fundido: el cuadro blanco se vuelve opaco y se sale del modo
        if (saliendo){
            float s = (al_get_time() - inicioSalida) / 0.5;
            if (s > 1){
                s = 1;
            }
            al_draw_filled_rectangle(0, 0, realWidth, realHeight, al_map_rgba_f(s, s, s, s));
            if (s >= 1){
                corriendo = false;
            }
        }

        al_flip_display();

        // espera un evento y vacía la cola
        ALLEGRO_EVENT evento;
        bool hayEvento = al_wait_for_event_timed(cola, &evento, 0.016);
        while (hayEvento){

            // ESC cierra el programa
            if (evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE){
                al_destroy_event_queue(cola);
                al_destroy_font(fuente);
                al_destroy_display(display);
                exit(0);
            }

            if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && !saliendo){
                int mx = evento.mouse.x;
                int my = evento.mouse.y;

                // clic dentro del tablero: se convierte a fila y columna y se intenta mover la ficha
                if (mx >= x0 && mx < x0 + 3 * lado && my >= y0 && my < y0 + 3 * lado){
                    int f = (my - y0) / lado;
                    int c = (mx - x0) / lado;
                    if (tablero.mover(f, c))
                        fichaSugerida = -1; // al mover, la sugerencia anterior ya no sirve
                }

                // clic en alguno de los botones
                for (int i = 0; i < 3; i++){
                    if (mx >= xBoton && mx <= xBoton + ancho && my >= yBoton[i] && my <= yBoton[i] + alto){
                        if (i == 0){  // NUEVO JUEGO: tablero al azar
                            tablero = meta;
                            tablero.mezclar(60 + rand() % 60);
                            fichaSugerida = -1;
                        } else if (i == 1){  // SUGERIR: A* y se toma el primer paso
                            vector<Tablero> camino = solucionador.resolver(tablero, meta); // se obtiene el camino completo
                            if (camino.size() >= 2){ // si hay al menos un paso, el primero es tablero actual y el segundo es siguiente
                                int fv, cv;
                                tablero.encontrarVacio(fv, cv); 
                                fichaSugerida = camino[1].obtener(fv, cv); // la ficha que se mueve al espacio vacío es la sugerida
                            }
                        } else {  // REGRESAR: sale del modo y vuelve al menú
                            saliendo = true;
                            inicioSalida = al_get_time();
                        }
                    }
                }
            }
            hayEvento = al_get_next_event(cola, &evento);   // toma el siguiente evento pendiente, si lo hay
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
}

#endif