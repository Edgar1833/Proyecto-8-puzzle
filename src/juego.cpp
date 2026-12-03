#include "juego.h"
#include <algorithm>
#include <random>

// Constructor: inicializa la ventana, el nivel por defecto, el motor A* y carga el ranking
Juego::Juego(int ancho, int alto)
    : anchoVentana(ancho),
      altoVentana(alto),
      pantallaActual(Pantalla::MENU_PRINCIPAL),
      nivelActual(std::make_unique<NivelLibre>()),
      tableroManual(Tablero::metaPorDefecto()),
      resolutor(30, 100000),
      reproductor(0.40f),
      gestorPuntuaciones("data/puntuaciones.txt"),
      movimientosRealizados(0),
      partidaTerminada(false),
      ganoPartida(false),
      pidiendoAlias(false),
      puntuacionGuardada(false),
      puntosPendientes(0),
      aliasJugador(""),
      matrizInicioInteligente(Tablero::metaPorDefecto()),
      matrizMetaInteligente(Tablero::metaPorDefecto()),
      objetivoSeleccionado(ObjetivoEdicion::NINGUNO),
      celdaSeleccionadaEdicion{-1, -1},
      trazaCalculada(false) {
    gestorPuntuaciones.cargar();
}

// Bucle principal de Raylib: actualiza lógica y dibuja la pantalla activa a 60 FPS
void Juego::ejecutar() {
    InitWindow(anchoVentana, altoVentana, "8-Puzzle | Estructuras de Datos II");
    SetExitKey(KEY_NULL); // Desactiva el cierre automático con ESC para navegar entre menús
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Fase 1: Actualización de eventos y lógica según la pantalla actual
        switch (pantallaActual) {
            case Pantalla::MENU_PRINCIPAL:
                actualizarMenu();
                break;
            case Pantalla::MODO_MANUAL:
                actualizarModoManual(dt);
                break;
            case Pantalla::MODO_INTELIGENTE:
                actualizarModoInteligente(dt);
                break;
            case Pantalla::RANKING:
                if (IsKeyPressed(KEY_ESCAPE)) {
                    pantallaActual = Pantalla::MENU_PRINCIPAL;
                }
                break;
            case Pantalla::CONFIGURAR_INTELIGENTE:
                actualizarConfigurarInteligente();
                break;
        }

        // Fase 2: Renderizado gráfico de la pantalla actual
        BeginDrawing();
        ClearBackground(Color{24, 26, 32, 255});

        switch (pantallaActual) {
            case Pantalla::MENU_PRINCIPAL:
                dibujarMenu();
                break;
            case Pantalla::MODO_MANUAL:
                dibujarModoManual();
                break;
            case Pantalla::MODO_INTELIGENTE:
                dibujarModoInteligente();
                break;
            case Pantalla::RANKING:
                dibujarRanking();
                break;
            case Pantalla::CONFIGURAR_INTELIGENTE:
                dibujarConfigurarInteligente();
                break;
        }

        EndDrawing();
    }

    CloseWindow();
}

// Dibuja un botón redondeado con efecto hover y retorna true si recibe clic izquierdo
bool Juego::dibujarBoton(Rectangle rect, const char* texto, Color colorBase) const {
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, rect);
    Color colorActual = hover ? Fade(colorBase, 0.80f) : colorBase;

    DrawRectangleRounded(rect, 0.2f, 8, colorActual);
    DrawRectangleRoundedLinesEx(rect, 0.2f, 8, 2.0f, RAYWHITE);

    int tamTexto = 18;
    int anchoTexto = MeasureText(texto, tamTexto);
    DrawText(texto,
             static_cast<int>(rect.x + (rect.width - anchoTexto) / 2.0f),
             static_cast<int>(rect.y + (rect.height - tamTexto) / 2.0f),
             tamTexto, RAYWHITE);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Convierte una posición del cursor en coordenadas {fila, columna} de una cuadrícula 3x3
