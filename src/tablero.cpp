#include "tablero.h"
#include <cmath>
#include <random>
#include <vector>

// Constructor: asigna estado inicial/meta y localiza el espacio vacío (0)
Tablero::Tablero(const Matriz& inicial, const Matriz& meta)
    : estadoActual(inicial), estadoMeta(meta), filaVacio(0), columnaVacio(0) {
    localizarEspacioVacio();
}

// Retorna la configuración meta estándar del 8-puzzle
Tablero::Matriz Tablero::metaPorDefecto() {
    return {{
        {{1, 2, 3}},
        {{4, 5, 6}},
        {{7, 8, 0}}
    }};
}

// Recorre la matriz actual para guardar las coordenadas del espacio vacío (0)
void Tablero::localizarEspacioVacio() {
    for (int fila = 0; fila < TAMANO; ++fila) {
        for (int col = 0; col < TAMANO; ++col) {
            if (estadoActual[fila][col] == 0) {
                filaVacio = fila;
                columnaVacio = col;
                return;
            }
        }
    }
}

// Localiza la posición objetivo de una ficha dentro de estadoMeta
pair<int, int> Tablero::obtenerPosicionMeta(int valor) const {
    for (int fila = 0; fila < TAMANO; ++fila) {
        for (int col = 0; col < TAMANO; ++col) {
            if (estadoMeta[fila][col] == valor) {
                return {fila, col};
            }
        }
    }
    return {0, 0};
}

// Devuelve el valor almacenado en (fila, columna) validando límites
int Tablero::obtenerValor(int fila, int columna) const {
    if (fila < 0 || fila >= TAMANO || columna < 0 || columna >= TAMANO) {
        return -1;
    }
    return estadoActual[fila][columna];
}

// Retorna referencia constante al estado actual
const Tablero::Matriz& Tablero::obtenerEstadoActual() const {
    return estadoActual;
}

// Retorna referencia constante al estado meta
const Tablero::Matriz& Tablero::obtenerEstadoMeta() const {
    return estadoMeta;
}

// Actualiza la configuración meta del tablero
void Tablero::establecerEstadoMeta(const Matriz& nuevaMeta) {
    estadoMeta = nuevaMeta;
}

// Valida que la celda esté dentro de la cuadrícula y sea adyacente ortogonal al 0
bool Tablero::esMovimientoValido(int fila, int columna) const {
    if (fila < 0 || fila >= TAMANO || columna < 0 || columna >= TAMANO) {
        return false;
    }

    if (fila == filaVacio && columna == columnaVacio) {
        return false;
    }

    int diffFila = abs(fila - filaVacio);
    int diffCol = abs(columna - columnaVacio);
    return (diffFila + diffCol) == 1;
}

// Desliza la ficha indicada hacia el espacio vacío si el movimiento es legal
bool Tablero::moverFicha(int fila, int columna) {
    if (!esMovimientoValido(fila, columna)) {
        return false;
    }

    estadoActual[filaVacio][columnaVacio] = estadoActual[fila][columna];
    estadoActual[fila][columna] = 0;
    filaVacio = fila;
    columnaVacio = columna;
    return true;
}

// Comprueba si el tablero actual ya coincide con la meta
bool Tablero::estaResuelto() const {
    return estadoActual == estadoMeta;
}

// Calcula la suma de distancias Manhattan (|Δfila| + |Δcolumna|) de las fichas 1..8
int Tablero::calcularDistanciaManhattan() const {
    int distanciaTotal = 0;

    for (int fila = 0; fila < TAMANO; ++fila) {
        for (int col = 0; col < TAMANO; ++col) {
            int ficha = estadoActual[fila][col];
            if (ficha == 0) {
                continue; // El espacio vacío no se incluye en la heurística
            }

            pair<int, int> posMeta = obtenerPosicionMeta(ficha);
            distanciaTotal += abs(fila - posMeta.first) + abs(col - posMeta.second);
        }
    }

    return distanciaTotal;
}

// Compara si dos tableros tienen el mismo estado actual
bool Tablero::operator==(const Tablero& otro) const {
    return estadoActual == otro.estadoActual;
}

// Baraja el tablero aplicando movimientos legales aleatorios para garantizar solución
void Tablero::generarAleatorioResoluble(int movimientos, const Matriz& base) {
    estadoActual = base;
    localizarEspacioVacio();

    static random_device rd;
    static mt19937 rng(rd());

    // Desplazamientos posibles: arriba, abajo, izquierda y derecha
    const array<pair<int, int>, 4> direcciones = {{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    int ultimaFila = -1;
    int ultimaCol = -1;
    int pasosRealizados = 0;

    while (pasosRealizados < movimientos) {
        vector<pair<int, int>> candidatos;
        candidatos.reserve(4);

        // Busca movimientos legales evitando deshacer inmediatamente el paso anterior
        for (const auto& dir : direcciones) {
            int f = filaVacio + dir.first;
            int c = columnaVacio + dir.second;
            if (esMovimientoValido(f, c) && !(f == ultimaFila && c == ultimaCol)) {
                candidatos.emplace_back(f, c);
            }
        }

        // Si no hubo candidatos alternativos, acepta cualquier movimiento válido
        if (candidatos.empty()) {
            for (const auto& dir : direcciones) {
                int f = filaVacio + dir.first;
                int c = columnaVacio + dir.second;
                if (esMovimientoValido(f, c)) {
                    candidatos.emplace_back(f, c);
                }
            }
        }

        if (candidatos.empty()) {
            break;
        }

        // Selecciona un movimiento al azar y actualiza la posición previa del vacío
        uniform_int_distribution<size_t> dist(0, candidatos.size() - 1);
        const auto& elegido = candidatos[dist(rng)];

        int vacioAnteriorFila = filaVacio;
        int vacioAnteriorCol = columnaVacio;

        if (moverFicha(elegido.first, elegido.second)) {
            ultimaFila = vacioAnteriorFila;
            ultimaCol = vacioAnteriorCol;
            ++pasosRealizados;
        }
    }
}

// Cuenta los pares invertidos (a > b donde a aparece antes que b) ignorando el 0
int Tablero::contarInversiones(const Matriz& matriz) {
    int fichas[TAMANO * TAMANO];
    int cantidad = 0;

    // Aplana la matriz en un arreglo lineal excluyendo el espacio vacío
    for (int fila = 0; fila < TAMANO; ++fila) {
        for (int col = 0; col < TAMANO; ++col) {
            int val = matriz[fila][col];
            if (val != 0) {
                fichas[cantidad++] = val;
            }
        }
    }

    int inversiones = 0;
    for (int i = 0; i < cantidad; ++i) {
        for (int j = i + 1; j < cantidad; ++j) {
            if (fichas[i] > fichas[j]) {
                ++inversiones;
            }
        }
    }

    return inversiones;
}

// En un tablero 3x3 dos estados son alcanzables entre sí si tienen igual paridad de inversiones
bool Tablero::esMetaAlcanzable(const Matriz& inicial, const Matriz& meta) {
    return (contarInversiones(inicial) % 2) == (contarInversiones(meta) % 2);
}

// Evalúa si existe solución posible entre el estado actual y la meta configurada
bool Tablero::tieneSolucionPosible() const {
    return esMetaAlcanzable(estadoActual, estadoMeta);
}