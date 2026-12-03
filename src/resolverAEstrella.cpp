#include "resolverAEstrella.h"
#include <algorithm>
#include <array>
#include <queue>
#include <unordered_set>

namespace {
    /*
    Comparador para la cola de prioridad de A*.
    Prioriza el nodo con menor f(n) y desempata por menor heurística h(n).
    */
    struct ComparadorIndiceMenorF {
        const vector<NodoAEstrella>& nodos;

        explicit ComparadorIndiceMenorF(const vector<NodoAEstrella>& refNodos)
            : nodos(refNodos) {}

        bool operator()(int idxA, int idxB) const {
            const NodoAEstrella& a = nodos[idxA];
            const NodoAEstrella& b = nodos[idxB];
            if (a.fPrioridad != b.fPrioridad) {
                return a.fPrioridad > b.fPrioridad;
            }
            return a.hDistancia > b.hDistancia;
        }
    };
}

// Constructor: guarda los límites máximos de profundidad y nodos a expandir
ResolutorAEstrella::ResolutorAEstrella(int maxProfundidad, int maxNodos)
    : limiteProfundidad(maxProfundidad), limiteNodosExpandidos(maxNodos) {}

// Codifica la cuadrícula 3x3 en un número entero de 9 dígitos para búsquedas rápidas en hash set
int ResolutorAEstrella::codificarEstado(const Tablero::Matriz& matriz) const {
    int clave = 0;
    for (int fila = 0; fila < Tablero::TAMANO; ++fila) {
        for (int col = 0; col < Tablero::TAMANO; ++col) {
            clave = clave * 10 + matriz[fila][col];
        }
    }
    return clave;
}

// Ejecuta el algoritmo A* usando cola de prioridad y Distancia Manhattan
bool ResolutorAEstrella::resolver(const Tablero& inicio, vector<Tablero>& trazaSalida) const {
    trazaSalida.clear();

    // Descarta de inmediato configuraciones matemáticamente imposibles
    if (!inicio.tieneSolucionPosible()) {
        return false;
    }

    // Caso base: el tablero ya se encuentra en el estado meta
    if (inicio.estaResuelto()) {
        trazaSalida.push_back(inicio);
        return true;
    }

    // Estructuras de datos principales: vector de nodos, cola de prioridad y conjunto cerrado
    vector<NodoAEstrella> todosLosNodos;
    todosLosNodos.reserve(1024);

    ComparadorIndiceMenorF comparador(todosLosNodos);
    priority_queue<int, vector<int>, ComparadorIndiceMenorF> frontera(comparador);
    unordered_set<int> visitados;

    // Inserta el nodo raíz en la frontera
    todosLosNodos.emplace_back(inicio, 0, inicio.calcularDistanciaManhattan(), -1);
    frontera.push(0);

    const array<pair<int, int>, 4> direcciones = {{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    int nodosExpandidos = 0;

    // Ciclo principal de selección y expansión de A*
    while (!frontera.empty()) {
        int indiceActual = frontera.top();
        frontera.pop();

        const NodoAEstrella& nodoActual = todosLosNodos[indiceActual];
        int claveActual = codificarEstado(nodoActual.tablero.obtenerEstadoActual());

        // Omite el estado si ya fue expandido previamente
        if (visitados.count(claveActual) > 0) {
            continue;
        }
        visitados.insert(claveActual);

        // Si se alcanzó la meta, reconstruye la traza recorriendo los índices padre hacia atrás
        if (nodoActual.tablero.estaResuelto()) {
            vector<Tablero> reversa;
            int idx = indiceActual;
            while (idx != -1) {
                reversa.push_back(todosLosNodos[idx].tablero);
                idx = todosLosNodos[idx].indicePadre;
            }
            reverse(reversa.begin(), reversa.end());
            trazaSalida = move(reversa);
            return true;
        }

        // Controla la altura del árbol y el total de expansiones
        if (nodoActual.gCosto >= limiteProfundidad) {
            continue;
        }

        ++nodosExpandidos;
        if (nodosExpandidos >= limiteNodosExpandidos) {
            break;
        }

        const Tablero::Matriz& matrizActual = nodoActual.tablero.obtenerEstadoActual();

        // Encuentra la posición del espacio vacío (0) para generar movimientos legales
        int filaCero = 0;
        int colCero = 0;
        for (int f = 0; f < Tablero::TAMANO; ++f) {
            for (int c = 0; c < Tablero::TAMANO; ++c) {
                if (matrizActual[f][c] == 0) {
                    filaCero = f;
                    colCero = c;
                }
            }
        }

        // Genera sucesores válidos en las 4 direcciones ortogonales
        for (const auto& dir : direcciones) {
            int fVecina = filaCero + dir.first;
            int cVecina = colCero + dir.second;

            Tablero sucesor = nodoActual.tablero;
            if (sucesor.moverFicha(fVecina, cVecina)) {
                int claveSucesor = codificarEstado(sucesor.obtenerEstadoActual());
                if (visitados.count(claveSucesor) == 0) {
                    int nuevoG = nodoActual.gCosto + 1;
                    int nuevoH = sucesor.calcularDistanciaManhattan();
                    int nuevoIndice = static_cast<int>(todosLosNodos.size());
                    todosLosNodos.emplace_back(sucesor, nuevoG, nuevoH, indiceActual);
                    frontera.push(nuevoIndice);
                }
            }
        }
    }

    return false;
}

// Resuelve desde el estado actual y devuelve únicamente el primer paso recomendado
bool ResolutorAEstrella::sugerirSiguientePaso(const Tablero& actual, Tablero& siguienteTablero) const {
    vector<Tablero> traza;
    if (!resolver(actual, traza) || traza.size() < 2) {
        return false;
    }
    siguienteTablero = traza[1];
    return true;
}