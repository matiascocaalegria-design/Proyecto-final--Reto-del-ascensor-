// ============================================================
// Ascensor.h
// Clase NUEVA (no existe en el material del docente).
// Controla la cabina: en que piso esta, si se esta moviendo
// y que personas lleva dentro (IDs guardados en un Vector).
// ============================================================
#ifndef ASCENSOR_H
#define ASCENSOR_H

#include "Configuracion.h"
#include "Vector.h"
#include "Persona.h"
#include "Edificio.h"

class Ascensor {
private:
    int pisoActual;
    int pisoObjetivo;
    int capacidad;
    Vector pasajeros;          // IDs de las personas que van dentro
    bool movimiento;
    float tiempoMovimiento;    // segundos que lleva el traslado actual

public:

    // NUEVO: Constructor -> deja el ascensor como al inicio
    Ascensor() {
        reiniciar();
    }

    // NUEVO: deja el ascensor detenido en planta baja y vacio
    void reiniciar() {
        pisoActual = 0;
        pisoObjetivo = 0;
        capacidad = CAPACIDAD;
        pasajeros.vaciar();
        movimiento = false;
        tiempoMovimiento = 0;
    }

    // NUEVO: pide subir un piso. Solo si esta detenido y no es el ultimo piso.
    void subir() {
        if (!movimiento && pisoActual + 1 < PISOS) {
            pisoObjetivo = pisoActual + 1;
            tiempoMovimiento = 0;
            movimiento = true;
        }
    }

    // NUEVO: pide bajar un piso. Solo si esta detenido y no es la planta baja.
    void bajar() {
        if (!movimiento && pisoActual - 1 >= 0) {
            pisoObjetivo = pisoActual - 1;
            tiempoMovimiento = 0;
            movimiento = true;
        }
    }

    // NUEVO: avanza el traslado "tiempo" segundos (el dt de cada frame).
    // Retorna true SOLO en el momento en que llega al piso objetivo.
    bool actualizarMovimiento(float tiempo) {
        if (!movimiento) {
            return false;
        }

        tiempoMovimiento = tiempoMovimiento + tiempo;

        if (tiempoMovimiento >= VELOCIDAD) {
            pisoActual = pisoObjetivo;
            movimiento = false;
            tiempoMovimiento = 0;
            return true;
        }

        return false;
    }

    // NUEVO: consultas
    bool estaLleno() {
        return pasajeros.getTamano() >= capacidad;
    }

    bool estaVacio() {
        return pasajeros.getTamano() == 0;
    }

    bool estaEnMovimiento() {
        return movimiento;
    }

    int getPisoActual() {
        return pisoActual;
    }

    int getPisoObjetivo() {
        return pisoObjetivo;
    }

    int getCapacidad() {
        return capacidad;
    }

    int getCantidadPasajeros() {
        return pasajeros.getTamano();
    }

    // ID del pasajero en esa posicion (-1 si no existe), reutiliza Vector::obtener
    int obtenerPasajero(int posicion) {
        return pasajeros.obtener(posicion);
    }

    float getTiempoMovimiento() {
        return tiempoMovimiento;
    }

    // NUEVO: baja a todos los pasajeros cuyo destino es el piso actual.
    // Retorna cuantos entrego (Juego sumara los puntos).
    // Importante: si se elimina en la posicion i, NO se aumenta i,
    // porque el siguiente pasajero se desplazo a la posicion i.
    int entregarPersonas(Edificio &e) {
        int entregadas = 0;

        if (movimiento) {          // no se entrega en movimiento
            return 0;
        }

        int i = 0;
        while (i < pasajeros.getTamano()) {
            int id = pasajeros.obtener(i);
            Persona* p = e.obtenerPersona(id);

            if (p != nullptr && p->estaDentro() && p->getDestino() == pisoActual) {
                p->cambiarEstado(2);
                pasajeros.eliminarPos(i);
                entregadas++;
            }
            else {
                i++;
            }
        }

        return entregadas;
    }

    // NUEVO: sube personas de la fila del piso actual, por orden de llegada,
    // mientras haya lugar y alguien esperando.
    void recogerPersonas(Edificio &e) {
        if (movimiento) {          // no se recoge en movimiento
            return;
        }

        while (!estaLleno() && e.contarEsperando(pisoActual) > 0) {
            int id = e.obtenerPersonaEsperando(pisoActual, 0);   // el primero de la fila
            Persona* p = e.obtenerPersona(id);

            // Registro invalido: nos detenemos para no quedar en un bucle infinito
            if (p == nullptr || !p->estaEsperando()) {
                return;
            }

            pasajeros.agregar(id);
            p->cambiarEstado(1);
            e.eliminarPersonaEsperando(pisoActual, 0);
        }
    }
};

#endif
