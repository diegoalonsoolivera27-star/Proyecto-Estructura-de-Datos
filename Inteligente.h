#ifndef INTELIGENTE_H
#define INTELIGENTE_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "Tablero.h"
#include "Resolvedor.h"

// dibuja un tablero 3x3 con su esquina superior izquierda en (x0, y0)
// seleccion es la casilla marcada (0-8), o -1 si no hay ninguna
void dibujarTableroInteligente(const Tablero &t, int x0, int y0, int lado, ALLEGRO_FONT *font, int seleccion){
    int alturaTexto = al_get_font_line_height(font);
    for (int f = 0; f < 3; f++){
        for (int c = 0; c < 3; c++){
            int valor = t.obtener(f, c);
            int x = x0 + c * lado;
            int y = y0 + f * lado;
            if (f * 3 + c == seleccion)
                al_draw_filled_rectangle(x, y, x + lado, y + lado, al_map_rgb(190, 220, 255)); // casilla elegida en azul
            else if (valor == 0)
                al_draw_filled_rectangle(x, y, x + lado, y + lado, al_map_rgb(235, 235, 235)); // el espacio en gris
                
            al_draw_rectangle(x, y, x + lado, y + lado, color.negro, 4);
            if (valor != 0)
                al_draw_textf(font, color.negro, x + lado / 2, y + lado / 2 - alturaTexto / 2, ALLEGRO_ALIGN_CENTRE, "%d", valor);
        }
    }
}

// devuelve el índice (0-8) de la casilla donde cayó el clic, o -1 si cayó fuera del tablero
int casillaClic(int mx, int my, int x0, int y0, int lado){
    if (mx < x0 || mx >= x0 + 3 * lado || my < y0 || my >= y0 + 3 * lado) return -1;
    return ((my - y0) / lado) * 3 + (mx - x0) / lado; // regresa el índice del número del tablero seleccionado
}

// intercambia dos casillas (siempre una permutación válida)
void intercambiarCasillas(Tablero &t, int a, int b){
    int va = t.obtener(a / 3, a % 3);
    int vb = t.obtener(b / 3, b % 3);
    t.asignar(a / 3, a % 3, vb);
    t.asignar(b / 3, b % 3, va);
}

