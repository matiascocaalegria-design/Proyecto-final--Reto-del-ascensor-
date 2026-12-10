// ============================================================
// prueba_ascensor.cpp
// Prueba de consola de Ascensor junto con Edificio (herramienta de
// desarrollo, NO es parte del juego final).
//
// Compilar desde la carpeta RetoDelAscensor:
//   g++ -std=c++11 -Wall -o prueba3 pruebas/prueba_ascensor.cpp
// Ejecutar:
//   prueba3.exe   (Windows)   o   ./prueba3   (Linux/Mac)
// ============================================================
#include <iostream>
#include <string>
#include "../Configuracion.h"
#include "../Edificio.h"
#include "../Ascensor.h"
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

// Simula lo que hara Juego::procesarPiso(): primero entregar, despues recoger.
// Retorna cuantas personas se entregaron.
int procesar(Ascensor &a, Edificio &e) {
    int n = a.entregarPersonas(e);
    a.recogerPersonas(e);
    return n;
}

// Mueve un piso completo (subir o bajar) y procesa al llegar.
int moverYProcesar(Ascensor &a, Edificio &e, bool haciaArriba) {
    if (haciaArriba) a.subir();
    else a.bajar();
    if (a.actualizarMovimiento(VELOCIDAD)) {
        return procesar(a, e);
    }
    return 0;
}

// Muestra donde esta el ascensor y quienes van dentro
void mostrarAscensor(Ascensor &a, Edificio &e) {
    cout << "    Piso " << a.getPisoActual() << " | dentro: ";
    for (int i = 0; i < a.getCantidadPasajeros(); i++) {
        Persona* p = e.obtenerPersona(a.obtenerPasajero(i));
        if (p != nullptr) {
            cout << "[ID " << p->getId() << " -> " << p->getDestino() << "] ";
        }
    }
    cout << endl;
}

// Cuenta esperando + a bordo + entregadas (debe ser igual a cantidadPersonas)
bool invarianteTotal(Ascensor &a, Edificio &e) {
    int esperando = 0;
    for (int piso = 0; piso < PISOS; piso++) {
        esperando = esperando + e.contarEsperando(piso);
    }
    int entregadas = e.getCantidadPersonas() - e.contarPendientes(0);
    return esperando + a.getCantidadPasajeros() + entregadas == e.getCantidadPersonas();
}

void pruebasMovimiento() {
    cout << "===== MOVIMIENTO =====" << endl;
    Ascensor a;

    verificar("Empieza detenido en piso 0, vacio",
              a.getPisoActual() == 0 && !a.estaEnMovimiento() && a.estaVacio() && !a.estaLleno());
    verificar("Capacidad = CAPACIDAD (3)", a.getCapacidad() == CAPACIDAD);

    a.bajar();
    verificar("No baja desde el piso 0", !a.estaEnMovimiento() && a.getPisoActual() == 0);

    a.subir();
    verificar("subir(): en movimiento hacia el piso 1",
              a.estaEnMovimiento() && a.getPisoObjetivo() == 1 && a.getPisoActual() == 0);

    a.subir();
    a.bajar();
    verificar("Pulsar durante el traslado se ignora", a.getPisoObjetivo() == 1);

    bool llego = a.actualizarMovimiento(0.25);
    verificar("A los 0,25 s todavia no llega", !llego && a.getPisoActual() == 0 && a.estaEnMovimiento());

    llego = a.actualizarMovimiento(0.25);
    verificar("A los 0,5 s llega al piso 1 (retorna true)",
              llego && a.getPisoActual() == 1 && !a.estaEnMovimiento());
    verificar("Detenido: actualizarMovimiento retorna false", a.actualizarMovimiento(0.5) == false);

    // Llegar al ultimo piso y comprobar el limite superior
    for (int k = 0; k < 10; k++) {
        a.subir();
        a.actualizarMovimiento(VELOCIDAD);
    }
    verificar("Nunca pasa del piso 4", a.getPisoActual() == PISOS - 1);
    a.subir();
    verificar("No sube desde el piso 4", !a.estaEnMovimiento());

    // Frames de 1/60 s: debe llegar una sola vez y en unos 30 frames
    a.bajar();
    int frames = 0;
    int llegadas = 0;
    while (a.estaEnMovimiento() && frames < 100) {
        if (a.actualizarMovimiento(1.0 / 60)) llegadas++;
        frames++;
    }
    cout << "    (frames de 1/60 s hasta llegar: " << frames << ")" << endl;
    verificar("Con frames de 1/60 s llega una sola vez, entre 30 y 31 frames",
              llegadas == 1 && frames >= 30 && frames <= 31 && a.getPisoActual() == 3);

    a.reiniciar();
    verificar("reiniciar(): piso 0, detenido, vacio",
              a.getPisoActual() == 0 && a.getPisoObjetivo() == 0 && !a.estaEnMovimiento() && a.estaVacio());
    cout << endl;
}

