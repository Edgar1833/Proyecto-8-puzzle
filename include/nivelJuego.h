#ifndef NIVEL_JUEGO_H
#define NIVEL_JUEGO_H

#include <string>

using namespace std;

/*
Clase base abstracta para los niveles del modo manual.
Aplica abstracción, herencia y polimorfismo para manejar reglas de tiempo y puntaje.
*/
class NivelJuego {
protected:
    string nombreNivel; // Nombre descriptivo del nivel

public:
    // Constructor base que asigna el nombre del nivel
    explicit NivelJuego(const string& nombre);

    // Destructor virtual para liberar correctamente clases derivadas desde puntero base
    virtual ~NivelJuego() = default;

    // Reinicia el estado interno del nivel al iniciar una partida nueva
    virtual void reiniciar() = 0;

    // Actualiza el estado del nivel (como el temporizador) cada fotograma
    virtual void actualizar(float dt) = 0;

    // Indica si el nivel cuenta con límite de tiempo
    virtual bool tieneLimiteTiempo() const = 0;

    // Indica si el tiempo límite se agotó
    virtual bool estaTiempoAgotado() const = 0;

    // Indica si el tiempo restante está en umbral crítico para alerta visual
    virtual bool esTiempoCritico() const = 0;

    // Calcula la puntuación final con base en los movimientos (y tiempo, si aplica)
    virtual int calcularPuntaje(int movimientos) const = 0;

    // Devuelve la cadena de estado del nivel para mostrar en pantalla
    virtual string obtenerTextoEstado() const = 0;

    // Retorna el nombre del nivel
    const string& obtenerNombre() const;
};

//Nivel 1 (hereda de NivelJuego): partida libre sin límite de tiempo.
class NivelLibre : public NivelJuego {
public:
    // Constructor del nivel libre
    NivelLibre();

    void reiniciar() override;
    void actualizar(float dt) override;
    bool tieneLimiteTiempo() const override;
    bool estaTiempoAgotado() const override;
    bool esTiempoCritico() const override;
    int calcularPuntaje(int movimientos) const override;
    string obtenerTextoEstado() const override;
};

//Nivel 2 (hereda de NivelJuego): partida contrarreloj con límite de tiempo y bonificación.
class NivelContrarreloj : public NivelJuego {
private:
    float tiempoLimite;   // Tiempo máximo asignado al nivel en segundos
    float tiempoRestante; // Tiempo disponible restante en la partida actual

public:
    // Constructor: configura el límite de segundos del nivel contrarreloj
    explicit NivelContrarreloj(float limiteSegundos = 90.0f);

    void reiniciar() override;
    void actualizar(float dt) override;
    bool tieneLimiteTiempo() const override;
    bool estaTiempoAgotado() const override;
    bool esTiempoCritico() const override;
    int calcularPuntaje(int movimientos) const override;
    string obtenerTextoEstado() const override;
};

#endif