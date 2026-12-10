// ============================================================
// Edificio.h
// Clase NUEVA (no existe en el material del docente).
// Guarda a TODAS las personas de la partida y las filas de espera por piso.
//
//  - personas[]        : fuente unica de cada persona. El ID = posicion.
//  - personasEsperando : Matriz PISOS x MAX_PERSONAS con IDs (-1 = vacio).
//                        Cada fila es un piso y funciona como cola FIFO.
// ============================================================
#ifndef EDIFICIO_H
#define EDIFICIO_H

#include <cstdlib>
#include "Configuracion.h"
#include "Persona.h"
#include "Matriz.h"

class Edificio {
private:
    int pisos;
    Persona personas[MAX_PERSONAS];
    int cantidadPersonas;
    Matriz personasEsperando;

public:

    // NUEVO: Constructor -> deja el edificio listo y vacio
    Edificio() {
        reiniciar();
    }

    // NUEVO: deja el edificio como al inicio de una partida
    void reiniciar() {
        pisos = PISOS;
        cantidadPersonas = 0;

        // Vaciamos los objetos para no dejar restos de la partida anterior
        for (int i = 0; i < MAX_PERSONAS; i++) {
            personas[i] = Persona();
        }

        // Todas las filas de espera quedan en -1
        personasEsperando.inicializar(pisos, MAX_PERSONAS, -1);
    }

    // NUEVO: crea una persona con origen y destino dados (creacion controlada).
    // La usan generarPersona() y las pruebas.
    // Retorna true si la pudo crear; false si no hay espacio o los pisos no son validos.
    bool agregarPersona(int origen, int destino) {
        if (cantidadPersonas >= MAX_PERSONAS) {
            return false;
        }
        if (origen < 0 || origen >= pisos || destino < 0 || destino >= pisos) {
            return false;
        }
        if (origen == destino) {
            return false;
        }

        int id = cantidadPersonas;   // el ID coincide con la posicion del arreglo

        // Primero intentamos ponerla en la fila de su piso.
        // Solo si entra se crea el objeto y aumenta la cantidad (sin IDs huerfanos).
        if (personasEsperando.agregarEnFila(origen, id)) {
            personas[id] = Persona(id, origen, destino);
            cantidadPersonas++;
            return true;
        }

        return false;
    }

    // NUEVO: genera UNA persona con origen y destino aleatorios y distintos.
    // Formula de aleatorios del docente: rand() % cantidad.
    void generarPersona() {
        if (cantidadPersonas >= MAX_PERSONAS) {
            return;
        }

        int origen = rand() % pisos;
        int destino = rand() % pisos;
        while (origen == destino) {
            destino = rand() % pisos;
        }

        agregarPersona(origen, destino);
    }

    // NUEVO: genera varias personas reutilizando generarPersona()
    void generarPersonas(int cantidad) {
        for (int i = 0; i < cantidad; i++) {
            generarPersona();
        }
    }

    // NUEVO (punteros): devuelve la DIRECCION de la persona original.
    // Si el ID no existe devuelve nullptr; quien llama debe comprobar p != nullptr.
    Persona* obtenerPersona(int id) {
        if (id >= 0 and id < cantidadPersonas) {
            return &personas[id];
        }
        return nullptr;
    }

    // NUEVO: getters
    int getCantidadPersonas() {
        return cantidadPersonas;
    }

    int getPisos() {
        return pisos;
    }

    // NUEVO: ID de la persona en esa posicion de la fila del piso (-1 si no hay)
    int obtenerPersonaEsperando(int piso, int posicion) {
        return personasEsperando.obtener(piso, posicion);
    }

    // NUEVO: saca de la fila del piso a la persona de esa posicion
    void eliminarPersonaEsperando(int piso, int posicion) {
        personasEsperando.eliminarEnFila(piso, posicion);
    }

    // NUEVO: cuantas personas esperan en un piso
    int contarEsperando(int piso) {
        return personasEsperando.contarFila(piso);
    }

    // NUEVO (RECURSIVO, patron de recorrido de arreglos del docente):
    // cuenta las personas generadas que NO fueron entregadas (estado != 2).
    // Llamada normal: contarPendientes(0)
    int contarPendientes(int i) {
        if (i < 0 || i > cantidadPersonas) {   // proteccion: indice invalido
            return 0;
        }
        if (i == cantidadPersonas) {           // caso base
            return 0;
        }
        if (personas[i].getEstado() != 2) {
            return 1 + contarPendientes(i + 1);
        }
        return contarPendientes(i + 1);        // caso recursivo
    }
};

#endif
