// ============================================================
// prueba_juego.cpp
// Prueba de consola de la clase Juego (herramienta de desarrollo,
// NO es parte del juego final ni usa Raylib).
//
// Compilar desde la carpeta RetoDelAscensor:
//   g++ -std=c++11 -Wall -o prueba4 pruebas/prueba_juego.cpp
// Ejecutar:
//   prueba4.exe   (Windows)   o   ./prueba4   (Linux/Mac)
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include "../Configuracion.h"
#include "../Juego.h"
using namespace std;

int correctas = 0;
int fallidas = 0;

// Muestra OK o FALLO segun la condicion y cuenta los resultados
void verificar(string nombre, bool condicion) {
    if (condicion) {
        cout << "  OK     " << nombre << endl;
        correctas++;
    }
    else {
        cout << "  FALLO  " << nombre << endl;
        fallidas++;
    }
}

// Personas que deberian aparecer en una partida: 2 x ceil(30 / 5) = 12
int totalEsperado() {
    return PERSONAS_POR_INTERVALO * ((DURACION + INTERVALO - 1) / INTERVALO);
}

// Cuenta esperando + a bordo + entregadas == personas generadas
bool invariante(Juego &j) {
    int esperando = 0;
    for (int piso = 0; piso < PISOS; piso++) {
        esperando = esperando + j.getCantidadEsperando(piso);
    }
    return esperando + j.getCantidadPasajeros() + j.getEntregadas() == j.getCantidadPersonas();
}

// "Jugador automatico" muy simple, solo para probar partidas completas:
// si lleva pasajeros va hacia el destino del primero; si no, va hacia
// el piso mas cercano donde haya gente esperando.
void jugadorAutomatico(Juego &j) {
    if (j.ascensorEnMovimiento()) {
        return;
    }
    int piso = j.getPisoAscensor();
    int objetivo = -1;

    if (j.getCantidadPasajeros() > 0) {
        objetivo = j.getDestinoPasajero(0);
    }
    else {
        int mejorDistancia = 100;
        for (int p = 0; p < PISOS; p++) {
            int distancia = p - piso;
            if (distancia < 0) distancia = -distancia;
            if (j.getCantidadEsperando(p) > 0 && distancia < mejorDistancia) {
                mejorDistancia = distancia;
                objetivo = p;
            }
        }
    }

    if (objetivo > piso) j.subirAscensor();
    else if (objetivo >= 0 && objetivo < piso) j.bajarAscensor();
}

// Avanza los descuentos hasta resultados y guarda el puntaje tras cada -5
// en el arreglo "secuencia". Retorna cuantos avisos -5 hubo.
int avanzarDescuentos(Juego &j, int secuencia[], float dt) {
    int avisos = 0;
    int vueltas = 0;
    while (j.getEstadoJuego() == 2 && vueltas < 100000) {
        int antes = j.getPenalizacionesAplicadas();
        j.actualizar(dt);
        if (j.getPenalizacionesAplicadas() > antes) {
            if (avisos < 100) secuencia[avisos] = j.getPuntaje();
            avisos = avisos + (j.getPenalizacionesAplicadas() - antes);
        }
        vueltas++;
    }
    return avisos;
}

void pruebasEstados() {
    cout << "===== ESTADOS E INICIO =====" << endl;
    srand(1);
    Juego j;
    verificar("Juego nuevo empieza en el menu (estado 0)", j.getEstadoJuego() == 0);
    j.subirAscensor();
    j.actualizar(1);
    verificar("En el menu los controles y el tiempo no hacen nada",
              !j.ascensorEnMovimiento() && j.getCantidadPersonas() == 0 && j.getTiempo() == DURACION);

    j.iniciar();
    verificar("iniciar(): estado 1, 30 s, puntaje 0, piso 0",
              j.getEstadoJuego() == 1 && j.getTiempo() == DURACION && j.getPuntaje() == 0 && j.getPisoAscensor() == 0);
    verificar("En t = 0 aparecen 2 personas", j.getCantidadPersonas() == PERSONAS_POR_INTERVALO);
    verificar("Invariante al iniciar", invariante(j));
    cout << endl;
}