void pruebaEjemploGuia() {
    cout << "===== EJEMPLO CONTROLADO DE LA GUIA =====" << endl;
    // Personas: 0 (0 -> 3), 1 (2 -> 4), 2 (3 -> 1)
    Edificio e;
    Ascensor a;
    e.agregarPersona(0, 3);
    e.agregarPersona(2, 4);
    e.agregarPersona(3, 1);

    int entregadas = procesar(a, e);              // piso 0: recoge 0
    mostrarAscensor(a, e);
    verificar("Piso 0: recoge al ID 0, sin puntos", a.obtenerPasajero(0) == 0 && entregadas == 0);

    entregadas = entregadas + moverYProcesar(a, e, true);   // piso 1: nada
    entregadas = entregadas + moverYProcesar(a, e, true);   // piso 2: recoge 1
    mostrarAscensor(a, e);
    verificar("Piso 2: lleva a los IDs 0 y 1", a.getCantidadPasajeros() == 2 && a.obtenerPasajero(1) == 1);

    entregadas = entregadas + moverYProcesar(a, e, true);   // piso 3: entrega 0, recoge 2
    mostrarAscensor(a, e);
    verificar("Piso 3: entrega al 0 y recoge al 2",
              entregadas == 1 && e.obtenerPersona(0)->estaEntregada() && e.obtenerPersona(2)->estaDentro());

    entregadas = entregadas + moverYProcesar(a, e, true);   // piso 4: entrega 1
    entregadas = entregadas + moverYProcesar(a, e, false);  // piso 3
    entregadas = entregadas + moverYProcesar(a, e, false);  // piso 2
    entregadas = entregadas + moverYProcesar(a, e, false);  // piso 1: entrega 2
    mostrarAscensor(a, e);

    verificar("Final: 3 entregadas, ascensor vacio", entregadas == 3 && a.estaVacio());
    verificar("Puntaje = 3 x PUNTOS_ENTREGA = 30", entregadas * PUNTOS_ENTREGA == 30);
    verificar("contarPendientes(0) == 0", e.contarPendientes(0) == 0);
    verificar("Repetir la entrega en el mismo piso no suma de nuevo", a.entregarPersonas(e) == 0);
    cout << endl;
}

