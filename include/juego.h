#ifndef JUEGO_H
#define JUEGO_H

#include "gestorPuntuaciones.h"
#include "nivelJuego.h"
#include "reproductorTraza.h"
#include "resolverAEstrella.h"
#include "tablero.h"
#include <memory>
#include <raylib.h>
#include <string>
#include <utility>

//Pantallas o vistas disponibles en la aplicación.
enum class Pantalla {
    MENU_PRINCIPAL,
    MODO_MANUAL,
    MODO_INTELIGENTE,
    CONFIGURAR_INTELIGENTE,
    RANKING
};

//Indica qué tablero está siendo editado en la pantalla de personalización.
enum class ObjetivoEdicion {
    NINGUNO,
    INICIO,
    META
};

//Controlador principal de la interfaz gráfica con Raylib y la lógica general del juego.
class Juego {
private:
    const int anchoVentana; // Ancho de la ventana gráfica en píxeles
    const int altoVentana;  // Alto de la ventana gráfica en píxeles

    Pantalla pantallaActual;                 // Pantalla activa actualmente
    std::unique_ptr<NivelJuego> nivelActual; // Puntero polimórfico al nivel activo en modo manual

    Tablero tableroManual;                 // Tablero utilizado durante el modo manual
    ResolutorAEstrella resolutor;          // Motor de búsqueda A*
    ReproductorTraza reproductor;          // Controlador de animación/paso a paso
    GestorPuntuaciones gestorPuntuaciones; // Administrador del archivo de puntuaciones

    // Variables de estado del modo manual y registro de puntaje
    int movimientosRealizados;
    bool partidaTerminada;
    bool ganoPartida;
    bool pidiendoAlias;
    bool puntuacionGuardada;
    int puntosPendientes;
    string mensajeEstado;
    string aliasJugador;

    // Variables de estado del modo inteligente y su personalización
    Tablero::Matriz matrizInicioInteligente;
    Tablero::Matriz matrizMetaInteligente;
    ObjetivoEdicion objetivoSeleccionado;
    pair<int, int> celdaSeleccionadaEdicion;
    bool trazaCalculada;

    // Lógica y renderizado del menú principal
    void actualizarMenu();
    void dibujarMenu() const;

    // Inicialización, lógica, captura de nombre y renderizado del modo manual
    void iniciarModoManual(std::unique_ptr<NivelJuego> nuevoNivel);
    void reiniciarPartidaManual();
    void actualizarModoManual(float dt);
    void actualizarCapturaAlias();
    void dibujarModoManual() const;

    // Inicialización, lógica, renderizado y recálculo del modo inteligente
    void iniciarModoInteligente();
    void actualizarModoInteligente(float dt);
    void dibujarModoInteligente() const;
    void intercambiarCasillas(Tablero::Matriz& matriz, pair<int, int> a, pair<int, int> b) const;
    void recalcularTrazaInteligente();

    // Renderizado de la pantalla de ranking
    void dibujarRanking() const;

    // Utilidades gráficas para dibujar tableros, detectar clics en celdas y pintar botones
    void dibujarTablero(const Tablero::Matriz& matriz,
                        float origenX,
                        float origenY,
                        float tamanoCelda,
                        pair<int, int> resaltada = {-1, -1}) const;
    pair<int, int> obtenerCeldaEnPosicion(Vector2 pos, float origenX, float origenY, float tamanoCelda) const;
    bool dibujarBoton(Rectangle rect, const char* texto, Color colorBase) const;

    // Agrupa los rectángulos de los botones del menú principal
    struct BotonesMenu {
        Rectangle manualNivel1;
        Rectangle manualNivel2;
        Rectangle inteligente;
        Rectangle ranking;
        Rectangle salir;
    };

    // Calcula las coordenadas centradas de los botones del menú
    BotonesMenu obtenerBotonesMenu() const;

    // Verifica si una matriz 3x3 contiene números repetidos o fuera del rango 0..8
    bool tieneBloquesRepetidos(const Tablero::Matriz& matriz) const;

    // Lógica y renderizado de la pantalla para personalizar mezcla inicial y meta
    void actualizarConfigurarInteligente();
    void dibujarConfigurarInteligente() const;

public:
    // Constructor: configura dimensiones de ventana y carga puntuaciones guardadas
    Juego(int ancho = 920, int alto = 660);

    // Abre la ventana de Raylib y ejecuta el bucle principal hasta cerrar el programa
    void ejecutar();
};

#endif