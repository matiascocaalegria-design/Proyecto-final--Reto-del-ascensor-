// ============================================================
// prueba_vector_matriz.cpp
// Prueba de consola de Vector y Matriz (herramienta de desarrollo,
// NO es parte del juego final ni del main con Raylib).
//
// Compilar desde la carpeta RetoDelAscensor:
//   g++ -std=c++11 -Wall -o prueba pruebas/prueba_vector_matriz.cpp
// Ejecutar:
//   ./prueba        (Linux/Mac)      prueba.exe   (Windows)
// ============================================================
#include <iostream>
#include <string>
#include "../Configuracion.h"
#include "../Vector.h"
#include "../Matriz.h"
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

void pruebasVector() {
    cout << "===== PRUEBAS DE VECTOR =====" << endl;

    Vector pasajeros;
    verificar("Vector nuevo tiene tamano 0", pasajeros.getTamano() == 0);
    pasajeros.mostrar3();

    // IDs: el 0 es un ID valido
    pasajeros.agregar(0);
    pasajeros.agregar(1);
    pasajeros.agregar(2);
    pasajeros.mostrar3();
    verificar("Agrega 3 IDs (0,1,2)", pasajeros.getTamano() == 3);
    verificar("obtener(0) devuelve el ID 0", pasajeros.obtener(0) == 0);
    verificar("buscar(2) es true", pasajeros.buscar(2) == true);
    verificar("buscar(7) es false", pasajeros.buscar(7) == false);

    // Eliminar del medio: desplazamiento a la izquierda
    pasajeros.eliminarPos(1);
    pasajeros.mostrar3();
    verificar("eliminarPos(1) deja [0, 2]",
              pasajeros.getTamano() == 2 && pasajeros.obtener(0) == 0 && pasajeros.obtener(1) == 2);

    // Posiciones invalidas: no deben cambiar nada
    pasajeros.eliminarPos(-1);
    pasajeros.eliminarPos(5);
    verificar("eliminarPos invalido no cambia el tamano", pasajeros.getTamano() == 2);
    verificar("obtener fuera de rango devuelve -1", pasajeros.obtener(5) == -1 && pasajeros.obtener(-1) == -1);

    // Eliminar el ultimo elemento por posicion
    pasajeros.eliminarPos(1);
    verificar("eliminarPos de la ultima posicion deja [0]",
              pasajeros.getTamano() == 1 && pasajeros.obtener(0) == 0);

    // Recorrido que elimina varios consecutivos sin saltarse ninguno
    // (mismo patron que usara Ascensor::entregarPersonas)
    Vector v;
    v.agregar(5);
    v.agregar(3);
    v.agregar(3);
    v.agregar(7);
    v.agregar(3);
    int i = 0;
    while (i < v.getTamano()) {
        if (v.obtener(i) == 3) {
            v.eliminarPos(i);      // NO se aumenta i: el siguiente se movio a i
        }
        else {
            i++;
        }
    }
    v.mostrar3();
    verificar("Elimina todos los 3 consecutivos: queda [5, 7]",
              v.getTamano() == 2 && v.obtener(0) == 5 && v.obtener(1) == 7);

    // Limite de capacidad fisica (100)
    Vector lleno;
    for (int k = 0; k < 105; k++) {
        lleno.agregar(k);
    }
    verificar("No pasa de 100 elementos", lleno.getTamano() == 100);
    verificar("El ultimo guardado es 99", lleno.obtener(99) == 99);

    // Reinicio
    lleno.vaciar();
    verificar("vaciar() deja tamano 0", lleno.getTamano() == 0);
    lleno.agregar(8);
    verificar("Despues de vaciar se puede volver a usar", lleno.getTamano() == 1 && lleno.obtener(0) == 8);
    cout << endl;
}

