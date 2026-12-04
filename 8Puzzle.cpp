#include <cstdlib>
#include <ctime>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include "Titulo.h"

int main(int, char **){
    // set-up inicial
    srand(time(NULL));
    if (!al_init()) return 1;
    al_install_keyboard();
    al_install_mouse();
    al_init_native_dialog_addon();
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW); // pantalla completa, antes de crear la ventana
    ALLEGRO_DISPLAY *display = al_create_display(800, 600);
    if (!display) return 1;

    // fuentes
    ALLEGRO_FONT *font = al_load_font("Fresco Stamp.ttf", 500, 0);
    ALLEGRO_FONT *font2 = al_load_font("APOLLO.otf", 100, 0);
    if (font && font2)
        titulo(display, al_get_display_width(display), al_get_display_height(display), font, font2);

    if (font) al_destroy_font(font);
    if (font2) al_destroy_font(font2);
    al_destroy_display(display);
    return 0;
}