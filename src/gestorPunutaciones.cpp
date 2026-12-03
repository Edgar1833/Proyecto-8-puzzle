#include "gestorPuntuaciones.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace fs = filesystem;

// Constructor: asigna la ruta del archivo de texto para el ranking
GestorPuntuaciones::GestorPuntuaciones(const string& ruta)
    : rutaArchivo(ruta) {}

// Obtiene la fecha y hora local formateada como YYYY-MM-DD HH:MM
string GestorPuntuaciones::obtenerFechaActual() const {
    auto ahora = chrono::system_clock::now();
    time_t tiempoActual = chrono::system_clock::to_time_t(ahora);
    tm tiempoLocal{};

#if defined(_WIN32)
    localtime_s(&tiempoLocal, &tiempoActual);
#else
    localtime_r(&tiempoActual, &tiempoLocal);
#endif

    ostringstream oss;
    oss << put_time(&tiempoLocal, "%Y-%m-%d %H:%M");
    return oss.str();
}

// Sanitiza el alias reemplazando '|' por '_' y recortando espacios al inicio y final
string GestorPuntuaciones::sanitizarAlias(const string& alias) const {
    string limpio = alias;
    replace(limpio.begin(), limpio.end(), '|', '_');

    size_t inicio = 0;
    while (inicio < limpio.size() && isspace(static_cast<unsigned char>(limpio[inicio]))) {
        ++inicio;
    }

    size_t fin = limpio.size();
    while (fin > inicio && isspace(static_cast<unsigned char>(limpio[fin - 1]))) {
        --fin;
    }

    return limpio.substr(inicio, fin - inicio);
}

// Ordena la lista de puntuaciones de mayor a menor puntaje
void GestorPuntuaciones::ordenarDescendente() {
    sort(registros.begin(), registros.end(),
         [](const RegistroPuntuacion& a, const RegistroPuntuacion& b) {
             if (a.puntuacion != b.puntuacion) {
                 return a.puntuacion > b.puntuacion;
             }
             return a.alias < b.alias;
         });
}

// Lee los registros desde disco validando formato para evitar errores de ejecución
bool GestorPuntuaciones::cargar() {
    registros.clear();

    // Si todavía no existe el archivo, inicia con lista vacía sin marcar fallo
    if (!fs::exists(rutaArchivo)) {
        return true;
    }

    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        // Busca los dos separadores '|' del formato alias|puntuacion|fecha
        size_t primerSep = linea.find('|');
        size_t segundoSep = (primerSep == string::npos)
                                ? string::npos
                                : linea.find('|', primerSep + 1);

        if (primerSep == string::npos || segundoSep == string::npos) {
            continue;
        }

        string alias = linea.substr(0, primerSep);
        string puntosStr = linea.substr(primerSep + 1, segundoSep - primerSep - 1);
        string fecha = linea.substr(segundoSep + 1);

        if (alias.empty() || puntosStr.empty()) {
            continue;
        }

        // Convierte los puntos a entero protegiendo contra líneas corruptas
        int puntos = 0;
        try {
            size_t posParsed = 0;
            puntos = stoi(puntosStr, &posParsed);
            if (posParsed != puntosStr.size() || puntos < 0) {
                continue;
            }
        } catch (...) {
            continue;
        }

        registros.push_back(RegistroPuntuacion{alias, puntos, fecha});
    }

    ordenarDescendente();
    return true;
}

// Crea la carpeta destino si no existe y guarda todos los registros en el archivo
bool GestorPuntuaciones::guardar() const {
    fs::path ruta(rutaArchivo);
    if (ruta.has_parent_path() && !ruta.parent_path().empty()) {
        error_code ec;
        fs::create_directories(ruta.parent_path(), ec);
    }

    ofstream archivo(rutaArchivo, ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }

    for (const auto& reg : registros) {
        archivo << reg.alias << '|' << reg.puntuacion << '|' << reg.fecha << '\n';
    }

    return archivo.good();
}

// Registra un nuevo puntaje (sin sobrescribir entradas previas del mismo jugador) y guarda
bool GestorPuntuaciones::registrarPuntuacion(const string& alias, int puntosGanados) {
    if (puntosGanados <= 0) {
        return false;
    }

    string aliasLimpio = sanitizarAlias(alias);
    if (aliasLimpio.empty()) {
        aliasLimpio = "Jugador";
    }

    registros.push_back(RegistroPuntuacion{aliasLimpio, puntosGanados, obtenerFechaActual()});
    ordenarDescendente();
    return guardar();
}

// Devuelve la referencia constante al ranking ya ordenado
const vector<RegistroPuntuacion>& GestorPuntuaciones::obtenerRankingOrdenado() const {
    return registros;
}