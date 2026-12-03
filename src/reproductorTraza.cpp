#include "reproductorTraza.h"

// Constructor: inicializa el cursor en 0 y asegura un intervalo mínimo de 0.05s
ReproductorTraza::ReproductorTraza(float intervaloPaso)
    : indiceActual(0),
      reproduciendoAutomatico(false),
      intervaloSegundos(intervaloPaso > 0.05f ? intervaloPaso : 0.05f),
      tiempoAcumulado(0.0f) {}

// Reemplaza la traza almacenada y regresa al paso inicial en pausa
void ReproductorTraza::cargarTraza(const vector<Tablero>& nuevaTraza) {
    traza = nuevaTraza;
    indiceActual = 0;
    tiempoAcumulado = 0.0f;
    reproduciendoAutomatico = false;
}

// Limpia la traza y reinicia todos los contadores
void ReproductorTraza::limpiar() {
    traza.clear();
    indiceActual = 0;
    tiempoAcumulado = 0.0f;
    reproduciendoAutomatico = false;
}

// Verifica si hay estados cargados para reproducir
bool ReproductorTraza::tieneTraza() const {
    return !traza.empty();
}

// Activa o pausa la animación; si ya estaba al final, reinicia desde el paso 0
void ReproductorTraza::establecerReproduccionAutomatica(bool activo) {
    reproduciendoAutomatico = activo;
    tiempoAcumulado = 0.0f;
    if (reproduciendoAutomatico && estaEnElFinal() && traza.size() > 1) {
        indiceActual = 0;
    }
}

// Consulta si la animación automática está en marcha
bool ReproductorTraza::estaReproduciendoAutomatico() const {
    return reproduciendoAutomatico;
}

// Modifica el tiempo entre pasos respetando el mínimo permitido
void ReproductorTraza::establecerIntervalo(float segundos) {
    intervaloSegundos = segundos > 0.05f ? segundos : 0.05f;
}

// Incrementa el índice en 1 si no se alcanzó el último estado
bool ReproductorTraza::avanzarPaso() {
    if (traza.empty() || indiceActual + 1 >= traza.size()) {
        return false;
    }
    ++indiceActual;
    return true;
}

// Decrementa el índice en 1 si no está en el primer estado
bool ReproductorTraza::retrocederPaso() {
    if (traza.empty() || indiceActual == 0) {
        return false;
    }
    --indiceActual;
    return true;
}

// Coloca la reproducción nuevamente en el paso inicial
void ReproductorTraza::reiniciarAlInicio() {
    indiceActual = 0;
    tiempoAcumulado = 0.0f;
}

// Acumula el tiempo delta y avanza pasos automáticamente cuando corresponde
void ReproductorTraza::actualizar(float deltaSegundos) {
    if (!reproduciendoAutomatico || traza.empty()) {
        return;
    }

    if (estaEnElFinal()) {
        reproduciendoAutomatico = false;
        return;
    }

    tiempoAcumulado += deltaSegundos;
    while (tiempoAcumulado >= intervaloSegundos && !estaEnElFinal()) {
        tiempoAcumulado -= intervaloSegundos;
        ++indiceActual;
    }

    if (estaEnElFinal()) {
        reproduciendoAutomatico = false;
        tiempoAcumulado = 0.0f;
    }
}

// Devuelve el tablero en el índice actual
const Tablero& ReproductorTraza::obtenerTableroActual() const {
    return traza[indiceActual];
}

// Devuelve el índice actual de la traza
size_t ReproductorTraza::obtenerIndiceActual() const {
    return indiceActual;
}

// Devuelve el total de estados en la traza
size_t ReproductorTraza::obtenerTotalPasos() const {
    return traza.size();
}

// Comprueba si el cursor llegó al último elemento de la traza
bool ReproductorTraza::estaEnElFinal() const {
    return traza.empty() || (indiceActual + 1 >= traza.size());
}