pair<int, int> Juego::obtenerCeldaEnPosicion(Vector2 pos, float origenX, float origenY, float tamanoCelda) const {
    const float espacio = 6.0f;
    for (int fila = 0; fila < Tablero::TAMANO; ++fila) {
        for (int col = 0; col < Tablero::TAMANO; ++col) {
            Rectangle celda{
                origenX + col * (tamanoCelda + espacio),
                origenY + fila * (tamanoCelda + espacio),
                tamanoCelda,
                tamanoCelda
            };
            if (CheckCollisionPointRec(pos, celda)) {
                return {fila, col};
            }
        }
    }
    return {-1, -1};
}

// Dibuja una matriz 3x3 con sus fichas numeradas y resalta opcionalmente una celda seleccionada
void Juego::dibujarTablero(const Tablero::Matriz& matriz,
                          float origenX,
                          float origenY,
                          float tamanoCelda,
                          pair<int, int> resaltada) const {
    const float espacio = 6.0f;

    for (int fila = 0; fila < Tablero::TAMANO; ++fila) {
        for (int col = 0; col < Tablero::TAMANO; ++col) {
            int valor = matriz[fila][col];
            Rectangle celda{
                origenX + col * (tamanoCelda + espacio),
                origenY + fila * (tamanoCelda + espacio),
                tamanoCelda,
                tamanoCelda
            };

            bool esSeleccionada = (resaltada.first == fila && resaltada.second == col);

            // El espacio vacío (0) se pinta con fondo oscuro sin número
            if (valor == 0) {
                DrawRectangleRounded(celda, 0.15f, 6, Color{40, 44, 52, 255});
                if (esSeleccionada) {
                    DrawRectangleRoundedLinesEx(celda, 0.15f, 6, 3.0f, GOLD);
                }
                continue;
            }

            Color fill = esSeleccionada ? Color{217, 130, 43, 255} : Color{58, 124, 165, 255};
            Color borde = esSeleccionada ? GOLD : Color{217, 226, 236, 255};

            DrawRectangleRounded(celda, 0.15f, 6, fill);
            DrawRectangleRoundedLinesEx(celda, 0.15f, 6, esSeleccionada ? 3.0f : 2.0f, borde);

            const char* numStr = TextFormat("%d", valor);
            int tamFuente = static_cast<int>(tamanoCelda * 0.42f);
            if (tamFuente < 18) {
                tamFuente = 18;
            }
            int anchoNum = MeasureText(numStr, tamFuente);
            DrawText(numStr,
                     static_cast<int>(celda.x + (celda.width - anchoNum) / 2.0f),
                     static_cast<int>(celda.y + (celda.height - tamFuente) / 2.0f),
                     tamFuente, RAYWHITE);
        }
    }
}

// Asigna el nivel polimórfico elegido, reinicia la partida y cambia a la pantalla manual
void Juego::iniciarModoManual(std::unique_ptr<NivelJuego> nuevoNivel) {
    nivelActual = std::move(nuevoNivel);
    reiniciarPartidaManual();
    pantallaActual = Pantalla::MODO_MANUAL;
}

// Restablece tablero, movimientos, temporizador del nivel y banderas de partida manual
void Juego::reiniciarPartidaManual() {
    nivelActual->reiniciar();
    tableroManual.establecerEstadoMeta(Tablero::metaPorDefecto());
    tableroManual.generarAleatorioResoluble(35);
    movimientosRealizados = 0;
    partidaTerminada = false;
    ganoPartida = false;
    pidiendoAlias = false;
    puntuacionGuardada = false;
    puntosPendientes = 0;
    aliasJugador.clear();
    mensajeEstado = "Haz clic en una ficha junto al espacio vacio.";
}

