#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <utility>

using namespace std;

/*
Representa el tablero 3x3 del juego 8-puzzle.
Almacena el estado actual, el estado meta y la posición del espacio vacío (0).
*/
class Tablero {
public:
    static constexpr int TAMANO = 3;
    using Matriz = array<array<int, TAMANO>, TAMANO>;

private:
    Matriz estadoActual; // Configuración actual de fichas en la cuadrícula 3x3
    Matriz estadoMeta;   // Configuración objetivo que se busca alcanzar
    int filaVacio;       // Fila donde se encuentra actualmente el 0 (espacio vacío)
    int columnaVacio;    // Columna donde se encuentra actualmente el 0

    // Busca el valor 0 en estadoActual y actualiza filaVacio y columnaVacio
    void localizarEspacioVacio();

    // Devuelve las coordenadas {fila, columna} donde debería ir 'valor' en estadoMeta
    pair<int, int> obtenerPosicionMeta(int valor) const;

public:
    // Constructor: inicializa el tablero con un estado de partida y una meta
    explicit Tablero(const Matriz& inicial, const Matriz& meta = metaPorDefecto());

    // Devuelve la configuración meta estándar (1 al 8 en orden con 0 al final)
    static Matriz metaPorDefecto();

    // Retorna el valor de la ficha en (fila, columna), o -1 si está fuera de rango
    int obtenerValor(int fila, int columna) const;

    // Retorna la matriz 3x3 del estado actual del tablero
    const Matriz& obtenerEstadoActual() const;

    // Retorna la matriz 3x3 del estado meta configurado
    const Matriz& obtenerEstadoMeta() const;

    // Cambia el estado objetivo que el tablero usará como referencia
    void establecerEstadoMeta(const Matriz& nuevaMeta);

    // Verifica si la ficha en (fila, columna) es adyacente al espacio vacío
    bool esMovimientoValido(int fila, int columna) const;

    // Intercambia la ficha en (fila, columna) con el espacio vacío si el movimiento es legal
    bool moverFicha(int fila, int columna);

    // Comprueba si el estado actual coincide exactamente con el estado meta
    bool estaResuelto() const;

    // Calcula la heurística h(n) sumando la Distancia Manhattan de todas las fichas (1..8)
    int calcularDistanciaManhattan() const;

    // Sobrecarga de igualdad: compara dos tableros según su estado actual
    bool operator==(const Tablero& otro) const;

    // Genera un tablero revuelto resoluble aplicando movimientos legales aleatorios desde 'base'
    void generarAleatorioResoluble(int movimientos = 35, const Matriz& base = metaPorDefecto());

    // Cuenta el número de inversiones de una matriz 3x3 ignorando el espacio vacío (0)
    static int contarInversiones(const Matriz& matriz);

    // Verifica si 'meta' es alcanzable desde 'inicial' comparando la paridad de inversiones
    static bool esMetaAlcanzable(const Matriz& inicial, const Matriz& meta);

    // Indica si el estadoMeta actual es alcanzable desde estadoActual
    bool tieneSolucionPosible() const;
};

#endif