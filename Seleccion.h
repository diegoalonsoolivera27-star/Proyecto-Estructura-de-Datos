#ifndef SELECCION_H
#define SELECCION_H

#include <string>
#include <cctype>
#include "Modo.h"

// pantalla donde se captura el alias y se elige el nivel
class Seleccion : public Modo {
private:
    string alias;
    int nivelElegido; // 0 = regresar, 1 = fácil, 2 = difícil
    const char *mensaje;
    Boton botones[3];

protected:
    void dibujar() override {
        int centro = anchoPantalla / 2;
        escribir("ESCRIBE TU ALIAS", centro, altoPantalla / 6);
        al_draw_rectangle(centro - 400, altoPantalla / 3 - 20, centro + 400, altoPantalla / 3 + 90, Colores::negro(), 4);
        escribir(alias.c_str(), centro, altoPantalla / 3);
        escribir(mensaje, centro, altoPantalla / 2);
        for (int i = 0; i < 3; i++) botones[i].dibujar(fuente);
    }

    // solo acepta letras y números, máximo 12, así el archivo nunca recibe datos raros
    void manejarTecla(int tecla, int caracter) override {
        if (tecla == ALLEGRO_KEY_BACKSPACE){
            if (!alias.empty()) alias.erase(alias.size() - 1);
        } else if (caracter > 0 && caracter < 128 && isalnum(caracter) && alias.size() < 12){
            alias += (char)toupper(caracter); // en mayúsculas para que "ana" y "ANA" sean el mismo jugador
            mensaje = "";
        }
    }

    void manejarClic(int mx, int my) override {
        for (int i = 0; i < 3; i++){
            if (!botones[i].contiene(mx, my)) continue;
            if (i == 2){
                nivelElegido = 0;
                salir();
            } else if (alias.empty()){
                mensaje = "FALTA EL ALIAS";
            } else {
                nivelElegido = i + 1;
                salir();
            }
        }
    }

public:
    Seleccion(ALLEGRO_DISPLAY *d, int ancho, int alto) : Modo(d, ancho, alto), nivelElegido(0), mensaje("") {
        const char *textos[3] = {"FACIL", "DIFICIL", "REGRESAR"};
        for (int i = 0; i < 3; i++){
            botones[i].colocar(anchoPantalla * (2 * i + 1) / 6 - 220, altoPantalla * 3 / 4, 440, 110);
            botones[i].ponerTexto(textos[i]);
        }
    }

    string obtenerAlias() const { return alias; }
    int obtenerNivel() const { return nivelElegido; }
};

#endif
