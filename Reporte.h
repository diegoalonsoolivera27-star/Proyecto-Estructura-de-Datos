#ifndef REPORTE_H
#define REPORTE_H

#include <string>
#include "Modo.h"
#include "Puntuaciones.h"

// muestra los jugadores ordenados de mayor a menor puntuación, 8 por página
class ModoReporte : public Modo {
private:
    static const int POR_PAGINA = 8;
    vector<Registro> lista;
    int pagina;
    Boton botones[3];

    // número de páginas (mínimo 1)
    int totalPaginas() const { return lista.empty() ? 1 : ((int)lista.size() + POR_PAGINA - 1) / POR_PAGINA; }

protected:
    void dibujar() override {
        int w = anchoPantalla;
        int fila = altoPantalla / 14;
        string titulo = "PUNTUACIONES " + to_string(pagina + 1) + " DE " + to_string(totalPaginas());
        escribir(titulo.c_str(), w / 2, 40);
        escribir("JUGADOR", w * 3 / 10, fila * 2);
        escribir("PUNTOS", w * 6 / 10, fila * 2);
        escribir("FECHA", w * 8 / 10, fila * 2);
        al_draw_line(w / 10, fila * 3 - 5, w * 9 / 10, fila * 3 - 5, Colores::negro(), 4);

        if (lista.empty()) escribir("AUN NO HAY PUNTUACIONES", w / 2, fila * 5);
        for (int i = 0; i < POR_PAGINA && pagina * POR_PAGINA + i < (int)lista.size(); i++){
            int n = pagina * POR_PAGINA + i;
            int y = fila * (3 + i);
            escribir(to_string(n + 1).c_str(), w * 12 / 100, y);
            escribir(lista[n].alias.c_str(), w * 3 / 10, y);
            escribir(to_string(lista[n].puntos).c_str(), w * 6 / 10, y);
            escribir(lista[n].fecha.c_str(), w * 8 / 10, y);
        }
        for (int i = 0; i < 3; i++) botones[i].dibujar(fuente);
    }

    void manejarClic(int mx, int my) override {
        if (botones[0].contiene(mx, my) && pagina > 0) pagina--;
        else if (botones[1].contiene(mx, my) && pagina < totalPaginas() - 1) pagina++;
        else if (botones[2].contiene(mx, my)) salir();
    }

public:
    ModoReporte(ALLEGRO_DISPLAY *d, int ancho, int alto) : Modo(d, ancho, alto), pagina(0) {
        lista = GestorPuntuaciones().obtenerReporte();
        const char *textos[3] = {"ANTERIOR", "SIGUIENTE", "REGRESAR"};
        for (int i = 0; i < 3; i++){
            botones[i].colocar(anchoPantalla * (2 * i + 1) / 6 - 220, altoPantalla - 150, 440, 100);
            botones[i].ponerTexto(textos[i]);
        }
    }
};

#endif
