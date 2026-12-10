// ============================================================
// Persona.h
// Clase NUEVA (no existe en el material del docente).
// Representa a una persona del juego: de que piso sale, a que piso va
// y en que estado se encuentra.
//
// Estados:  0 = esperando en su piso
//           1 = transportando (dentro del ascensor)
//           2 = entregada (ya no participa)
//          -1 = objeto vacio (posicion del arreglo todavia sin usar)
// ============================================================
#ifndef PERSONA_H
#define PERSONA_H

class Persona {
private:
    int id;
    int pisoOrigen;
    int pisoDestino;
    int estado;

public:

    // NUEVO: Constructor por defecto -> objeto vacio.
    // Hace falta porque Edificio tiene un arreglo Persona personas[MAX_PERSONAS]
    // y C++ crea todos esos objetos al crear el Edificio.
    Persona() {
        id = -1;
        pisoOrigen = -1;
        pisoDestino = -1;
        estado = -1;
    }

    // NUEVO: Constructor con datos -> la persona empieza esperando (estado 0).
    Persona(int numeroId, int origen, int destino) {
        id = numeroId;
        pisoOrigen = origen;
        pisoDestino = destino;
        estado = 0;
    }

    // NUEVO: getters (mismo estilo que getTamano/getFilas del docente)
    int getId() {
        return id;
    }

    int getOrigen() {
        return pisoOrigen;
    }

    int getDestino() {
        return pisoDestino;
    }

    int getEstado() {
        return estado;
    }

    // NUEVO: cambia el estado SOLO si es el paso siguiente:
    // 0 -> 1 (sube al ascensor) o 1 -> 2 (es entregada).
    // Cualquier otro cambio se ignora: asi una persona entregada
    // nunca vuelve a participar y no se puede saltar un paso.
    void cambiarEstado(int nuevoEstado) {
        if (estado == 0 && nuevoEstado == 1) {
            estado = 1;
        }
        else if (estado == 1 && nuevoEstado == 2) {
            estado = 2;
        }
    }

    // NUEVO: consultas de estado
    bool estaEsperando() {
        return estado == 0;
    }

    bool estaDentro() {
        return estado == 1;
    }

    bool estaEntregada() {
        return estado == 2;
    }
};

#endif