void pruebasCronograma() {
    cout << "===== CRONOGRAMA DE APARICIONES =====" << endl;
    srand(2);
    Juego j;
    j.iniciar();

    j.actualizar(4.99);
    verificar("A los 4,99 s siguen siendo 2", j.getCantidadPersonas() == 2);
    j.actualizar(0.02);
    verificar("A los 5,01 s ya son 4", j.getCantidadPersonas() == 4);

    j.actualizar(20);   // UN solo frame que cruza 10, 15, 20 y 25
    verificar("Un frame de 20 s no pierde apariciones: 12 a los 25,01 s", j.getCantidadPersonas() == 12);
    verificar("Sigue en partida", j.getEstadoJuego() == 1);

    j.actualizar(4.98);
    verificar("A los 29,99 s siguen siendo 12", j.getCantidadPersonas() == 12 && j.getEstadoJuego() == 1);
    j.actualizar(1);
    verificar("En t = 30 termina y NO aparecen mas (12 en total)",
              j.getCantidadPersonas() == totalEsperado() && j.getEstadoJuego() != 1);
    verificar("Tiempo queda en 0", j.getTiempo() == 0);
    cout << endl;

    // Mismo cronograma con frames de 1/60 s (como en Raylib)
    srand(2);
    Juego k;
    k.iniciar();
    int frames = 0;
    while (k.getEstadoJuego() == 1 && frames < 5000) {
        k.actualizar(1.0 / 60);
        frames++;
    }
    cout << "    (frames de 1/60 s hasta terminar: " << frames << ")" << endl;
    verificar("Con frames de 1/60 s: 12 personas, ninguna en t = 30",
              k.getCantidadPersonas() == totalEsperado());
    verificar("Termina en unos 1800 frames (30 s)", frames >= 1799 && frames <= 1801);
    cout << endl;
}

void pruebasBorde30() {
    cout << "===== BORDE DE LOS 30 SEGUNDOS =====" << endl;

    // Llegada exactamente en t = 30: prevalece el fin de partida
    srand(3);
    Juego j;
    j.iniciar();
    j.actualizar(29.5);
    int entregadasAntes = j.getEntregadas();
    j.subirAscensor();
    j.actualizar(0.5);
    verificar("Llegada exacta en t = 30: no llega, no entrega, termina",
              j.getEstadoJuego() != 1 && j.getPisoAscensor() == 0 && j.getEntregadas() == entregadasAntes);

    // Un frame que cruza el limite
    srand(3);
    Juego k;
    k.iniciar();
    k.actualizar(29.7);
    k.subirAscensor();
    k.actualizar(1.0);
    verificar("Frame que cruza t = 30: tampoco llega ni entrega",
              k.getEstadoJuego() != 1 && k.getPisoAscensor() == 0);

    // Controles bloqueados despues del final: la cabina queda congelada
    // (piso 0, objetivo 1) y nuevas pulsaciones no cambian nada
    k.bajarAscensor();
    k.subirAscensor();
    k.actualizar(5);
    verificar("Despues del final la cabina queda congelada y los controles no hacen nada",
              k.getPisoAscensor() == 0 && k.getPisoObjetivoAscensor() == 1 && k.getEstadoJuego() != 1);
    cout << endl;
}

void pruebasDescuentos() {
    cout << "===== DESCUENTOS FINALES =====" << endl;
    int secuencia[100];

    // 0 entregadas: 12 avisos y puntaje 0
    srand(4);
    Juego j;
    j.iniciar();
    j.actualizar(30);
    verificar("Sin mover el ascensor: 12 pendientes, estado 2",
              j.getPendientes() == totalEsperado() && j.getEstadoJuego() == 2);
    int avisos = avanzarDescuentos(j, secuencia, 1.0 / 60);
    verificar("Se muestran los 12 avisos -5", avisos == 12 && j.getPenalizacionesAplicadas() == 12);
    verificar("Puntaje final 0 y estado 3 (resultados)", j.getPuntaje() == 0 && j.getEstadoJuego() == 3);
    verificar("Penalizacion teorica 60, puntos ganados 0",
              j.getPenalizacionTotal() == 60 && j.getPuntosGanados() == 0);

    j.actualizar(10);
    j.finalizar();
    verificar("Actualizar o finalizar otra vez no repite descuentos",
              j.getPenalizacionesAplicadas() == 12 && j.getEstadoJuego() == 3);

    // Tiempo de la fase de descuentos: 12 avisos x 0,5 s + 0,5 s del ultimo aviso
    srand(4);
    Juego t;
    t.iniciar();
    t.actualizar(30);
    t.actualizar(TIEMPO_DESCUENTO * 12 - 0.01);
    verificar("Antes de 6 s todavia no se aplicaron los 12", t.getPenalizacionesAplicadas() == 11);
    t.actualizar(0.02);
    verificar("A los 6 s se aplico el ultimo, aun en estado 2",
              t.getPenalizacionesAplicadas() == 12 && t.getEstadoJuego() == 2);
    t.actualizar(TIEMPO_DESCUENTO);
    verificar("Medio segundo despues pasa a resultados", t.getEstadoJuego() == 3);
    cout << endl;

    // Caso de la Guia: 2 entregadas y 10 pendientes -> 20, 15, 10, 5, 0, 0, ...
    // Buscamos una semilla donde el jugador automatico se detenga con 2 entregas.
    bool encontrado = false;
    for (int semilla = 1; semilla <= 500 && !encontrado; semilla++) {
        srand(semilla);
        Juego g;
        g.iniciar();
        while (g.getEstadoJuego() == 1) {
            if (g.getEntregadas() < 2) jugadorAutomatico(g);
            g.actualizar(1.0 / 60);
        }
        if (g.getEntregadas() == 2 && g.getPendientes() == 10) {
            encontrado = true;
            cout << "    (semilla usada: " << semilla << ")" << endl;
            int n = avanzarDescuentos(g, secuencia, 1.0 / 60);
            int esperado[10] = {15, 10, 5, 0, 0, 0, 0, 0, 0, 0};
            bool igual = (n == 10);
            cout << "    Puntaje: 20";
            for (int i = 0; i < n && i < 10; i++) {
                cout << " -> " << secuencia[i];
                if (secuencia[i] != esperado[i]) igual = false;
            }
            cout << endl;
            verificar("2 entregadas y 10 pendientes: 10 avisos, 20->15->10->5->0->0...", igual);
            verificar("Puntaje final 0, penalizacion teorica 50", g.getPuntaje() == 0 && g.getPenalizacionTotal() == 50);
        }
    }
    verificar("Se encontro una partida con 2 entregas", encontrado);
    cout << endl;
}

