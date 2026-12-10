// ============================================================
// Interfaz.h
// NUEVO. Todo lo grafico del juego con Raylib: leer teclado/raton
// y dibujar las pantallas. NO contiene reglas del juego: solo llama
// a los metodos publicos de Juego (subirAscensor, getPuntaje, ...).
//
// Pantallas:  menu  -> instrucciones
//             partida -> descuentos -> resultados
// ============================================================
#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "raylib.h"
#include "Configuracion.h"
#include "Juego.h"

// ---------- Medidas de la ventana y del edificio ----------
const int ANCHO = 1000;
const int ALTO = 650;

const int EDIFICIO_X = 30;                  // borde izquierdo del edificio
const int EDIFICIO_Y = 40;                  // techo del edificio
const int EDIFICIO_ANCHO = 600;
const int EDIFICIO_ALTO = 570;
const int ALTO_PISO = EDIFICIO_ALTO / PISOS;
const int HUECO_X = 90;                     // columna por donde sube la cabina
const int HUECO_ANCHO = 110;
const int MAX_VISIBLES = 9;                 // personas dibujadas por piso; el resto se muestra como "+N"

// ---------- Botones (rectangulos de Raylib: x, y, ancho, alto) ----------
const Rectangle BOTON_JUGAR = {400, 260, 200, 50};
const Rectangle BOTON_INSTRUCCIONES = {400, 330, 200, 50};
const Rectangle BOTON_SALIR = {400, 400, 200, 50};
const Rectangle BOTON_VOLVER = {400, 560, 200, 50};
const Rectangle BOTON_SUBIR = {700, 470, 120, 50};
const Rectangle BOTON_BAJAR = {840, 470, 120, 50};
const Rectangle BOTON_REPETIR = {250, 500, 240, 50};
const Rectangle BOTON_MENU = {510, 500, 240, 50};

// ============================================================
//  FUNCIONES AUXILIARES
// ============================================================

// true si se hizo clic dentro del rectangulo en este frame
bool botonPresionado(Rectangle r) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), r);
}

// Dibuja un boton con su texto centrado (cambia de color si el raton esta encima)
void dibujarBoton(Rectangle r, const char *texto) {
    Color fondo = DARKBLUE;
    if (CheckCollisionPointRec(GetMousePosition(), r)) {
        fondo = BLUE;
    }
    DrawRectangleRec(r, fondo);
    DrawRectangleLinesEx(r, 2, WHITE);
    int anchoTexto = MeasureText(texto, 20);
    DrawText(texto, (int)(r.x + (r.width - anchoTexto) / 2), (int)(r.y + (r.height - 20) / 2), 20, WHITE);
}

// Texto centrado horizontalmente en la ventana
void textoCentrado(const char *texto, int y, int tamano, Color color) {
    DrawText(texto, (ANCHO - MeasureText(texto, tamano)) / 2, y, tamano, color);
}

// Coordenada y (parte de arriba) del piso indicado. El piso 0 esta abajo.
int yDelPiso(int piso) {
    return EDIFICIO_Y + (PISOS - 1 - piso) * ALTO_PISO;
}

// Segundos que faltan, redondeados hacia arriba (29.2 -> 30, 0.4 -> 1, 0 -> 0)
int segundosRestantes(float tiempo) {
    int s = (int)tiempo;
    if (tiempo > s) {
        s++;
    }
    return s;
}

// Circulo de una persona con el numero de su piso destino.
// Verde si va hacia arriba, naranja si va hacia abajo.
void dibujarPersona(int x, int y, int destino, int pisoActual) {
    Color color = ORANGE;
    if (destino > pisoActual) {
        color = LIME;
    }
    DrawCircle(x, y, 14, color);
    DrawText(TextFormat("%d", destino), x - 5, y - 9, 20, BLACK);
}

// ============================================================
//  ENTRADA (teclado y raton)
// ============================================================