void pruebasMatriz() {
    cout << "===== PRUEBAS DE MATRIZ =====" << endl;

    Matriz espera;
    espera.inicializar(PISOS, MAX_PERSONAS, -1);
    verificar("Dimensiones PISOS x MAX_PERSONAS (5 x 100)",
              espera.getFilas() == PISOS && espera.getColumnas() == MAX_PERSONAS);

    bool todasVacias = true;
    for (int f = 0; f < PISOS; f++) {
        if (espera.contarFila(f) != 0) todasVacias = false;
    }
    verificar("Todas las filas empiezan vacias", todasVacias);

    // FIFO en el piso 2: llegan los IDs 0, 1, 2 en ese orden
    verificar("agregarEnFila(2, 0) retorna true", espera.agregarEnFila(2, 0));
    espera.agregarEnFila(2, 1);
    espera.agregarEnFila(2, 2);
    verificar("Piso 2 tiene 3 personas", espera.contarFila(2) == 3);
    verificar("El primero en la fila es el ID 0", espera.obtener(2, 0) == 0);

    // Sale el primero (posicion 0): los demas avanzan
    espera.eliminarEnFila(2, 0);
    verificar("Tras sacar al primero, la fila es [1, 2, -1]",
              espera.obtener(2, 0) == 1 && espera.obtener(2, 1) == 2 && espera.obtener(2, 2) == -1);
    verificar("Piso 2 ahora tiene 2 personas", espera.contarFila(2) == 2);
    verificar("Los otros pisos siguen vacios", espera.contarFila(1) == 0 && espera.contarFila(3) == 0);

    // Accesos invalidos
    verificar("agregarEnFila en fila inexistente retorna false",
              espera.agregarEnFila(-1, 5) == false && espera.agregarEnFila(PISOS, 5) == false);
    verificar("obtener fuera de rango devuelve -1",
              espera.obtener(9, 0) == -1 && espera.obtener(0, 100) == -1 && espera.obtener(-1, -1) == -1);
    espera.cambiar(9, 9, 50);      // no debe escribir nada
    espera.cambiar(0, 100, 50);    // no debe escribir nada
    espera.eliminarEnFila(9, 0);   // no debe hacer nada
    verificar("contarFila de fila inexistente devuelve 0", espera.contarFila(9) == 0);
    verificar("cambiar/eliminar invalidos no alteran el piso 2", espera.contarFila(2) == 2);

    // Fila llena: 100 personas en el piso 0, la 101 no entra
    for (int k = 0; k < MAX_PERSONAS; k++) {
        espera.agregarEnFila(0, k);
    }
    verificar("Piso 0 lleno con 100", espera.contarFila(0) == MAX_PERSONAS);
    verificar("La persona 101 no entra (false)", espera.agregarEnFila(0, 500) == false);
    espera.eliminarEnFila(0, MAX_PERSONAS - 1);
    verificar("Eliminar la ultima columna deja 99 y un -1 al final",
              espera.contarFila(0) == 99 && espera.obtener(0, 99) == -1);

    // inicializar con dimensiones invalidas no cambia nada
    espera.inicializar(0, 10, -1);
    espera.inicializar(5, 101, -1);
    verificar("inicializar invalido conserva 5 x 100",
              espera.getFilas() == PISOS && espera.getColumnas() == MAX_PERSONAS && espera.contarFila(2) == 2);

    // Reinicio de partida
    espera.inicializar(PISOS, MAX_PERSONAS, -1);
    verificar("Reiniciar deja todos los pisos vacios",
              espera.contarFila(0) == 0 && espera.contarFila(2) == 0);

    // Muestra pequena con mostrar2() corregido
    Matriz chica;
    chica.inicializar(3, 4, -1);
    chica.agregarEnFila(0, 0);
    chica.agregarEnFila(0, 3);
    chica.agregarEnFila(2, 1);
    cout << "  Matriz chica 3x4 (filas = pisos):";
    chica.mostrar2();
    cout << endl;
}

int main() {
    pruebasVector();
    pruebasMatriz();

    cout << "Resultado: " << correctas << " correctas, " << fallidas << " fallidas" << endl;
    return 0;
}