void pruebasPartidasCompletas() {
    cout << "===== 200 PARTIDAS SIMULADAS (jugador automatico) =====" << endl;
    bool invarianteOk = true;
    bool puntajeOk = true;
    bool capacidadOk = true;
    bool finalOk = true;
    int mejor = 0;
    int peor = 1000;

    for (int semilla = 1; semilla <= 200; semilla++) {
        srand(semilla);
        Juego j;
        j.iniciar();

        // dt variable: alterna frames normales y frames lentos
        int frame = 0;
        while (j.getEstadoJuego() == 1) {
            jugadorAutomatico(j);
            float dt = 1.0 / 60;
            if (frame % 97 == 0) dt = 0.37;   // un "tiron" de vez en cuando
            j.actualizar(dt);
            frame++;

            if (!invariante(j)) invarianteOk = false;
            if (j.getEstadoJuego() == 1 && j.getPuntaje() != j.getEntregadas() * PUNTOS_ENTREGA) puntajeOk = false;
            if (j.getCantidadPasajeros() > CAPACIDAD) capacidadOk = false;
            if (j.getPisoAscensor() < 0 || j.getPisoAscensor() >= PISOS) capacidadOk = false;
        }

        int secuencia[100];
        avanzarDescuentos(j, secuencia, 1.0 / 60);

        int formula = j.getEntregadas() * PUNTOS_ENTREGA - j.getPendientes() * PUNTOS_DESCUENTO;
        if (formula < 0) formula = 0;

        if (j.getEstadoJuego() != 3) finalOk = false;
        if (j.getCantidadPersonas() != totalEsperado()) finalOk = false;
        if (j.getEntregadas() + j.getPendientes() != totalEsperado()) finalOk = false;
        if (j.getPenalizacionesAplicadas() != j.getPendientes()) finalOk = false;
        if (j.getPuntaje() != formula) finalOk = false;

        if (j.getPuntaje() > mejor) mejor = j.getPuntaje();
        if (j.getPuntaje() < peor) peor = j.getPuntaje();
    }

    cout << "    (puntaje del jugador automatico: minimo " << peor << ", maximo " << mejor << ")" << endl;
    verificar("Siempre: esperando + dentro + entregadas = generadas", invarianteOk);
    verificar("Durante la partida: puntaje = entregadas x 10", puntajeOk);
    verificar("Nunca mas de 3 pasajeros ni fuera de los pisos 0-4", capacidadOk);
    verificar("Al final: 12 personas, entregadas + pendientes = 12, max(0, 10e - 5p)", finalOk);
    cout << endl;
}

void pruebasReinicio() {
    cout << "===== REINICIO =====" << endl;
    srand(5);
    Juego j;
    j.iniciar();
    while (j.getEstadoJuego() == 1) {
        jugadorAutomatico(j);
        j.actualizar(1.0 / 60);
    }
    j.actualizar(100);

    j.iniciar();   // "Volver a jugar"
    verificar("Volver a jugar: estado 1, 30 s, 2 personas, puntaje 0",
              j.getEstadoJuego() == 1 && j.getTiempo() == DURACION && j.getCantidadPersonas() == 2 && j.getPuntaje() == 0);
    verificar("Volver a jugar: sin entregas, pendientes ni descuentos anteriores",
              j.getEntregadas() == 0 && j.getPendientes() == 0 && j.getPenalizacionesAplicadas() == 0);
    verificar("Volver a jugar: ascensor en piso 0 y detenido", j.getPisoAscensor() == 0 && !j.ascensorEnMovimiento());

    j.reiniciar();  // "Menu"
    verificar("reiniciar(): vuelve al menu sin personas", j.getEstadoJuego() == 0 && j.getCantidadPersonas() == 0);
    cout << endl;
}

int main() {
    pruebasEstados();
    pruebasCronograma();
    pruebasBorde30();
    pruebasDescuentos();
    pruebasPartidasCompletas();
    pruebasReinicio();

    cout << "Resultado: " << correctas << " correctas, " << fallidas << " fallidas" << endl;
    return 0;
}