void modoInteligente(ALLEGRO_DISPLAY *display, int realWidth, int realHeight){
    ALLEGRO_FONT *fuente = al_load_font("APOLLO.otf", 60, 0);
    if (!fuente) return;

    ALLEGRO_EVENT_QUEUE *cola = al_create_event_queue();
    al_register_event_source(cola, al_get_keyboard_event_source());
    al_register_event_source(cola, al_get_mouse_event_source());

    // inicio aleatorio y meta clásica
    Tablero inicio, meta;
    inicio.mezclar();
    Solucionador solucionador;
    vector<Tablero> camino = solucionador.resolver(inicio, meta);

    bool editando = true;
    int selInicio = -1, selMeta = -1;
    const char *mensaje = "";

    int paso = 0;                       // paso que se está mostrando
    double ultimoPaso = al_get_time();  // momento en que se mostró el último paso
    double animacion = al_get_time(); // momento en que empieza la aparición
    bool saliendo = false;  // NUEVO: true cuando se presiona regresar
    double inicioSalida = 0; // NUEVO: momento en que empieza el fundido de salida

    // posición y tamaño de los 2 tableros
    int lado = realHeight / 6;
    int xInicio = realWidth / 4 - lado * 3 / 2;
    int xMeta = realWidth * 3 / 4 - lado * 3 / 2;
    int y0 = realHeight / 2 - lado * 3 / 2 - 40;
    int alturaTexto = al_get_font_line_height(fuente);

    // posición y tamaño de los 3 botones
    int ancho = al_get_text_width(fuente, "ALEATORIO") + 80;
    int alto = alturaTexto + 30;
    int yBoton = realHeight - alto - 60;
    int xBoton[3]; // NUEVO: ahora son 3 botones
    for (int i = 0; i < 3; i++)
        xBoton[i] = realWidth * (2 * i + 1) / 6 - ancho / 2;

    bool corriendo = true;
    while (corriendo){
        al_clear_to_color(al_map_rgb(255, 255, 255));

        // título sobre el tablero izquierdo: "INICIO" al editar
        if (editando)
            al_draw_text(fuente, color.negro, xInicio + lado * 3 / 2, y0 - alturaTexto - 20, ALLEGRO_ALIGN_CENTRE, "INICIO");
        else
            al_draw_textf(fuente, color.negro, xInicio + lado * 3 / 2, y0 - alturaTexto - 20, ALLEGRO_ALIGN_CENTRE, "PASO %d DE %d", paso, (int)camino.size() - 1);

        al_draw_text(fuente, color.negro, xMeta + lado * 3 / 2, y0 - alturaTexto - 20, ALLEGRO_ALIGN_CENTRE, "META");

        // tablero izquierdo: el inicio (editando) o el paso actual de la solución
        if (editando)
            dibujarTableroInteligente(inicio, xInicio, y0, lado, fuente, selInicio);
        else
            dibujarTableroInteligente(camino[paso], xInicio, y0, lado, fuente, -1);

        // tablero derecho: siempre la meta
        dibujarTableroInteligente(meta, xMeta, y0, lado, fuente, selMeta);

        // texto inferior
        const char *textoAyuda = mensaje;
        if (editando && mensaje[0] == '\0')
            textoAyuda = "Intercambia casillas con clic";
        if (!editando && paso == (int)camino.size() - 1)
            textoAyuda = "META ALCANZADA";

        al_draw_text(fuente, color.negro, realWidth / 2, y0 + lado * 3 + 30, ALLEGRO_ALIGN_CENTRE, textoAyuda);

        // botones: su texto depende de si se está editando o reproduciendo
        const char *etiquetas[3]; // NUEVO: 3 etiquetas
        etiquetas[0] = editando ? "ALEATORIO" : "EDITAR";
        etiquetas[1] = editando ? "RESOLVER" : "REPETIR";
        etiquetas[2] = "REGRESAR"; // NUEVO
        for (int i = 0; i < 3; i++){
            al_draw_rectangle(xBoton[i], yBoton, xBoton[i] + ancho, yBoton + alto, color.negro, 4);
            al_draw_text(fuente, color.negro, xBoton[i] + ancho / 2, yBoton + 15, ALLEGRO_ALIGN_CENTRE, etiquetas[i]);
        }

        // la animación se va difuminando en 0.5 segundos
        float a = 1 - (al_get_time() - animacion) / 0.5;
        if (a > 0)
            al_draw_filled_rectangle(0, 0, realWidth, realHeight, al_map_rgba_f(a, a, a, a));

        // NUEVO: salida con fundido, el cuadro blanco se vuelve opaco y se sale del modo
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

        // espera un evento máximo 0.05 s para que la animación avance sola
        ALLEGRO_EVENT evento;
        bool hayEvento = al_wait_for_event_timed(cola, &evento, 0.05);
        while(hayEvento){
            if (evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE){
                al_destroy_event_queue(cola);
                al_destroy_font(fuente);
                al_destroy_display(display);
                exit(0);
            }

            if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && !saliendo){ // ignora clics mientras se desvanece
                int mx = evento.mouse.x;
                int my = evento.mouse.y;

                // clic en un tablero: solo se puede editar antes de resolver
                if (editando){
                    int ci = casillaClic(mx, my, xInicio, y0, lado);
                    if (ci != -1){
                        if (selInicio == -1) 
                            selInicio = ci;  // primera casilla elegida
                        else { // segunda casilla: se intercambian
                            if (ci != selInicio)
                                intercambiarCasillas(inicio, selInicio, ci);

                            selInicio = -1;
                            mensaje = "";
                        }
                    }
                    int cm = casillaClic(mx, my, xMeta, y0, lado);
                    if (cm != -1){
                        if (selMeta == -1) selMeta = cm;
                        else {
                            if (cm != selMeta) 
                                intercambiarCasillas(meta, selMeta, cm);
                            
                            selMeta = -1;
                            mensaje = "";
                        }
                    }
                }

                // clic en alguno de los botones
                for (int i = 0; i < 3; i++){ // NUEVO: ahora son 3 botones
                    if (mx >= xBoton[i] && mx <= xBoton[i] + ancho && my >= yBoton && my <= yBoton + alto){
                        if (i == 2){                            // REGRESAR, empieza el fundido de salida
                            saliendo = true;
                            inicioSalida = al_get_time();
                        } else if (editando && i == 0){         // ALEATORIO: nuevo inicio al azar
                            inicio = meta;
                            inicio.mezclar(60 + rand() % 60);
                            selInicio = selMeta = -1;
                            mensaje = "";
                        } else if (editando && i == 1){         // RESOLVER: calcula la solución con A*
                            camino = solucionador.resolver(inicio, meta);
                            selInicio = selMeta = -1;
                            if (camino.empty()){
                                mensaje = "SIN SOLUCION";       // se queda editando para poder corregir
                            } else {
                                editando = false;               // pasa a reproducir la solución
                                paso = 0;
                                ultimoPaso = al_get_time();
                                mensaje = "";
                            }
                        } else if (!editando && i == 0){        // EDITAR: regresa a los tableros
                            editando = true;
                            mensaje = "";
                        } else if (!editando && i == 1){        // REPETIR: reinicia la animación
                            paso = 0;
                            ultimoPaso = al_get_time();
                        }
                    }
                }
            }
            hayEvento = al_get_next_event(cola, &evento);
        }

        // pasa al siguiente paso cada 1 segundo hasta llegar a la meta
        if (!editando && paso < (int)camino.size() - 1 && al_get_time() - ultimoPaso >= 1){
            paso++;
            ultimoPaso = al_get_time();
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
}

#endif