// Captura por teclado el nombre del jugador al completar el puzzle y guarda la puntuación
void Juego::actualizarCapturaAlias() {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        if (tecla >= 32 && tecla <= 125 && tecla != '|' && aliasJugador.size() < 20) {
            aliasJugador.push_back(static_cast<char>(tecla));
        }
        tecla = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !aliasJugador.empty()) {
        aliasJugador.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER)) {
        string nombreFinal = aliasJugador.empty() ? "Jugador" : aliasJugador;
        gestorPuntuaciones.registrarPuntuacion(nombreFinal, puntosPendientes);
        pidiendoAlias = false;
        puntuacionGuardada = true;
        mensajeEstado = "Puntuacion guardada para: " + nombreFinal;
    }
}

// Actualiza la lógica del modo manual: reloj del nivel, clics sobre fichas y condición de victoria
void Juego::actualizarModoManual(float dt) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        pantallaActual = Pantalla::MENU_PRINCIPAL;
        return;
    }

    if (pidiendoAlias) {
        actualizarCapturaAlias();
        return;
    }

    if (partidaTerminada) {
        return;
    }

    // Llamadas polimórficas al nivel activo (libre o contrarreloj)
    nivelActual->actualizar(dt);
    if (nivelActual->estaTiempoAgotado()) {
        partidaTerminada = true;
        ganoPartida = false;
        mensajeEstado = "Tiempo agotado. Intentalo de nuevo.";
        return;
    }

    // Detecta clic en una ficha del tablero para deslizarla hacia el espacio vacío
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        pair<int, int> celda = obtenerCeldaEnPosicion(mouse, 70.0f, 120.0f, 110.0f);
        if (celda.first != -1 && tableroManual.moverFicha(celda.first, celda.second)) {
            ++movimientosRealizados;
            if (tableroManual.estaResuelto()) {
                partidaTerminada = true;
                ganoPartida = true;
                puntosPendientes = nivelActual->calcularPuntaje(movimientosRealizados);
                pidiendoAlias = true;
                puntuacionGuardada = false;
                mensajeEstado = "Resuelto! Escribe tu nombre y presiona ENTER para guardar.";
            }
        }
    }
}

// Dibuja el tablero manual, estadísticas, botón de sugerencia A* y cuadro de captura de alias
void Juego::dibujarModoManual() const {
    DrawText("MODO MANUAL", 70, 40, 28, GOLD);
    DrawText(TextFormat("Movimientos: %d", movimientosRealizados), 470, 120, 22, RAYWHITE);
    DrawText(TextFormat("Manhattan h(n): %d", tableroManual.calcularDistanciaManhattan()), 470, 155, 22, SKYBLUE);

    // Muestra el estado del nivel consultando polimórficamente sus propiedades
    Color colorEstadoNivel = !nivelActual->tieneLimiteTiempo()
                                 ? LIGHTGRAY
                                 : (nivelActual->esTiempoCritico() ? RED : GREEN);
    DrawText(nivelActual->obtenerTextoEstado().c_str(), 470, 190, 20, colorEstadoNivel);

    dibujarTablero(tableroManual.obtenerEstadoActual(), 70.0f, 120.0f, 110.0f);

    Juego* self = const_cast<Juego*>(this);
    // Botón para pedir al algoritmo A* el siguiente movimiento recomendado
    if (dibujarBoton({470, 260, 240, 45}, "Sugerir jugada (A*)", DARKGREEN) && !partidaTerminada) {
        Tablero sugerido = tableroManual;
        if (resolutor.sugerirSiguientePaso(tableroManual, sugerido)) {
            self->tableroManual = sugerido;
            ++self->movimientosRealizados;
            if (self->tableroManual.estaResuelto()) {
                self->partidaTerminada = true;
                self->ganoPartida = true;
                self->puntosPendientes = self->nivelActual->calcularPuntaje(self->movimientosRealizados);
                self->pidiendoAlias = true;
                self->mensajeEstado = "Resuelto! Escribe tu nombre y presiona ENTER para guardar.";
            }
        } else {
            self->mensajeEstado = "No se pudo sugerir jugada.";
        }
    }

    // Botón para generar una nueva mezcla aleatoria en el mismo nivel
    if (dibujarBoton({470, 325, 240, 45}, "Nuevo tablero", DARKBLUE)) {
        self->reiniciarPartidaManual();
    }

    // Caja de texto visible al ganar para escribir y guardar el nombre en el ranking
    if (pidiendoAlias) {
        Rectangle caja{70, 475, 420, 40};
        DrawRectangleRec(caja, Color{38, 42, 52, 255});
        DrawRectangleLinesEx(caja, 2.0f, GOLD);
        DrawText(TextFormat("Nombre (%d pts): %s_", puntosPendientes, aliasJugador.c_str()),
                 80, 485, 20, RAYWHITE);
        if (dibujarBoton({505, 475, 140, 40}, "Guardar", DARKGREEN)) {
            string nombreFinal = aliasJugador.empty() ? "Jugador" : aliasJugador;
            self->gestorPuntuaciones.registrarPuntuacion(nombreFinal, puntosPendientes);
            self->pidiendoAlias = false;
            self->puntuacionGuardada = true;
            self->mensajeEstado = "Puntuacion guardada para: " + nombreFinal;
        }
    }

    DrawText(mensajeEstado.c_str(), 70, 530, 20, ganoPartida ? GREEN : LIGHTGRAY);
    DrawText("[ESC] Volver al menu", 70, 580, 18, GRAY);
}

