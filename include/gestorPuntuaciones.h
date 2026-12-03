#ifndef GESTOR_PUNTUACIONES_H
#define GESTOR_PUNTUACIONES_H

#include <string>
#include <vector>

using namespace std;

//Estructura que representa una entrada individual en el ranking de puntuaciones.
struct RegistroPuntuacion {
    string alias;   // Nombre o alias ingresado por el jugador
    int puntuacion; // Puntos obtenidos al completar la partida
    string fecha;   // Fecha y hora del registro (YYYY-MM-DD HH:MM)
};

/**
 * @brief Gestiona la carga, registro, ordenamiento y guardado de puntuaciones en archivo de texto.
 */
class GestorPuntuaciones {
private:
    string rutaArchivo;                  // Ruta del archivo de texto donde se guardan los puntajes
    vector<RegistroPuntuacion> registros; // Lista en memoria de registros ordenados

    // Obtiene la fecha y hora local del sistema en formato YYYY-MM-DD HH:MM
    string obtenerFechaActual() const;

    // Ordena los registros de mayor a menor puntuación (desempate alfabético por alias)
    void ordenarDescendente();

    // Limpia espacios extremos y reemplaza el separador '|' del alias para evitar errores de formato
    string sanitizarAlias(const string& alias) const;

public:
    // Constructor: establece la ruta del archivo de puntuaciones
    explicit GestorPuntuaciones(const string& ruta = "data/puntuaciones.txt");

    // Carga los registros desde el archivo en disco y los ordena
    bool cargar();

    // Sobrescribe el archivo en disco con los registros actuales en memoria
    bool guardar() const;

    // Agrega una nueva puntuación al ranking (permitiendo repetir alias) y guarda en disco
    bool registrarPuntuacion(const string& alias, int puntosGanados);

    // Devuelve la lista de puntuaciones ordenada de mayor a menor
    const vector<RegistroPuntuacion>& obtenerRankingOrdenado() const;
};

#endif