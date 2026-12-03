#ifndef REPRODUCTOR_TRAZA_H
#define REPRODUCTOR_TRAZA_H

#include "tablero.h"
#include <vector>

// Administra la reproducción paso a paso o automática de la solución generada por A*.
class ReproductorTraza {
private:
    vector<Tablero> traza;        // Secuencia ordenada de tableros desde el inicio hasta la meta
    size_t indiceActual;          // Posición del paso mostrado actualmente
    bool reproduciendoAutomatico; // Bandera que indica si la animación corre de corrido
    float intervaloSegundos;      // Tiempo entre pasos durante la reproducción automática
    float tiempoAcumulado;        // Acumulador de tiempo transcurrido entre cuadros

public:
    // Constructor: define el intervalo de tiempo por defecto entre pasos
    explicit ReproductorTraza(float intervaloPaso = 0.40f);

    // Carga una nueva traza de solución y reinicia el cursor al paso inicial
    void cargarTraza(const vector<Tablero>& nuevaTraza);

    // Vacía la traza actual y detiene cualquier animación en curso
    void limpiar();

    // Indica si existe una traza cargada con al menos un estado
    bool tieneTraza() const;

    // Activa o pausa la animación automática de corrido
    void establecerReproduccionAutomatica(bool activo);

    // Devuelve true si la reproducción automática está activa
    bool estaReproduciendoAutomatico() const;

    // Ajusta el intervalo de tiempo entre pasos (mínimo 0.05 segundos)
    void establecerIntervalo(float segundos);

    // Avanza manualmente un paso en la traza si no se ha llegado al final
    bool avanzarPaso();

    // Retrocede manualmente un paso en la traza si no está en el inicio
    bool retrocederPaso();

    // Devuelve el cursor al estado inicial (índice 0)
    void reiniciarAlInicio();

    // Actualiza el temporizador interno para avanzar pasos en modo automático
    void actualizar(float deltaSegundos);

    // Retorna el tablero correspondiente al paso actual
    const Tablero& obtenerTableroActual() const;

    // Retorna el índice del paso actual
    size_t obtenerIndiceActual() const;

    // Retorna la cantidad total de estados almacenados en la traza
    size_t obtenerTotalPasos() const;

    // Indica si la reproducción ya llegó al último estado de la traza
    bool estaEnElFinal() const;
};

#endif