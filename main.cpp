// ============================================================
// main.cpp
// Reto del Ascensor - Proyecto final de Programacion I
// NUEVO. Crea el objeto Juego, abre la ventana con Raylib y repite:
//   1) leer teclado/raton   2) actualizar la logica   3) dibujar
// ============================================================
#include <cstdlib>
#include <ctime>
#include "raylib.h"
#include "Configuracion.h"
#include "Juego.h"
#include "Interfaz.h"
using namespace std;

int main() {
    srand(time(0));                     // semilla UNA sola vez, al iniciar el programa

    InitWindow(ANCHO, ALTO, "Reto del Ascensor");
    SetExitKey(KEY_NULL);               // Esc no cierra la ventana: lo manejamos nosotros
    SetTargetFPS(60);

    Juego juego;                        // empieza en el menu (estado 0)
    bool verInstrucciones = false;
    bool salir = false;

    while (!WindowShouldClose() && !salir) {

        // 1) Entrada
        procesarEntrada(juego, verInstrucciones, salir);

        // 2) Logica: dt = segundos desde el frame anterior.
        // Si la ventana se congela (por ejemplo al arrastrarla), dt podria ser enorme;
        // se limita a 0.1 s para que la partida no "salte" varios segundos de golpe.
        float dt = GetFrameTime();
        if (dt > 0.1) {
            dt = 0.1;
        }
        juego.actualizar(dt);

        // 3) Dibujo
        BeginDrawing();
        dibujarPantalla(juego, verInstrucciones);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
