// ============================================================
// prueba_persona_edificio.cpp
// Prueba de consola de Persona y Edificio (herramienta de desarrollo,
// NO es parte del juego final).
//
// Compilar desde la carpeta RetoDelAscensor:
//   g++ -std=c++11 -Wall -o prueba2 pruebas/prueba_persona_edificio.cpp
// Ejecutar:
//   prueba2.exe   (Windows)   o   ./prueba2   (Linux/Mac)
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include "../Configuracion.h"
#include "../Persona.h"
#include "../Edificio.h"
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

// Muestra las filas de espera de cada piso (solo para ver en consola)
void mostrarEspera(Edificio &e) {
    for (int piso = e.getPisos() - 1; piso >= 0; piso--) {
        cout << "    Piso " << piso << ": ";
        for (int c = 0; c < e.contarEsperando(piso); c++) {
            int id = e.obtenerPersonaEsperando(piso, c);
            Persona* p = e.obtenerPersona(id);
            if (p != nullptr) {
                cout << "[ID " << id << " -> " << p->getDestino() << "] ";
            }
        }
        cout << endl;
    }
}

void pruebasPersona() {
    cout << "===== PRUEBAS DE PERSONA =====" << endl;

    Persona vacia;
    verificar("Persona() es un objeto vacio (id -1, estado -1)",
              vacia.getId() == -1 && vacia.getEstado() == -1);
    verificar("Persona vacia no esta esperando", vacia.estaEsperando() == false);

    Persona p(0, 1, 3);
    verificar("Persona(0,1,3): id 0, origen 1, destino 3",
              p.getId() == 0 && p.getOrigen() == 1 && p.getDestino() == 3);
    verificar("Empieza esperando (estado 0)", p.getEstado() == 0 && p.estaEsperando());

    p.cambiarEstado(2);
    verificar("No puede saltar de 0 a 2", p.getEstado() == 0);
    p.cambiarEstado(1);
    verificar("Pasa de 0 a 1 (dentro del ascensor)", p.getEstado() == 1 && p.estaDentro());
    p.cambiarEstado(0);
    verificar("No puede volver de 1 a 0", p.getEstado() == 1);
    p.cambiarEstado(2);
    verificar("Pasa de 1 a 2 (entregada)", p.getEstado() == 2 && p.estaEntregada());
    p.cambiarEstado(1);
    p.cambiarEstado(0);
    p.cambiarEstado(7);
    verificar("Entregada ya no cambia de estado", p.getEstado() == 2);
    cout << endl;
}