// Intercambia dos casillas dentro de una matriz 3x3 validando rangos
void Juego::intercambiarCasillas(Tablero::Matriz& matriz, pair<int, int> a, pair<int, int> b) const {
    if (a.first < 0 || a.first >= Tablero::TAMANO || a.second < 0 || a.second >= Tablero::TAMANO ||
        b.first < 0 || b.first >= Tablero::TAMANO || b.second < 0 || b.second >= Tablero::TAMANO) {
        return;
    }
    swap(matriz[a.first][a.second], matriz[b.first][b.second]);
}

// Evalúa si la meta es alcanzable desde el inicio y calcula la traza óptima con A*
void Juego::recalcularTrazaInteligente() {
    reproductor.limpiar();
    trazaCalculada = false;

    Tablero tableroConsulta(matrizInicioInteligente, matrizMetaInteligente);
    if (!tableroConsulta.tieneSolucionPosible()) {
        mensajeEstado = "La meta elegida NO es alcanzable desde ese inicio (paridad distinta).";
        return;
    }

    vector<Tablero> traza;
    if (resolutor.resolver(tableroConsulta, traza)) {
        reproductor.cargarTraza(traza);
        trazaCalculada = true;
        mensajeEstado = TextFormat("Solucion encontrada en %zu pasos. Elige corrido o paso a paso.",
                                   traza.size() - 1);
    } else {
        mensajeEstado = "No se encontro ruta dentro del limite de busqueda.";
    }
}

// Prepara una mezcla aleatoria resoluble y entra en la pantalla del modo inteligente
void Juego::iniciarModoInteligente() {
    matrizMetaInteligente = Tablero::metaPorDefecto();
    Tablero temp(matrizMetaInteligente, matrizMetaInteligente);
    temp.generarAleatorioResoluble(24, matrizMetaInteligente);
    matrizInicioInteligente = temp.obtenerEstadoActual();

    objetivoSeleccionado = ObjetivoEdicion::NINGUNO;
    celdaSeleccionadaEdicion = {-1, -1};
    pantallaActual = Pantalla::MODO_INTELIGENTE;
    recalcularTrazaInteligente();
}

// Actualiza la animación automática y los atajos de teclado del modo inteligente
void Juego::actualizarModoInteligente(float dt) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        pantallaActual = Pantalla::MENU_PRINCIPAL;
        return;
    }

    reproductor.actualizar(dt);

    // Permite avanzar o retroceder paso a paso con las flechas del teclado
    if (IsKeyPressed(KEY_RIGHT)) {
        reproductor.establecerReproduccionAutomatica(false);
        reproductor.avanzarPaso();
    }
    if (IsKeyPressed(KEY_LEFT)) {
        reproductor.establecerReproduccionAutomatica(false);
        reproductor.retrocederPaso();
    }
}