void procesarEntrada(Juego &juego, bool &verInstrucciones, bool &salir) {
    int estado = juego.getEstadoJuego();

    if (estado == 0 && verInstrucciones) {                 // INSTRUCCIONES
        if (botonPresionado(BOTON_VOLVER) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            verInstrucciones = false;
        }
    }
    else if (estado == 0) {                                // MENU
        if (botonPresionado(BOTON_JUGAR) || IsKeyPressed(KEY_ENTER)) {
            juego.iniciar();
        }
        else if (botonPresionado(BOTON_INSTRUCCIONES) || IsKeyPressed(KEY_I)) {
            verInstrucciones = true;
        }
        else if (botonPresionado(BOTON_SALIR) || IsKeyPressed(KEY_ESCAPE)) {
            salir = true;
        }
    }
    else if (estado == 1) {                                // PARTIDA
        if (IsKeyPressed(KEY_UP) || botonPresionado(BOTON_SUBIR)) {
            juego.subirAscensor();
        }
        if (IsKeyPressed(KEY_DOWN) || botonPresionado(BOTON_BAJAR)) {
            juego.bajarAscensor();
        }
        if (IsKeyPressed(KEY_ESCAPE)) {                    // abandonar y volver al menu
            juego.reiniciar();
        }
    }
    else if (estado == 3) {                                // RESULTADOS
        if (botonPresionado(BOTON_REPETIR) || IsKeyPressed(KEY_ENTER)) {
            juego.iniciar();
        }
        else if (botonPresionado(BOTON_MENU) || IsKeyPressed(KEY_ESCAPE)) {
            juego.reiniciar();
        }
    }
    // estado 2 (descuentos): no se acepta ninguna tecla, solo se mira
}

// ============================================================
//  PANTALLAS
// ============================================================

void dibujarMenu() {
    textoCentrado("RETO DEL ASCENSOR", 120, 50, DARKBLUE);
    textoCentrado("Lleva a cada persona a su piso antes de que se acabe el tiempo", 190, 20, DARKGRAY);
    dibujarBoton(BOTON_JUGAR, "Jugar  [Enter]");
    dibujarBoton(BOTON_INSTRUCCIONES, "Instrucciones  [I]");
    dibujarBoton(BOTON_SALIR, "Salir  [Esc]");
    textoCentrado("Programacion I - Proyecto final", 600, 18, GRAY);
}

void dibujarInstrucciones() {
    textoCentrado("INSTRUCCIONES", 40, 40, DARKBLUE);
    int x = 120;
    int y = 110;
    DrawText("Controles", x, y, 26, MAROON);
    DrawText("- Flecha ARRIBA / boton SUBIR: el ascensor sube un piso.", x, y + 35, 20, BLACK);
    DrawText("- Flecha ABAJO / boton BAJAR: el ascensor baja un piso.", x, y + 60, 20, BLACK);
    DrawText("- Mientras se mueve no acepta otra orden.  Esc: volver al menu.", x, y + 85, 20, BLACK);

    DrawText("Reglas", x, y + 135, 26, MAROON);
    DrawText(TextFormat("- La partida dura %d segundos. Cada %d s aparecen %d personas.",
                        DURACION, INTERVALO, PERSONAS_POR_INTERVALO), x, y + 170, 20, BLACK);
    DrawText("- El numero de cada persona es su piso destino.", x, y + 195, 20, BLACK);
    DrawText(TextFormat("- El ascensor lleva hasta %d personas. Al detenerse, primero", CAPACIDAD),
             x, y + 220, 20, BLACK);
    DrawText("  bajan las que llegaron y despues suben las que esperan (por orden).", x, y + 245, 20, BLACK);
    DrawText(TextFormat("- +%d puntos por cada persona entregada.", PUNTOS_ENTREGA), x, y + 270, 20, BLACK);
    DrawText(TextFormat("- Al terminar: -%d por cada persona no entregada (minimo 0 puntos).",
                        PUNTOS_DESCUENTO), x, y + 295, 20, BLACK);

    DrawCircle(x + 14, y + 360, 14, LIME);
    DrawText("va hacia arriba", x + 40, y + 350, 20, DARKGRAY);
    DrawCircle(x + 284, y + 360, 14, ORANGE);
    DrawText("va hacia abajo", x + 310, y + 350, 20, DARKGRAY);

    dibujarBoton(BOTON_VOLVER, "Volver  [Esc]");
}