void pruebasEdificio() {
    cout << "===== PRUEBAS DE EDIFICIO =====" << endl;

    Edificio e;
    verificar("Edificio nuevo: 0 personas y 5 pisos",
              e.getCantidadPersonas() == 0 && e.getPisos() == PISOS);
    verificar("obtenerPersona(0) en edificio vacio es nullptr", e.obtenerPersona(0) == nullptr);
    verificar("contarPendientes(0) en edificio vacio es 0", e.contarPendientes(0) == 0);

    // --- Creacion controlada ---
    verificar("agregarPersona(0, 3) crea el ID 0", e.agregarPersona(0, 3) && e.getCantidadPersonas() == 1);
    e.agregarPersona(2, 4);
    e.agregarPersona(2, 1);
    verificar("Los IDs son consecutivos (0, 1, 2)",
              e.obtenerPersona(1)->getId() == 1 && e.obtenerPersona(2)->getId() == 2);
    verificar("Piso 2 tiene 2 en espera, FIFO: primero el ID 1",
              e.contarEsperando(2) == 2 && e.obtenerPersonaEsperando(2, 0) == 1 && e.obtenerPersonaEsperando(2, 1) == 2);

    // --- Datos invalidos no crean personas ni IDs huerfanos ---
    verificar("origen == destino se rechaza", e.agregarPersona(1, 1) == false);
    verificar("Piso 5 (no existe) se rechaza", e.agregarPersona(5, 0) == false);
    verificar("Destino -1 se rechaza", e.agregarPersona(0, -1) == false);
    verificar("La cantidad sigue en 3", e.getCantidadPersonas() == 3);
    verificar("obtenerPersona(3) y (-1) son nullptr",
              e.obtenerPersona(3) == nullptr && e.obtenerPersona(-1) == nullptr);

    // --- El puntero modifica el objeto ORIGINAL ---
    Persona* p = e.obtenerPersona(1);
    if (p != nullptr) {
        p->cambiarEstado(1);
    }
    verificar("Cambiar estado por puntero cambia la persona original",
              e.obtenerPersona(1)->getEstado() == 1);

    // Simulamos que la persona 1 sube al ascensor: sale de la fila del piso 2
    e.eliminarPersonaEsperando(2, 0);
    verificar("Al sacar al primero del piso 2, avanza el ID 2",
              e.contarEsperando(2) == 1 && e.obtenerPersonaEsperando(2, 0) == 2);
    cout << endl;

    // --- Recursividad: caso de la Guia, estados [2, 0, 2, 1, 0] ---
    Edificio r;
    r.agregarPersona(0, 1);
    r.agregarPersona(1, 2);
    r.agregarPersona(2, 3);
    r.agregarPersona(3, 4);
    r.agregarPersona(4, 0);
    r.obtenerPersona(0)->cambiarEstado(1);
    r.obtenerPersona(0)->cambiarEstado(2);
    r.obtenerPersona(2)->cambiarEstado(1);
    r.obtenerPersona(2)->cambiarEstado(2);
    r.obtenerPersona(3)->cambiarEstado(1);
    verificar("Estados [2,0,2,1,0]: contarPendientes(0) == 3", r.contarPendientes(0) == 3);
    verificar("contarPendientes con indice invalido devuelve 0",
              r.contarPendientes(-1) == 0 && r.contarPendientes(99) == 0);
    cout << endl;

    // --- Generacion aleatoria con semilla fija (repetible) ---
    srand(1);
    Edificio g;
    for (int t = 0; t < DURACION; t = t + INTERVALO) {   // t = 0, 5, 10, 15, 20, 25
        g.generarPersonas(PERSONAS_POR_INTERVALO);
    }
    int esperado = PERSONAS_POR_INTERVALO * ((DURACION + INTERVALO - 1) / INTERVALO);
    cout << "  Generadas con semilla 1 (" << g.getCantidadPersonas() << " personas):" << endl;
    mostrarEspera(g);
    verificar("Se generan las esperadas (2 x 6 = 12)", g.getCantidadPersonas() == esperado);

    bool validos = true;
    for (int id = 0; id < g.getCantidadPersonas(); id++) {
        Persona* q = g.obtenerPersona(id);
        if (q == nullptr) validos = false;
        else if (q->getOrigen() < 0 || q->getOrigen() >= PISOS) validos = false;
        else if (q->getDestino() < 0 || q->getDestino() >= PISOS) validos = false;
        else if (q->getOrigen() == q->getDestino()) validos = false;
        else if (q->getId() != id || !q->estaEsperando()) validos = false;
    }
    verificar("Todos con origen y destino validos y distintos", validos);

    // Cada persona esta UNA sola vez y en la fila de SU piso de origen
    bool enSuFila = true;
    int totalEnFilas = 0;
    for (int piso = 0; piso < PISOS; piso++) {
        for (int c = 0; c < g.contarEsperando(piso); c++) {
            Persona* q = g.obtenerPersona(g.obtenerPersonaEsperando(piso, c));
            if (q == nullptr || q->getOrigen() != piso) enSuFila = false;
            totalEnFilas++;
        }
    }
    verificar("Cada ID esta en la fila de su piso de origen", enSuFila);
    verificar("Personas en filas == personas generadas", totalEnFilas == g.getCantidadPersonas());
    verificar("Al final de la partida sin entregas: 12 pendientes", g.contarPendientes(0) == esperado);
    cout << endl;

    // --- Limite de capacidad (MAX_PERSONAS) ---
    Edificio lleno;
    lleno.generarPersonas(MAX_PERSONAS + 5);
    verificar("No pasa de MAX_PERSONAS (100)", lleno.getCantidadPersonas() == MAX_PERSONAS);
    int suma = 0;
    for (int piso = 0; piso < PISOS; piso++) {
        suma = suma + lleno.contarEsperando(piso);
    }
    verificar("Sin IDs huerfanos: 100 en filas", suma == MAX_PERSONAS);
    verificar("agregarPersona con edificio lleno es false", lleno.agregarPersona(0, 1) == false);

    // --- Reinicio ---
    lleno.reiniciar();
    bool filasVacias = true;
    for (int piso = 0; piso < PISOS; piso++) {
        if (lleno.contarEsperando(piso) != 0) filasVacias = false;
    }
    verificar("reiniciar(): 0 personas y filas vacias", lleno.getCantidadPersonas() == 0 && filasVacias);
    verificar("reiniciar(): obtenerPersona(0) es nullptr", lleno.obtenerPersona(0) == nullptr);
    verificar("Despues de reiniciar el primer ID vuelve a ser 0",
              lleno.agregarPersona(3, 0) && lleno.obtenerPersonaEsperando(3, 0) == 0);
    cout << endl;
}

int main() {
    pruebasPersona();
    pruebasEdificio();

    cout << "Resultado: " << correctas << " correctas, " << fallidas << " fallidas" << endl;
    return 0;
}