// Renderiza el tablero en ejecución y los controles de reproducción del modo inteligente
void Juego::dibujarModoInteligente() const {
    DrawText("MODO INTELIGENTE (A*)", 70, 40, 28, GOLD);

    if (reproductor.tieneTraza()) {
        const Tablero& actual = reproductor.obtenerTableroActual();
        dibujarTablero(actual.obtenerEstadoActual(), 70.0f, 120.0f, 110.0f);

        DrawText(TextFormat("Paso: %zu / %zu",
                            reproductor.obtenerIndiceActual(),
                            reproductor.obtenerTotalPasos() - 1),
                 470, 120, 22, RAYWHITE);
        DrawText(TextFormat("Manhattan h(n): %d", actual.calcularDistanciaManhattan()),
                 470, 155, 22, SKYBLUE);
    }

    Juego* self = const_cast<Juego*>(this);
    const char* txtAuto = reproductor.estaReproduciendoAutomatico() ? "Pausar animacion" : "Resolver de corrido";
    if (dibujarBoton({470, 210, 260, 42}, txtAuto, DARKGREEN) && reproductor.tieneTraza()) {
        self->reproductor.establecerReproduccionAutomatica(!reproductor.estaReproduciendoAutomatico());
    }
    if (dibujarBoton({470, 265, 125, 42}, "< Ant.", DARKBLUE)) {
        self->reproductor.establecerReproduccionAutomatica(false);
        self->reproductor.retrocederPaso();
    }
    if (dibujarBoton({605, 265, 125, 42}, "Sig. >", DARKBLUE)) {
        self->reproductor.establecerReproduccionAutomatica(false);
        self->reproductor.avanzarPaso();
    }
    if (dibujarBoton({470, 320, 260, 42}, "Reiniciar paso", DARKGRAY)) {
        self->reproductor.establecerReproduccionAutomatica(false);
        self->reproductor.reiniciarAlInicio();
    }
    if (dibujarBoton({470, 375, 260, 42}, "Personalizar mezcla y meta", DARKPURPLE)) {
        self->reproductor.establecerReproduccionAutomatica(false);
        self->objetivoSeleccionado = ObjetivoEdicion::INICIO;
        self->celdaSeleccionadaEdicion = {0, 0};
        self->mensajeEstado = "Selecciona una casilla y presiona 0-8 (o haz clic abajo).";
        self->pantallaActual = Pantalla::CONFIGURAR_INTELIGENTE;
    }
    if (dibujarBoton({470, 430, 260, 42}, "Aleatorizar nuevo", Color{45, 95, 130, 255})) {
        self->iniciarModoInteligente();
    }

    DrawText(mensajeEstado.c_str(), 70, 515, 19, trazaCalculada ? GREEN : ORANGE);
    DrawText("[ESC] Volver al menu | Flechas Izq/Der: Paso a paso", 70, 585, 18, GRAY);
}

// Dibuja el listado de las 12 mejores puntuaciones ordenadas de mayor a menor
void Juego::dibujarRanking() const {
    DrawText("RANKING DE PUNTUACIONES", 210, 50, 28, GOLD);
    const auto& lista = gestorPuntuaciones.obtenerRankingOrdenado();

    int y = 120;
    int pos = 1;
    for (const auto& reg : lista) {
        if (pos > 12) {
            break;
        }
        DrawText(TextFormat("%d. %s  -  %d pts  (%s)", pos, reg.alias.c_str(), reg.puntuacion, reg.fecha.c_str()),
                 100, y, 20, RAYWHITE);
        y += 34;
        ++pos;
    }

    if (lista.empty()) {
        DrawText("Aun no hay puntuaciones registradas.", 220, 180, 22, LIGHTGRAY);
    }

    DrawText("[ESC] Volver al menu", 100, 610, 18, GRAY);
}