void pruebasCapacidadYEntrega() {
    cout << "===== CAPACIDAD, FIFO Y ENTREGAS =====" << endl;

    // 5 personas en piso 0 con destinos 2, 2, 3, 2, 1 -> caben 3
    Edificio e;
    Ascensor a;
    e.agregarPersona(0, 2);
    e.agregarPersona(0, 2);
    e.agregarPersona(0, 3);
    e.agregarPersona(0, 2);
    e.agregarPersona(0, 1);

    procesar(a, e);
    mostrarAscensor(a, e);
    verificar("Recoge solo 3 (capacidad) y queda lleno", a.getCantidadPasajeros() == 3 && a.estaLleno());
    verificar("FIFO: suben los IDs 0, 1, 2 en ese orden",
              a.obtenerPasajero(0) == 0 && a.obtenerPasajero(1) == 1 && a.obtenerPasajero(2) == 2);
    verificar("Esperan los IDs 3 y 4, en orden",
              e.contarEsperando(0) == 2 && e.obtenerPersonaEsperando(0, 0) == 3 && e.obtenerPersonaEsperando(0, 1) == 4);
    verificar("Invariante: esperando + dentro + entregadas = total", invarianteTotal(a, e));

    moverYProcesar(a, e, true);                    // piso 1: nadie baja (destinos 2,2,3)
    int n = moverYProcesar(a, e, true);            // piso 2: bajan los IDs 0 y 1 (consecutivos)
    mostrarAscensor(a, e);
    verificar("Dos pasajeros consecutivos con el mismo destino: se entregan ambos",
              n == 2 && a.getCantidadPasajeros() == 1 && a.obtenerPasajero(0) == 2);
    verificar("Invariante despues de entregar", invarianteTotal(a, e));
    cout << endl;

    // Entregar ANTES de recoger: el lugar liberado se usa en el mismo piso
    Edificio e2;
    Ascensor b;
    e2.agregarPersona(0, 1);   // ID 0
    e2.agregarPersona(0, 1);   // ID 1
    e2.agregarPersona(0, 4);   // ID 2
    e2.agregarPersona(1, 3);   // ID 3
    e2.agregarPersona(1, 3);   // ID 4
    e2.agregarPersona(1, 2);   // ID 5
    procesar(b, e2);
    verificar("Sale lleno del piso 0 con 0, 1, 2", b.estaLleno());
    n = moverYProcesar(b, e2, true);
    mostrarAscensor(b, e2);
    verificar("Piso 1: entrega 2 y con ese espacio recoge a 3 y 4",
              n == 2 && b.estaLleno() && b.obtenerPasajero(1) == 3 && b.obtenerPasajero(2) == 4);
    verificar("El ID 5 se queda esperando en el piso 1",
              e2.contarEsperando(1) == 1 && e2.obtenerPersonaEsperando(1, 0) == 5);
    verificar("Pendientes = 4 (3 dentro + 1 esperando)", e2.contarPendientes(0) == 4);
    cout << endl;
}

void pruebasMovimientoSinOperar() {
    cout << "===== NO OPERA EN MOVIMIENTO =====" << endl;
    Edificio e;
    Ascensor a;

    a.subir();                    // sale del piso 0
    e.agregarPersona(0, 2);       // aparece alguien en el piso 0 mientras se mueve
    a.recogerPersonas(e);
    verificar("En movimiento no recoge", a.estaVacio() && e.contarEsperando(0) == 1);

    a.actualizarMovimiento(VELOCIDAD);   // llega al piso 1
    a.bajar();
    a.actualizarMovimiento(VELOCIDAD);   // vuelve al piso 0
    procesar(a, e);
    verificar("Detenido en el piso 0 ya lo recoge", a.getCantidadPasajeros() == 1);

    a.subir();
    a.actualizarMovimiento(VELOCIDAD);
    a.subir();                    // en movimiento hacia el piso 2
    verificar("En movimiento no entrega aunque el destino sea el siguiente piso",
              a.entregarPersonas(e) == 0);
    cout << endl;
}

void pruebaRegistroInvalido() {
    cout << "===== REGISTRO INVALIDO =====" << endl;
    Edificio e;
    Ascensor a;
    e.agregarPersona(0, 3);
    // Forzamos un error: la persona 0 figura "dentro" pero sigue en la fila del piso 0
    e.obtenerPersona(0)->cambiarEstado(1);
    a.recogerPersonas(e);
    verificar("Se detiene sin bucle infinito y sin subirla", a.estaVacio() && e.contarEsperando(0) == 1);
    cout << endl;
}

int main() {
    pruebasMovimiento();
    pruebaEjemploGuia();
    pruebasCapacidadYEntrega();
    pruebasMovimientoSinOperar();
    pruebaRegistroInvalido();

    cout << "Resultado: " << correctas << " correctas, " << fallidas << " fallidas" << endl;
    return 0;
}
