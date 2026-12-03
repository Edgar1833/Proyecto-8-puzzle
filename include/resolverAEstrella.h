#ifndef RESOLVER_A_ESTRELLA_H
#define RESOLVER_A_ESTRELLA_H

#include "tablero.h"
#include <vector>

/*
Nodo del árbol de búsqueda utilizado por el algoritmo A*.
Guarda el estado del tablero, los costos g(n), h(n), f(n) y el índice del padre.
*/
struct NodoAEstrella {
    Tablero tablero; // Estado del tablero representado por este nodo
    int gCosto;      // Costo real acumulado desde el estado inicial: g(n)
    int hDistancia;  // Estimación heurística (Distancia Manhattan): h(n)
    int fPrioridad;  // Costo total estimado: f(n) = g(n) + h(n)
    int indicePadre; // Índice del nodo padre en el vector de nodos (-1 si es la raíz)

    // Constructor que inicializa el nodo y calcula automáticamente f(n) = g + h
    NodoAEstrella(const Tablero& estado, int g, int h, int padre)
        : tablero(estado), gCosto(g), hDistancia(h), fPrioridad(g + h), indicePadre(padre) {}
};

//Implementa el algoritmo de búsqueda informada A* para resolver el 8-puzzle.
class ResolutorAEstrella {
private:
    int limiteProfundidad;     // Profundidad máxima permitida para controlar el árbol
    int limiteNodosExpandidos; // Cantidad máxima de nodos a expandir antes de detenerse

    // Convierte una matriz 3x3 en un entero único de 9 dígitos para el conjunto de visitados
    int codificarEstado(const Tablero::Matriz& matriz) const;

public:
    // Constructor: configura las cotas de profundidad y expansión de la búsqueda
    explicit ResolutorAEstrella(int maxProfundidad = 30, int maxNodos = 100000);

    // Busca la ruta óptima con A* y guarda la secuencia de estados en trazaSalida
    bool resolver(const Tablero& inicio, std::vector<Tablero>& trazaSalida) const;

    // Calcula el siguiente movimiento óptimo a partir del estado actual (sugerencia manual)
    bool sugerirSiguientePaso(const Tablero& actual, Tablero& siguienteTablero) const;
};

#endif