// Calcula la disposición centrada de los botones del menú principal
Juego::BotonesMenu Juego::obtenerBotonesMenu() const {
    const float anchoBtn = 320.0f;
    const float altoBtn = 50.0f;
    const float x = (static_cast<float>(anchoVentana) - anchoBtn) * 0.5f;
    const float yInicial = 175.0f;
    const float separacion = 70.0f;

    return {
        Rectangle{x, yInicial + separacion * 0.0f, anchoBtn, altoBtn},
        Rectangle{x, yInicial + separacion * 1.0f, anchoBtn, altoBtn},
        Rectangle{x, yInicial + separacion * 2.0f, anchoBtn, altoBtn},
        Rectangle{x, yInicial + separacion * 3.0f, anchoBtn, altoBtn},
        Rectangle{x, yInicial + separacion * 4.0f, anchoBtn, altoBtn}
    };
}

// Procesa los clics sobre las opciones del menú principal
void Juego::actualizarMenu() {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    Vector2 mouse = GetMousePosition();
    BotonesMenu btns = obtenerBotonesMenu();

    // Instancia polimórficamente el nivel elegido para el modo manual
    if (CheckCollisionPointRec(mouse, btns.manualNivel1)) {
        iniciarModoManual(std::make_unique<NivelLibre>());
    } else if (CheckCollisionPointRec(mouse, btns.manualNivel2)) {
        iniciarModoManual(std::make_unique<NivelContrarreloj>(90.0f));
    } else if (CheckCollisionPointRec(mouse, btns.inteligente)) {
        iniciarModoInteligente();
    } else if (CheckCollisionPointRec(mouse, btns.ranking)) {
        pantallaActual = Pantalla::RANKING;
    } else if (CheckCollisionPointRec(mouse, btns.salir)) {
        CloseWindow();
    }
}

// Dibuja el título y los botones del menú principal
void Juego::dibujarMenu() const {
    const char* titulo = "8-PUZZLE CON ALGORITMO A*";
    DrawText(titulo, (anchoVentana - MeasureText(titulo, 32)) / 2, 60, 32, GOLD);

    const char* sub = "Selecciona un modo de juego:";
    DrawText(sub, (anchoVentana - MeasureText(sub, 20)) / 2, 115, 20, LIGHTGRAY);

    BotonesMenu btns = obtenerBotonesMenu();
    Vector2 mouse = GetMousePosition();

    // Función auxiliar local para pintar cada botón del menú sin alterar el estado
    auto pintarBotonVisual = [&mouse](Rectangle rect, const char* texto, Color colorBase) {
        bool hover = CheckCollisionPointRec(mouse, rect);
        Color colorActual = hover ? Fade(colorBase, 0.80f) : colorBase;

        DrawRectangleRounded(rect, 0.2f, 8, colorActual);
        DrawRectangleRoundedLinesEx(rect, 0.2f, 8, 2.0f, RAYWHITE);

        int tamTexto = 20;
        int anchoTexto = MeasureText(texto, tamTexto);
        DrawText(texto,
                 static_cast<int>(rect.x + (rect.width - anchoTexto) / 2.0f),
                 static_cast<int>(rect.y + (rect.height - tamTexto) / 2.0f),
                 tamTexto, RAYWHITE);
    };

    pintarBotonVisual(btns.manualNivel1, "Modo Manual (Nivel 1: Libre)", DARKBLUE);
    pintarBotonVisual(btns.manualNivel2, "Modo Manual (Nivel 2: Reloj)", MAROON);
    pintarBotonVisual(btns.inteligente, "Modo Inteligente (A*)", DARKGREEN);
    pintarBotonVisual(btns.ranking, "Ver Ranking", DARKPURPLE);
    pintarBotonVisual(btns.salir, "Salir", DARKGRAY);
}

// Comprueba que la matriz contenga únicamente los números 0 al 8 sin repetir ninguno
bool Juego::tieneBloquesRepetidos(const Tablero::Matriz& matriz) const {
    bool vistos[9] = {false};
    for (int f = 0; f < Tablero::TAMANO; ++f) {
        for (int c = 0; c < Tablero::TAMANO; ++c) {
            int val = matriz[f][c];
            if (val < 0 || val > 8 || vistos[val]) {
                return true;
            }
            vistos[val] = true;
        }
    }
    return false;
}

