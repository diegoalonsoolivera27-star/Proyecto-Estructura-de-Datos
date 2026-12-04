#ifndef BOTON_H
#define BOTON_H

#include <string>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
using namespace std;

// colores del juego, agrupados en una estructura para no usar variables globales
struct Colores {
    static ALLEGRO_COLOR negro(){ return al_map_rgb(0, 0, 0); }
    static ALLEGRO_COLOR blanco(){ return al_map_rgb(255, 255, 255); }
    static ALLEGRO_COLOR gris(){ return al_map_rgb(235, 235, 235); }
    static ALLEGRO_COLOR azul(){ return al_map_rgb(190, 220, 255); }
};

// un botón rectangular con texto centrado
class Boton {
    private:
        int x, y, ancho, alto;
        string texto;

    public:
        Boton() : x(0), y(0), ancho(0), alto(0) {}

        // coloca el botón con su esquina superior izquierda en (nx, ny)
        void colocar(int nx, int ny, int nAncho, int nAlto){ 
            x = nx; y = ny; ancho = nAncho; alto = nAlto; 
        }

        // cambia el texto que muestra
        void ponerTexto(const string &nuevo){ texto = nuevo; }

        // dibuja el marco y el texto
        void dibujar(ALLEGRO_FONT *fuente) const {
            al_draw_rectangle(x, y, x + ancho, y + alto, Colores::negro(), 4);
            al_draw_text(fuente, Colores::negro(), x + ancho / 2, y + alto / 2 - al_get_font_line_height(fuente) / 2,
                        ALLEGRO_ALIGN_CENTRE, texto.c_str()); // texto.c_str() hace que el string sea compatible con la función
        }

        // true si el punto (mx, my) está dentro del botón
        bool contiene(int mx, int my) const{ 
            return mx >= x && mx <= x + ancho && my >= y && my <= y + alto; 
        }
};

#endif