// Edificio, cabina y personas (se usa en partida y en descuentos)
void dibujarEdificio(Juego &juego) {
    // Fondo del edificio y columna del ascensor
    DrawRectangle(EDIFICIO_X, EDIFICIO_Y, EDIFICIO_ANCHO, EDIFICIO_ALTO, BEIGE);
    DrawRectangle(HUECO_X, EDIFICIO_Y, HUECO_ANCHO, EDIFICIO_ALTO, DARKGRAY);

    int pisoAscensor = juego.getPisoAscensor();

    // Pisos: linea del suelo, numero y personas esperando
    for (int piso = 0; piso < PISOS; piso++) {
        int y = yDelPiso(piso);
        DrawRectangle(EDIFICIO_X, y + ALTO_PISO - 6, EDIFICIO_ANCHO, 6, BROWN);
        DrawText(TextFormat("P%d", piso), EDIFICIO_X + 12, y + ALTO_PISO / 2 - 12, 26, DARKBROWN);

        // Marca los pisos a los que va algun pasajero
        for (int i = 0; i < juego.getCantidadPasajeros(); i++) {
            if (juego.getDestinoPasajero(i) == piso) {
                DrawRectangle(EDIFICIO_X + 4, y + 6, 6, ALTO_PISO - 18, RED);
            }
        }

        int esperando = juego.getCantidadEsperando(piso);
        int visibles = esperando;
        if (visibles > MAX_VISIBLES) {
            visibles = MAX_VISIBLES;
        }
        for (int c = 0; c < visibles; c++) {
            int x = HUECO_X + HUECO_ANCHO + 30 + c * 36;
            dibujarPersona(x, y + ALTO_PISO / 2, juego.getDestinoEsperando(piso, c), piso);
        }
        if (esperando > MAX_VISIBLES) {
            DrawText(TextFormat("+%d", esperando - MAX_VISIBLES),
                     HUECO_X + HUECO_ANCHO + 30 + MAX_VISIBLES * 36 - 10, y + ALTO_PISO / 2 - 10, 20, MAROON);
        }
    }

    // Cabina: si se mueve, se dibuja entre los dos pisos segun el avance (0 a 1)
    float posicion = pisoAscensor;
    if (juego.ascensorEnMovimiento()) {
        posicion = pisoAscensor + (juego.getPisoObjetivoAscensor() - pisoAscensor) * juego.getProgresoMovimiento();
    }
    int yCabina = (int)(EDIFICIO_Y + (PISOS - 1 - posicion) * ALTO_PISO) + 4;
    Rectangle cabina = {(float)HUECO_X + 6, (float)yCabina, (float)HUECO_ANCHO - 12, (float)ALTO_PISO - 14};
    DrawRectangleRec(cabina, LIGHTGRAY);
    DrawRectangleLinesEx(cabina, 3, GOLD);

    // Pasajeros dentro de la cabina
    for (int i = 0; i < juego.getCantidadPasajeros(); i++) {
        int x = HUECO_X + 26 + (i % 3) * 30;
        int y = yCabina + 24 + (i / 3) * 30;
        dibujarPersona(x, y, juego.getDestinoPasajero(i), pisoAscensor);
    }
}