// Maneja la selección de celdas con mouse y asignación de valores 0..8 por teclado
void Juego::actualizarConfigurarInteligente() {
    if (IsKeyPressed(KEY_ESCAPE)) {
        pantallaActual = Pantalla::MODO_INTELIGENTE;
        return;
    }

    // Calcula coordenadas centradas de los dos tableros editables
    const float tamCelda = 82.0f;
    const float espacio = 6.0f;
    const float anchoTablero = Tablero::TAMANO * tamCelda + (Tablero::TAMANO - 1) * espacio;
    const float separacionTableros = 70.0f;
    const float inicioX = (static_cast<float>(anchoVentana) - (anchoTablero * 2.0f + separacionTableros)) * 0.5f;
    const float xInicio = inicioX;
    const float xMeta = inicioX + anchoTablero + separacionTableros;
    const float yTableros = 125.0f;

    // Selecciona una casilla en el tablero de inicio o en el tablero meta
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();

        pair<int, int> cInicio = obtenerCeldaEnPosicion(mouse, xInicio, yTableros, tamCelda);
        if (cInicio.first != -1) {
            objetivoSeleccionado = ObjetivoEdicion::INICIO;
            celdaSeleccionadaEdicion = cInicio;
            return;
        }

        pair<int, int> cMeta = obtenerCeldaEnPosicion(mouse, xMeta, yTableros, tamCelda);
        if (cMeta.first != -1) {
            objetivoSeleccionado = ObjetivoEdicion::META;
            celdaSeleccionadaEdicion = cMeta;
            return;
        }
    }

    // Asigna un número del 0 al 8 a la casilla seleccionada mediante teclado
    if (celdaSeleccionadaEdicion.first != -1 && objetivoSeleccionado != ObjetivoEdicion::NINGUNO) {
        int valorTecla = -1;
        for (int n = 0; n <= 8; ++n) {
            if (IsKeyPressed(KEY_ZERO + n) || IsKeyPressed(KEY_KP_0 + n)) {
                valorTecla = n;
                break;
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_SPACE)) {
            valorTecla = 0;
        }

        if (valorTecla != -1) {
            if (objetivoSeleccionado == ObjetivoEdicion::INICIO) {
                matrizInicioInteligente[celdaSeleccionadaEdicion.first][celdaSeleccionadaEdicion.second] = valorTecla;
            } else {
                matrizMetaInteligente[celdaSeleccionadaEdicion.first][celdaSeleccionadaEdicion.second] = valorTecla;
            }
        }
    }
}

