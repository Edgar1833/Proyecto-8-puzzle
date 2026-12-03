#include "nivelJuego.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

// --- Implementación de la clase base NivelJuego ---

// Constructor base que almacena el nombre descriptivo del nivel
NivelJuego::NivelJuego(const std::string& nombre)
    : nombreNivel(nombre) {}

// Devuelve el nombre del nivel
const std::string& NivelJuego::obtenerNombre() const {
    return nombreNivel;
}

// --- Implementación de NivelLibre (Nivel 1) ---

// Constructor del nivel sin límite de tiempo
NivelLibre::NivelLibre()
    : NivelJuego("Nivel 1: Sin limite de tiempo") {}

// No requiere reiniciar temporizador
void NivelLibre::reiniciar() {
}

// No descuenta tiempo en cada fotograma
void NivelLibre::actualizar(float /*dt*/) {
}

// Indica que este nivel no tiene límite de tiempo
bool NivelLibre::tieneLimiteTiempo() const {
    return false;
}

// Nunca se agota el tiempo en modo libre
bool NivelLibre::estaTiempoAgotado() const {
    return false;
}

// Nunca entra en estado de tiempo crítico
bool NivelLibre::esTiempoCritico() const {
    return false;
}

// Calcula el puntaje únicamente en función de la cantidad de movimientos realizados
int NivelLibre::calcularPuntaje(int movimientos) const {
    return std::max(50, 600 - movimientos * 6);
}

// Retorna el texto informativo del nivel libre
std::string NivelLibre::obtenerTextoEstado() const {
    return nombreNivel;
}

// --- Implementación de NivelContrarreloj (Nivel 2) ---

// Constructor que inicializa el tiempo límite y el contador restante
NivelContrarreloj::NivelContrarreloj(float limiteSegundos)
    : NivelJuego("Nivel 2: Contrarreloj"),
      tiempoLimite(limiteSegundos),
      tiempoRestante(limiteSegundos) {}

// Restablece el reloj regresivo al límite original
void NivelContrarreloj::reiniciar() {
    tiempoRestante = tiempoLimite;
}

// Descuenta el tiempo transcurrido evitando valores negativos
void NivelContrarreloj::actualizar(float dt) {
    tiempoRestante -= dt;
    if (tiempoRestante < 0.0f) {
        tiempoRestante = 0.0f;
    }
}

// Indica que este nivel sí cuenta con límite de tiempo
bool NivelContrarreloj::tieneLimiteTiempo() const {
    return true;
}

// Retorna true cuando el temporizador llegó a cero
bool NivelContrarreloj::estaTiempoAgotado() const {
    return tiempoRestante <= 0.0f;
}

// Retorna true cuando quedan 15 segundos o menos
bool NivelContrarreloj::esTiempoCritico() const {
    return tiempoRestante <= 15.0f;
}

// Calcula el puntaje sumando base por movimientos, bono de nivel y bono por tiempo restante
int NivelContrarreloj::calcularPuntaje(int movimientos) const {
    int baseMovimientos = std::max(50, 600 - movimientos * 6);
    int bonoNivel = 150;
    int bonoTiempo = static_cast<int>(tiempoRestante * 3.0f);
    return baseMovimientos + bonoNivel + bonoTiempo;
}

// Formatea el tiempo restante con un decimal para mostrarlo en pantalla
std::string NivelContrarreloj::obtenerTextoEstado() const {
    std::ostringstream oss;
    oss << "Tiempo: " << std::fixed << std::setprecision(1) << tiempoRestante << " s";
    return oss.str();
}