// Panel derecho con tiempo, puntaje y controles
void dibujarPanel(Juego &juego) {
    int x = 670;
    DrawRectangle(650, 40, 330, 570, RAYWHITE);
    DrawRectangleLines(650, 40, 330, 570, DARKGRAY);

    int segundos = segundosRestantes(juego.getTiempo());
    Color colorTiempo = DARKGREEN;
    if (segundos <= 5) {
        colorTiempo = RED;
    }
    DrawText("TIEMPO", x, 60, 20, GRAY);
    DrawText(TextFormat("%d s", segundos), x, 85, 50, colorTiempo);

    DrawText("PUNTAJE", x, 155, 20, GRAY);
    DrawText(TextFormat("%d", juego.getPuntaje()), x, 180, 50, DARKBLUE);

    DrawText(TextFormat("Entregadas: %d", juego.getEntregadas()), x, 250, 22, BLACK);
    DrawText(TextFormat("En el ascensor: %d / %d", juego.getCantidadPasajeros(), CAPACIDAD), x, 280, 22, BLACK);

    int totalEsperando = 0;
    for (int piso = 0; piso < PISOS; piso++) {
        totalEsperando = totalEsperando + juego.getCantidadEsperando(piso);
    }
    DrawText(TextFormat("Esperando: %d", totalEsperando), x, 310, 22, BLACK);
    DrawText(TextFormat("Piso actual: %d", juego.getPisoAscensor()), x, 340, 22, BLACK);

    DrawText("Flechas ARRIBA / ABAJO", x, 400, 20, DARKGRAY);
    DrawText("o los botones:", x, 425, 20, DARKGRAY);
    dibujarBoton(BOTON_SUBIR, "SUBIR");
    dibujarBoton(BOTON_BAJAR, "BAJAR");
    DrawText("Esc: abandonar", x, 560, 18, GRAY);
}

// Fase de descuentos: edificio congelado y aviso -5 de cada pendiente
void dibujarDescuentos(Juego &juego) {
    dibujarEdificio(juego);
    DrawRectangle(0, 0, ANCHO, ALTO, Fade(BLACK, 0.55f));
    DrawRectangle(200, 100, 600, 370, Fade(BLACK, 0.75f));      // cuadro para que el texto se lea
    DrawRectangleLines(200, 100, 600, 370, GOLD);

    textoCentrado("SE ACABO EL TIEMPO", 120, 44, WHITE);
    textoCentrado(TextFormat("Personas sin entregar: %d", juego.getPendientes()), 190, 26, WHITE);

    int aplicadas = juego.getPenalizacionesAplicadas();
    if (aplicadas > 0) {
        textoCentrado(TextFormat("-%d", PUNTOS_DESCUENTO), 250, 90, RED);
        textoCentrado(TextFormat("Descuento %d de %d", aplicadas, juego.getPendientes()), 350, 24, WHITE);
    }
    textoCentrado(TextFormat("Puntaje: %d", juego.getPuntaje()), 400, 40, GOLD);
}

void dibujarResultados(Juego &juego) {
    textoCentrado("RESULTADOS", 50, 44, DARKBLUE);
    textoCentrado(TextFormat("Puntaje final: %d", juego.getPuntaje()), 120, 50, MAROON);

    int x = 330;
    int descuentoEfectivo = juego.getPuntosGanados() - juego.getPuntaje();
    DrawText(TextFormat("Personas entregadas:   %d", juego.getEntregadas()), x, 210, 24, BLACK);
    DrawText(TextFormat("Personas pendientes:   %d", juego.getPendientes()), x, 245, 24, BLACK);
    DrawText(TextFormat("Puntos ganados:        +%d", juego.getPuntosGanados()), x, 290, 24, DARKGREEN);
    DrawText(TextFormat("Penalizacion:          -%d", juego.getPenalizacionTotal()), x, 325, 24, RED);
    if (descuentoEfectivo != juego.getPenalizacionTotal()) {
        DrawText(TextFormat("(descontado de verdad: -%d, el puntaje no baja de 0)", descuentoEfectivo),
                 x, 360, 18, GRAY);
    }

    dibujarBoton(BOTON_REPETIR, "Otra vez  [Enter]");
    dibujarBoton(BOTON_MENU, "Menu  [Esc]");
}

// Elige que pantalla dibujar segun el estado del juego
void dibujarPantalla(Juego &juego, bool verInstrucciones) {
    ClearBackground(SKYBLUE);
    int estado = juego.getEstadoJuego();

    if (estado == 0 && verInstrucciones) {
        dibujarInstrucciones();
    }
    else if (estado == 0) {
        dibujarMenu();
    }
    else if (estado == 1) {
        dibujarEdificio(juego);
        dibujarPanel(juego);
    }
    else if (estado == 2) {
        dibujarDescuentos(juego);
    }
    else {
        dibujarResultados(juego);
    }
}

#endif