// Dibuja los dos tableros editables, la paleta numérica 0..8 y valida al pulsar Aceptar
void Juego::dibujarConfigurarInteligente() const {
    const char* titulo = "PERSONALIZAR MEZCLA Y META";
    DrawText(titulo, (anchoVentana - MeasureText(titulo, 28)) / 2, 30, 28, GOLD);

    const char* subtitulo = "1) Clic en una casilla  2) Pulsa 0-8 o haz clic en un numero (0 = vacio)";
    DrawText(subtitulo, (anchoVentana - MeasureText(subtitulo, 18)) / 2, 68, 18, LIGHTGRAY);

    const float tamCelda = 82.0f;
    const float espacio = 6.0f;
    const float anchoTablero = Tablero::TAMANO * tamCelda + (Tablero::TAMANO - 1) * espacio;
    const float separacionTableros = 70.0f;
    const float inicioX = (static_cast<float>(anchoVentana) - (anchoTablero * 2.0f + separacionTableros)) * 0.5f;
    const float xInicio = inicioX;
    const float xMeta = inicioX + anchoTablero + separacionTableros;
    const float yTableros = 125.0f;

    // Tablero editable de mezcla inicial
    const char* lblInicio = "Mezcla Inicial";
    DrawText(lblInicio, static_cast<int>(xInicio + (anchoTablero - MeasureText(lblInicio, 20)) * 0.5f), 96, 20, SKYBLUE);
    pair<int, int> resInicio = (objetivoSeleccionado == ObjetivoEdicion::INICIO)
                                   ? celdaSeleccionadaEdicion
                                   : make_pair(-1, -1);
    dibujarTablero(matrizInicioInteligente, xInicio, yTableros, tamCelda, resInicio);

    // Tablero editable de meta deseada
    const char* lblMeta = "Solucion Deseada (Meta)";
    DrawText(lblMeta, static_cast<int>(xMeta + (anchoTablero - MeasureText(lblMeta, 20)) * 0.5f), 96, 20, GREEN);
    pair<int, int> resMeta = (objetivoSeleccionado == ObjetivoEdicion::META)
                                 ? celdaSeleccionadaEdicion
                                 : make_pair(-1, -1);
    dibujarTablero(matrizMetaInteligente, xMeta, yTableros, tamCelda, resMeta);

    Juego* self = const_cast<Juego*>(this);

    // Paleta de botones del 0 al 8 para rellenar casillas usando el mouse
    const float anchoBtnNum = 56.0f;
    const float sepNum = 12.0f;
    const float anchoPaleta = 9 * anchoBtnNum + 8 * sepNum;
    const float xPaleta = (static_cast<float>(anchoVentana) - anchoPaleta) * 0.5f;

    for (int n = 0; n <= 8; ++n) {
        Rectangle btnNum{xPaleta + n * (anchoBtnNum + sepNum), 415.0f, anchoBtnNum, 48.0f};
        const char* etiqueta = (n == 0) ? "0" : TextFormat("%d", n);
        if (dibujarBoton(btnNum, etiqueta, Color{55, 70, 95, 255})) {
            if (celdaSeleccionadaEdicion.first != -1) {
                if (objetivoSeleccionado == ObjetivoEdicion::INICIO) {
                    self->matrizInicioInteligente[celdaSeleccionadaEdicion.first][celdaSeleccionadaEdicion.second] = n;
                } else if (objetivoSeleccionado == ObjetivoEdicion::META) {
                    self->matrizMetaInteligente[celdaSeleccionadaEdicion.first][celdaSeleccionadaEdicion.second] = n;
                }
            }
        }
    }

    // Botones de confirmación y cancelación centrados dinámicamente
    const float anchoAccion = 190.0f;
    const float sepAccion = 40.0f;
    const float xAccion = (static_cast<float>(anchoVentana) - (anchoAccion * 2.0f + sepAccion)) * 0.5f;

    // Al aceptar valida primero repetidos y después alcanzabilidad antes de correr A*
    if (dibujarBoton({xAccion, 490, anchoAccion, 45}, "Aceptar", DARKGREEN)) {
        if (tieneBloquesRepetidos(matrizInicioInteligente) || tieneBloquesRepetidos(matrizMetaInteligente)) {
            self->mensajeEstado = "Error: No se pueden repetir bloques (deben ser 0 al 8).";
        } else if (!Tablero::esMetaAlcanzable(matrizInicioInteligente, matrizMetaInteligente)) {
            self->mensajeEstado = "Error: No se puede llegar a esa solucion con esa mezcla.";
        } else {
            self->recalcularTrazaInteligente();
            self->pantallaActual = Pantalla::MODO_INTELIGENTE;
        }
    }

    if (dibujarBoton({xAccion + anchoAccion + sepAccion, 490, anchoAccion, 45}, "Cancelar", MAROON)) {
        self->pantallaActual = Pantalla::MODO_INTELIGENTE;
    }

    DrawText(mensajeEstado.c_str(), (anchoVentana - MeasureText(mensajeEstado.c_str(), 19)) / 2, 560, 19, ORANGE);
    DrawText("[ESC] Cancelar y volver", 40, altoVentana - 35, 18, GRAY);
}