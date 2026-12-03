#include "juego.h"

/*
Punto de entrada de la aplicación.
Instancia el controlador principal del juego y arranca el ciclo gráfico.
*/
int main() {
    Juego juego(800, 620);
    juego.ejecutar();
    return 0;
}