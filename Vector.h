// ============================================================
// Vector.h
// Clase Vector del Ing. Ronald Lopez (Texto pegado.txt, lineas 1202-1439).
// En el juego guarda los IDs de las personas que van dentro del ascensor.
//
// ORIGINAL  = copiado tal cual del material del docente.
// ADAPTADO  = metodo del docente con un cambio pequenio (se explica).
// NUEVO     = metodo que no existe en el material, hecho con el mismo estilo.
// ============================================================
#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
using namespace std;

class Vector {
private:
    int cantMax=100;
    int v[100];   // Array donde guardamos los numeros
    int tamano;   // Cantidad de elementos guardados

public:

    // ORIGINAL: Constructor por defecto
    Vector() {
        tamano = 0;
    }

    // ORIGINAL: Agregar un elemento al final del Vector
    void agregar(int numero) {
        if (tamano < cantMax) {
            v[tamano] = numero;
            tamano++;
        }
    }

    // ADAPTADO: mostrar3() del docente.
    // Cambio: si el vector esta vacio, el original imprimia "Vector: [ "
    // sin cerrar el corchete. Ahora imprime "Vector: [ ]".
    void mostrar3() {
        cout << "Vector: [ ";
        if (tamano == 0) {
            cout << "]" << endl;
            return;
        }
        for (int i = 0; i < tamano; i++) {
            if (i == tamano - 1)
                cout << v[i] << " ]";
            else
                cout << v[i] << ", ";
        }
        cout << endl;
    }

    // ORIGINAL: Obtener un elemento por su posicion (-1 si no existe)
    int obtener(int posicion) {
        if (posicion >= 0 && posicion < tamano) {
            return v[posicion];
        }

        return -1;
    }

    // ORIGINAL: Modificar un elemento
    void modificar(int posicion, int nuevoValor) {
        if (posicion >= 0 && posicion < tamano) {
            v[posicion] = nuevoValor;
        }
    }

    // ORIGINAL: Buscar un numero
    bool buscar(int numero) {
        for (int i = 0; i < tamano; i++) {
            if (v[i] == numero) {
                return true;
            }
        }

        return false;
    }

    // ORIGINAL: Eliminar el ultimo elemento
    void eliminarUltimo() {
        if (tamano > 0) {
            tamano--;
        }
    }

    // ORIGINAL: Obtener el tamano actual
    int getTamano() {
        return tamano;
    }

    // NUEVO: Eliminar el elemento de una posicion.
    // Es el desplazamiento inverso de agregarPos() del docente:
    // agregarPos mueve a la DERECHA para abrir un hueco,
    // eliminarPos mueve a la IZQUIERDA para tapar el hueco.
    // Despues, eliminarUltimo() reduce el tamano logico.
    void eliminarPos(int posicion) {
        if (posicion >= 0 && posicion < tamano) {

            // Desplazamos los elementos una posicion a la izquierda
            for (int i = posicion; i < tamano - 1; i++) {
                v[i] = v[i + 1];
            }

            // Reducimos el tamano (reutiliza metodo original)
            eliminarUltimo();
        }
    }

    // NUEVO: Dejar el vector sin elementos (para reiniciar la partida)
    void vaciar() {
        tamano = 0;
    }
};

#endif
