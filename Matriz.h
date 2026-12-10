// ============================================================
// Matriz.h
// Clase Matriz del Ing. Ronald Lopez (Texto pegado.txt, lineas 1631-1749).
// En el juego: cada FILA es un piso y guarda, en orden de llegada,
// los IDs de las personas que esperan en ese piso.
// La casilla vacia vale -1 (el 0 es un ID valido).
//
// ORIGINAL  = copiado tal cual del material del docente.
// ADAPTADO  = metodo del docente con un cambio pequenio (se explica).
// NUEVO     = metodo que no existe en el material, hecho con el mismo estilo.
// ============================================================
#ifndef MATRIZ_H
#define MATRIZ_H

#include <iostream>
using namespace std;

class Matriz {

private:
    static const int MAX = 100;

    int m[MAX][MAX];
    int filas;
    int columnas;

public:

    // ORIGINAL: Constructor
    Matriz() {
        filas = 0;
        columnas = 0;
    }

    // ADAPTADO (CORREGIDO): mostrar2() del docente.
    // El original declaraba f y c pero incrementaba i++ y j++,
    // por eso no compilaba. Se corrigio a f++ y c++.
    void mostrar2() {

        cout << endl;

        for (int f = 0; f < filas; f++) {

            for (int c = 0; c < columnas; c++) {

                cout << m[f][c] << "\t";
            }

            cout << endl;
        }
    }

    // ORIGINAL: Obtener cantidad de filas
    int getFilas() {
        return filas;
    }

    // ORIGINAL: Obtener cantidad de columnas
    int getColumnas() {
        return columnas;
    }

    // ADAPTADO: obtener() del docente.
    // Cambio: valida la posicion (como obtener() de Vector)
    // y devuelve -1 si la posicion no existe.
    int obtener(int fila, int columna) {
        if (fila >= 0 && fila < filas && columna >= 0 && columna < columnas) {
            return m[fila][columna];
        }

        return -1;
    }

    // ADAPTADO: cambiar() del docente.
    // Cambio: solo escribe si la posicion existe (como modificar() de Vector).
    void cambiar(int fila, int columna, int numero) {
        if (fila >= 0 && fila < filas && columna >= 0 && columna < columnas) {
            m[fila][columna] = numero;
        }
    }

    // NUEVO (basado en cargarMatrizRandom): fija las dimensiones
    // y llena todas las casillas con el mismo valor, con dos for.
    // Se valida que f y c esten entre 1 y MAX; si no, no cambia nada.
    void inicializar(int f, int c, int valor) {
        if (f < 1 || f > MAX || c < 1 || c > MAX) {
            return;
        }

        filas = f;
        columnas = c;

        for (int i = 0; i < filas; i++) {

            for (int j = 0; j < columnas; j++) {

                m[i][j] = valor;
            }
        }
    }

    // NUEVO: agrega un numero en la primera casilla vacia (-1) de la fila.
    // Como la fila no tiene huecos, eso equivale a ponerlo al final de la cola.
    // Retorna true si pudo agregarlo; false si la fila no existe o esta llena.
    bool agregarEnFila(int fila, int numero) {
        if (fila < 0 || fila >= filas) {
            return false;
        }

        for (int c = 0; c < columnas; c++) {
            if (m[fila][c] == -1) {
                m[fila][c] = numero;
                return true;
            }
        }

        return false;
    }

    // NUEVO: elimina la casilla [fila][columna] desplazando a la izquierda
    // el resto de la fila (como eliminarPos de Vector) y deja -1 al final.
    // Asi la fila queda compactada, sin huecos.
    void eliminarEnFila(int fila, int columna) {
        if (fila < 0 || fila >= filas || columna < 0 || columna >= columnas) {
            return;
        }

        for (int c = columna; c < columnas - 1; c++) {
            m[fila][c] = m[fila][c + 1];
        }

        m[fila][columnas - 1] = -1;
    }

    // NUEVO (mismo patron que frecFila del docente): cuenta las casillas
    // ocupadas (distintas de -1) de una fila. Si la fila no existe retorna 0.
    int contarFila(int fila) {
        int cont = 0;

        if (fila < 0 || fila >= filas) {
            return 0;
        }

        for (int c = 0; c < columnas; c++) {
            if (m[fila][c] != -1) {
                cont++;
            }
        }

        return cont;
    }

};

#endif
